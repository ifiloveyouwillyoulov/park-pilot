/* test_all.c — bộ kiểm thử đơn vị và tích hợp cho 3 mô-đun MISRA-C + bus RS-485
 *   1. rs485_protocol (Vai trò A - Hy): CRC-16, mã hoá, giải mã, phát hiện khung lỗi
 *   2. slot_fsm       (Vai trò B - Lâm): lọc trung vị, chống nhiễu người đi bộ, đỗ lệch
 *   3. bus_node       (Tích hợp A + B): hỏi đáp chủ-tớ, tự sửa đèn, watchdog 15 giây
 *   4. allocator/pg   (Vai trò C - Minh): hàm chi phí số nguyên, đối chứng G, hết hạn giữ chỗ
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "slot_state.h"
#include "park_graph.h"
#include "allocator.h"
#include "rs485_protocol.h"
#include "slot_fsm.h"
#include "bus_node.h"

static int g_pass = 0;
static int g_fail = 0;

#define CHECK(name, cond) do { \
    if (cond) { \
        g_pass += 1; \
        printf("  [PASS] %s\n", (name)); \
    } else { \
        g_fail += 1; \
        printf("  [FAIL] %s (dong %d)\n", (name), __LINE__); \
    } \
} while (0)

/* ---- 1. Kiểm thử rs485_protocol (Hy) ---- */
static void test_rs485(void)
{
    printf("\n[1] Kiem thu rs485_protocol (CRC-16 & khung RS-485)\n");

    const uint8_t vec[9] = { '1','2','3','4','5','6','7','8','9' };
    const uint16_t crc = spg_crc16_modbus(vec, 9U);
    CHECK("CRC-16 vector chuan \"123456789\" == 0x4B37", crc == 0x4B37U);

    uint8_t buf[SPG_MAX_FRAME_LEN];
    const uint8_t payload[4] = { 0x01U, 0x02U, 0x03U, 0x04U };
    const uint16_t n = spg_encode_frame(buf, (uint16_t)sizeof(buf),
                                        1U, CMD_STATUS, payload, 4U);
    CHECK("Ma hoa khung 4 byte du lieu -> do dai 11 byte", n == 11U);
    CHECK("Byte khoi dau 0xAA 0x55 dung", (buf[0] == 0xAAU) && (buf[1] == 0x55U));

    spg_frame_t f;
    const spg_status_t st = spg_decode_frame(buf, n, &f);
    CHECK("Giai ma khung hop le -> SPG_OK va dung payload",
          (st == SPG_OK) && (f.addr == 1U) && (f.cmd == CMD_STATUS) &&
          (f.len == 4U) && (memcmp(f.payload, payload, 4U) == 0));

    /* Lật 1 bit dữ liệu -> phải bắt được lỗi CRC */
    buf[6] ^= 0x04U;
    CHECK("Lat 1 bit du lieu -> phat hien SPG_ERR_CRC",
          spg_decode_frame(buf, n, &f) == SPG_ERR_CRC);

    /* Sai byte khởi đầu -> SPG_ERR_MAGIC */
    buf[6] ^= 0x04U;
    buf[0] = 0x00U;
    CHECK("Sai byte khoi dau -> SPG_ERR_MAGIC",
          spg_decode_frame(buf, n, &f) == SPG_ERR_MAGIC);

    /* Quá độ dài payload (> 64) hoặc buffer quá nhỏ -> trả về 0 */
    CHECK("Vuot qua 64 byte payload -> spg_encode_frame tra ve 0",
          spg_encode_frame(buf, (uint16_t)sizeof(buf), 1U, CMD_STATUS, payload, 65U) == 0U);
    CHECK("Bo dem dau ra qua nho -> spg_encode_frame tra ve 0",
          spg_encode_frame(buf, 8U, 1U, CMD_STATUS, payload, 4U) == 0U);
}

/* ---- 2. Kiểm thử slot_fsm (Lâm) ---- */
static void test_slot_fsm(void)
{
    printf("\n[2] Kiem thu slot_fsm (loc trung vi & tre on dinh 5 giay)\n");

    slot_t s;
    slot_init(&s, 3U);

    /* Nhiễu đơn lẻ / người đi bộ 1,5 giây (3 chu kỳ 500 ms < 2 giây) -> không đổi trạng thái */
    slot_tick(&s, 1U, 1U);
    slot_tick(&s, 0U, 0U);
    CHECK("Xung nhieu don le bi bo loc trung vi chan", (s.s1 == 0U) && (s.state == SLOT_FREE));

    for (int i = 0; i < 3; i++) {
        slot_tick(&s, 1U, 1U);
    }
    CHECK("Nguoi di bo qua 1.5 giay (< 2 giay) -> van SLOT_FREE", s.state == SLOT_FREE);

    /* Xoá về trống, rồi xe đỗ thật sự ổn định >= 2 giây */
    for (int i = 0; i < 3; i++) { slot_tick(&s, 0U, 0U); }
    for (int i = 0; i < 6; i++) { slot_tick(&s, 1U, 1U); }
    CHECK("Xe do dung on dinh >= 2 giay -> SLOT_OCCUPIED", s.state == SLOT_OCCUPIED);

    /* Xe đỗ lệch: S1=1, S2=0 kéo dài >= 5 giây -> SLOT_MISPARKED */
    for (int i = 0; i < 12; i++) { slot_tick(&s, 1U, 0U); }
    CHECK("Chi 1 cam bien bi che >= 5 giay -> SLOT_MISPARKED", s.state == SLOT_MISPARKED);

    /* Xe rời ô hoàn toàn >= 2 giây -> về SLOT_FREE */
    for (int i = 0; i < 6; i++) { slot_tick(&s, 0U, 0U); }
    CHECK("Xe roi o >= 2 giay -> tro lai SLOT_FREE", s.state == SLOT_FREE);

    /* Người đi chậm qua ô: che S1 3 giây rồi đổi trạng thái -> không cộng dồn lên 5 giây */
    for (int i = 0; i < 6; i++) { slot_tick(&s, 1U, 0U); }
    slot_tick(&s, 1U, 1U);
    slot_tick(&s, 1U, 1U);
    for (int i = 0; i < 6; i++) { slot_tick(&s, 0U, 1U); }
    CHECK("Nguoi di cham doi trang thai cho -> khong cong don bao do lech", s.state == SLOT_FREE);

    /* Kiểm thử cửa sổ lọc 5 mẫu */
    slot_init(&s, 5U);
    slot_tick(&s, 1U, 1U);
    slot_tick(&s, 1U, 1U);
    slot_tick(&s, 0U, 0U);
    CHECK("Cua so loc 5 mau chan 2 xung nhieu lien tiep", (s.s1 == 0U) && (s.state == SLOT_FREE));
}

/* ---- 3. Kiểm thử giao tiếp bus_node (Tích hợp chủ - tớ RS-485) ---- */
static void test_bus_node(void)
{
    printf("\n[3] Kiem thu giao tiep chu-to RS-485 & co che an toan 15 giay\n");

    park_graph_t g;
    master_t m;
    node_t n1;
    uint8_t wire[SPG_MAX_FRAME_LEN];
    uint8_t reply[SPG_MAX_FRAME_LEN];

    pg_init(&g);
    master_init(&m);
    node_init(&n1, 1U, 3U);

    /* Trung tâm giữ chỗ ô 0 */
    pg_reserve(&g, 0U, 60);

    /* Nút 1 phát hiện xe đỗ vào ô 1 (chưa vào ô 0) */
    for (int i = 0; i < 12; i++) { slot_tick(&n1.slot[1], 1U, 1U); }

    /* Trung tâm gửi CMD_POLL cho nút 1 */
    const uint16_t poll_len = spg_encode_frame(wire, (uint16_t)sizeof(wire), 1U, CMD_POLL, NULL, 0U);
    const uint16_t rep_len  = node_on_frame(&n1, wire, poll_len, reply, (uint16_t)sizeof(reply), 1000U);
    CHECK("Nut 1 tra loi khung CMD_STATUS hop le", rep_len == (SLOT_PER_NODE + SPG_FRAME_OVERHEAD));

    const spg_status_t st = master_on_reply(&m, &g, 0U, reply, rep_len, 1000U);
    CHECK("Trung tam giai ma phan hoi thanh cong", st == SPG_OK);
    CHECK("O 0 van giu nguyen SLOT_RESERVED khi nut bao trong", g.state[0] == SLOT_RESERVED);
    CHECK("O 1 cap nhat thanh SLOT_OCCUPIED tu nut 1", g.state[1] == SLOT_OCCUPIED);

    /* Trung tâm phát hiện đèn nút 1 khác trạng thái -> gửi CMD_SET_LED */
    uint8_t colors[SLOT_PER_NODE];
    const uint8_t need = master_led_frame_needed(&m, &g, 0U, colors);
    CHECK("Trung tam phat hien can gui lenh doi den CMD_SET_LED",
          (need == 1U) && (colors[0] == (uint8_t)LED_GREEN_BLINK) && (colors[1] == (uint8_t)LED_RED));

    const uint16_t led_len = spg_encode_frame(wire, (uint16_t)sizeof(wire), 1U, CMD_SET_LED, colors, SLOT_PER_NODE);
    (void)node_on_frame(&n1, wire, led_len, reply, (uint16_t)sizeof(reply), 1500U);
    CHECK("Nut 1 cap nhat mau den dung lenh trung tam",
          (n1.led[0] == LED_GREEN_BLINK) && (n1.led[1] == LED_RED));

    /* Giả lập đứt bus quá 15 giây (now = 17000 ms, lần cuối rx = 1500 ms) */
    node_watchdog(&n1, 17000U);
    master_watchdog(&m, &g, 17000U);
    CHECK("Dut bus > 15 giay: nut tu chuyen den sang trang mo (LED_DIM_WHITE)",
          (n1.led[0] == LED_DIM_WHITE) && (n1.led[SLOT_PER_NODE - 1U] == LED_DIM_WHITE));
    CHECK("Dut bus > 15 giay: trung tam danh dau 3 o nut 1 la SLOT_OFFLINE va bo cho giu",
          (m.online[0] == 0U) && (g.state[0] == SLOT_OFFLINE) && (g.branch_load[0] == 0));
}

/* ---- 4. Kiểm thử allocator & park_graph (Minh) ---- */
static void test_allocator(void)
{
    printf("\n[4] Kiem thu allocator & park_graph (ham chi phi so nguyen & doi chung G)\n");

    park_graph_t g;
    pg_init(&g);
    const weights_t w = { 350, 350, 150, 150 };

    /* Kiểm tra tính tay alloc_cost cho ô 2: d_drive=38/78=487, d_walk=18/48=375, hard=0, load=0
     * cost = (350*487 + 350*375) / 1000 = (170450 + 131250) / 1000 = 301 */
    const int32_t c2 = alloc_cost(&g, &w, 2U);
    CHECK("alloc_cost(o 2) khop phep tinh so nguyen (301)", c2 == 301);

    /* Khi bãi trống hoàn toàn:
     * Đối chứng G lấy ô đầu tiên nhánh 0 -> ô 0 (dù ô 0 sát cột, đi bộ xa)
     * ParkPilot tránh ô 0 (hard=1, walk=44) và chọn ô 2 hoặc 3 có chi phí thấp nhất */
    const uint8_t g_pick  = alloc_choose(&g, &w, POLICY_G);
    const uint8_t pp_pick = alloc_choose(&g, &w, POLICY_PARKPILOT);
    CHECK("Doi chung G chon o 0 (o dau tien nhanh 0, bo qua khoang cach)", g_pick == 0U);
    CHECK("ParkPilot tranh o 0 sat cot, chon o chi phi thap nhat (o 2)", pp_pick == 2U);

    /* Kiểm tra pg_reserve và pg_tick hết hạn chỗ giữ */
    pg_reserve(&g, pp_pick, 2);
    CHECK("pg_reserve tang branch_load nhanh 0 len 1", (g.state[pp_pick] == SLOT_RESERVED) && (g.branch_load[0] == 1));
    CHECK("Sau 1 giay chua het han", pg_tick(&g) == 0);
    CHECK("Sau 2 giay het han, tra o ve SLOT_FREE va giam branch_load",
          (pg_tick(&g) == 1) && (g.state[pp_pick] == SLOT_FREE) && (g.branch_load[0] == 0));
}

int main(void)
{
    printf("=== BO KIEM THU PARKPILOT (MISRA-C / C99) ===\n");
    test_rs485();
    test_slot_fsm();
    test_bus_node();
    test_allocator();
    printf("\nTong ket: %d PASS, %d FAIL\n\n", g_pass, g_fail);
    return (g_fail == 0) ? 0 : 1;
}
