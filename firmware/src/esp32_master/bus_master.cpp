/* bus_master.cpp — chủ bus RS-485: hỏi từng nút, gộp trạng thái, đặt đèn.
 * Lưu đồ mục 2.1.3 d, bước 1–2. Chế độ RS-485 nửa song công của ESP32 tự lái
 * chân DE (báo cáo mục 4.6.2), nên ở đây không bật tắt DE bằng tay.
 */
#include "app.h"
#include "config.h"

static uint32_t s_last_us = 0U;
static uint32_t s_max_us  = 0U;

void bus_begin(void)
{
    Serial2.begin(BUS_BAUD, SERIAL_8N1, PIN_BUS_RX, PIN_BUS_TX);
    (void)Serial2.setPins(PIN_BUS_RX, PIN_BUS_TX, -1, PIN_BUS_DE);
    (void)Serial2.setMode(UART_MODE_RS485_HALF_DUPLEX);
    /* Kéo lên RX: cần khi thử bus nối thẳng với các nút open-drain (không có
     * MAX3485); với MAX3485 thì RO đẩy kéo, điện trở kéo lên không ảnh hưởng. */
    (void)gpio_pullup_en((gpio_num_t)PIN_BUS_RX);
}

static void bus_send(const uint8_t *buf, uint16_t len)
{
    while (Serial2.available() > 0) { (void)Serial2.read(); }   /* bỏ rác cũ */
    (void)Serial2.write(buf, len);
    Serial2.flush();
}

/* Đọc một khung trả lời. Trả về số byte, 0 nếu hết giờ. */
static uint16_t bus_recv(uint8_t *buf, uint16_t cap, uint32_t timeout_ms)
{
    uint16_t n = 0U;
    uint16_t want = SPG_FRAME_OVERHEAD;
    const uint32_t t0 = millis();
    while ((millis() - t0) < timeout_ms) {
        if (Serial2.available() <= 0) { continue; }
        const uint8_t b = (uint8_t)Serial2.read();
        if ((n == 0U) && (b != SPG_SOF0)) { continue; }
        if ((n == 1U) && (b != SPG_SOF1)) { n = 0U; continue; }
        if (n < cap) { buf[n] = b; n++; }
        if (n == 5U) {
            if (buf[4] > SPG_MAX_PAYLOAD) { return n; }        /* để decode báo lỗi */
            want = (uint16_t)(buf[4] + SPG_FRAME_OVERHEAD);
        }
        if ((n >= 5U) && (n >= want)) { return n; }
    }
    return n;
}

static void poll_node(uint8_t node, uint32_t now)
{
    uint8_t tx[SPG_MAX_FRAME_LEN];
    uint8_t rx[SPG_MAX_FRAME_LEN];
    const uint8_t addr = (uint8_t)(node + 1U);

    uint16_t len = spg_encode_frame(tx, sizeof tx, addr, CMD_POLL, NULL, 0U);
    bus_send(tx, len);
    const uint16_t got = bus_recv(rx, sizeof rx, REPLY_TIMEOUT_MS);
    if (got == 0U) {
        g_master.err_frames += 1U;        /* nút không trả lời */
    } else {
        (void)master_on_reply(&g_master, &g_park, node, rx, got, now);
    }

    /* Đèn nút báo lại khác đèn phải hiện thì gửi lệnh đặt đèn (không chờ trả lời).
     * Nút đang mất liên lạc thì không gửi: nút tự chuyển trắng mờ. */
    uint8_t colors[SLOT_PER_NODE];
    if ((g_master.online[node] != 0U) &&
        (master_led_frame_needed(&g_master, &g_park, node, colors) != 0U)) {
        len = spg_encode_frame(tx, sizeof tx, addr, CMD_SET_LED, colors, (uint8_t)SLOT_PER_NODE);
        bus_send(tx, len);
    }
}

void bus_cycle(uint32_t now)
{
    const uint32_t t0 = micros();
    for (uint8_t i = 0U; i < N_NODE; i++) { poll_node(i, now); }
    master_watchdog(&g_master, &g_park, now);
    s_last_us = micros() - t0;
    if (s_last_us > s_max_us) { s_max_us = s_last_us; }
}

uint32_t bus_last_cycle_us(void) { return s_last_us; }
uint32_t bus_max_cycle_us(void)  { return s_max_us; }
