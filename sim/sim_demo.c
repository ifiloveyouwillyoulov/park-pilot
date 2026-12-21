/* sim_demo.c — hai chế độ trình diễn từng mô-đun.
 *   ./sim --bus   phần truyền thông: CRC-16, mã hoá và giải mã khung
 *   ./sim --fsm   phần cảm biến: bộ lọc trung vị và máy trạng thái ô đỗ
 */
#include <stdio.h>
#include "rs485_protocol.h"
#include "slot_fsm.h"
#include "bus_node.h"
#include "sim_modes.h"

static void hex(const char *label, const uint8_t *b, uint16_t n)
{
    printf("  %-26s", label);
    for (uint16_t i = 0U; i < n; i++) { printf(" %02X", b[i]); }
    printf("\n");
}

static const char *status_name(spg_status_t s)
{
    switch (s) {
        case SPG_OK:        return "hop le";
        case SPG_ERR_ARG:   return "LOI: thieu byte / sai tham so";
        case SPG_ERR_MAGIC: return "LOI: sai dau khung";
        case SPG_ERR_LEN:   return "LOI: do dai sai (LEN qua 64 hoac thieu byte)";
        default:            return "LOI: sai ma kiem tra CRC";
    }
}

int demo_bus(void)
{
    const uint8_t vec[9] = { '1','2','3','4','5','6','7','8','9' };
    const uint16_t c = spg_crc16_modbus(vec, 9U);
    printf("\n1. CRC-16 MODBUS, vector chuan chuoi \"123456789\"\n");
    printf("  Tinh duoc 0x%04X, chuan la 0x4B37: %s\n", c, (c == 0x4B37U) ? "DUNG" : "SAI");

    printf("\n2. Trung tam hoi nut 1 (lenh 0x%02X, khong co phan tai)\n", (unsigned)CMD_POLL);
    uint8_t poll[SPG_MAX_FRAME_LEN];
    const uint16_t np = spg_encode_frame(poll, sizeof poll, 1U, CMD_POLL, NULL, 0U);
    hex("Khung hoi:", poll, np);
    printf("  Do dai %u byte = 7 + 0. Hai byte cuoi la CRC, byte thap %02X di truoc.\n",
           (unsigned)np, poll[np - 2U]);

    printf("\n3. Nut 1 tra loi (lenh 0x%02X, %u byte, moi byte mot o)\n",
           (unsigned)CMD_STATUS, (unsigned)SLOT_PER_NODE);
    node_t n;
    node_init(&n, 1U, 3U);
    for (int k = 0; k < 15; k++) {           /* o 0 co xe, o 1 trong, o 2 do lech */
        (void)slot_tick(&n.slot[0], 1U, 1U);
        (void)slot_tick(&n.slot[1], 0U, 0U);
        (void)slot_tick(&n.slot[2], 1U, 0U);
    }
    for (int k = 0; k < 15; k++) { (void)slot_tick(&n.slot[2], 1U, 0U); }
    uint8_t rep[SPG_MAX_FRAME_LEN];
    const uint16_t nr = node_on_frame(&n, poll, np, rep, sizeof rep, 0U);
    hex("Khung tra loi:", rep, nr);
    for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
        const uint8_t b = rep[5U + k];
        printf("    o %u: byte %02X -> S1=%u S2=%u trang thai=%u den=%u\n", (unsigned)k, b,
               b & 1U, (b >> 1) & 1U, (b >> 2) & 3U, (b >> 4) & 7U);
    }
    printf("  Trang thai: 0 trong, 2 co xe, 3 do lech. Den: 0 xanh, 2 do, 3 vang.\n");
    printf("  Den deu bang 0 vi trung tam chua gui lenh 0x02 nao. Lech giua trang thai\n");
    printf("  va den chinh la tin hieu de trung tam gui lai lenh dat den.\n");

    printf("\n4. Giai ma lai va thu lam hong tung kieu\n");
    spg_frame_t f;
    printf("  %-34s %s\n", "Khung nguyen ven:", status_name(spg_decode_frame(rep, nr, &f)));

    uint8_t bad[SPG_MAX_FRAME_LEN];
    for (uint16_t i = 0U; i < nr; i++) { bad[i] = rep[i]; }
    bad[6] ^= 0x04U;
    printf("  %-34s %s\n", "Dao 1 bit trong phan tai:", status_name(spg_decode_frame(bad, nr, &f)));
    for (uint16_t i = 0U; i < nr; i++) { bad[i] = rep[i]; }
    bad[nr - 2U] = rep[nr - 1U]; bad[nr - 1U] = rep[nr - 2U];
    printf("  %-34s %s\n", "Dao thu tu 2 byte CRC:", status_name(spg_decode_frame(bad, nr, &f)));
    for (uint16_t i = 0U; i < nr; i++) { bad[i] = rep[i]; }
    bad[0] = 0x00U;
    printf("  %-34s %s\n", "Hong byte dau khung:", status_name(spg_decode_frame(bad, nr, &f)));
    printf("  %-34s %s\n", "Mat 3 byte cuoi:", status_name(spg_decode_frame(rep, (uint16_t)(nr - 3U), &f)));
    for (uint16_t i = 0U; i < nr; i++) { bad[i] = rep[i]; }
    bad[4] = 200U;
    printf("  %-34s %s\n", "LEN = 200:", status_name(spg_decode_frame(bad, nr, &f)));

    /* Thử hết mọi cách đảo 1 bit và 2 bit trong khung trả lời. */
    uint32_t tried = 0U, caught = 0U;
    const uint16_t bits = (uint16_t)(nr * 8U);
    for (uint16_t a = 0U; a < bits; a++) {
        for (uint16_t b = a; b < bits; b++) {
            for (uint16_t i = 0U; i < nr; i++) { bad[i] = rep[i]; }
            bad[a / 8U] ^= (uint8_t)(1U << (a % 8U));
            if (b != a) { bad[b / 8U] ^= (uint8_t)(1U << (b % 8U)); }
            tried += 1U;
            if (spg_decode_frame(bad, nr, &f) != SPG_OK) { caught += 1U; }
        }
    }
    printf("\n  Thu moi cach dao 1 hoac 2 bit trong khung %u byte: bat duoc %u tren %u.\n\n",
           (unsigned)nr, caught, tried);
    return (c == 0x4B37U) && (caught == tried) ? 0 : 1;
}

/* ------------------------------------------------------------------------- */

static const char *st_name(slot_state_t st)
{
    switch (st) {
        case SLOT_FREE:      return "TRONG";
        case SLOT_OCCUPIED:  return "CO XE";
        case SLOT_MISPARKED: return "DO LECH";
        default:             return "?";
    }
}

/* Một tình huống: hàm cho giá trị thật của 2 cảm biến tại thời điểm t ms. */
typedef void (*truth_fn)(uint32_t t, uint8_t *s1, uint8_t *s2);

static void xe_vao(uint32_t t, uint8_t *a, uint8_t *b)    { *a = (t >= 1000U); *b = (t >= 2000U); }
static void xe_ra(uint32_t t, uint8_t *a, uint8_t *b)     { *a = (t < 2000U);  *b = (t < 1000U); }
static void nguoi_qua(uint32_t t, uint8_t *a, uint8_t *b) { *a = (t >= 1000U) && (t < 2500U);
                                                            *b = (t >= 1800U) && (t < 3200U); }
static void do_lech(uint32_t t, uint8_t *a, uint8_t *b)   { *a = (t >= 1000U); *b = 0U; }
/* Người đi chậm qua ô: che S1 trước, rồi cả hai trong nửa giây, rồi chỉ S2.
 * Không trạng thái nào giữ đủ 5 giây liên tục, nhưng tổng thời gian khác
 * trống là 5,5 giây. Đúng ra ô phải giữ nguyên trạng thái trống.
 */
static void nguoi_cham(uint32_t t, uint8_t *a, uint8_t *b)
{
    *a = (t >= 1000U) && (t < 4000U);
    *b = (t >= 3500U) && (t < 6500U);
}

typedef struct {
    const char  *name;
    truth_fn     fn;
    slot_state_t start;
    slot_state_t expect;     /* trạng thái đúng sau tình huống        */
    uint32_t     t_change;   /* lúc xe dừng hẳn, độ trễ tính từ đây   */
} case_t;

#define N_CASE 5U
static const case_t CASES[N_CASE] = {
    { "Xe vao o",          xe_vao,    SLOT_FREE,     SLOT_OCCUPIED,  2000U },
    { "Xe ra khoi o",      xe_ra,     SLOT_OCCUPIED, SLOT_FREE,      2000U },
    { "Nguoi di bo qua o", nguoi_qua, SLOT_FREE,     SLOT_FREE,      0U    },
    { "Xe do lech",        do_lech,   SLOT_FREE,     SLOT_MISPARKED, 1000U },
    { "Nguoi di cham qua o", nguoi_cham, SLOT_FREE,  SLOT_FREE,      0U    },
};

#define TRIAL_MS 16000U

/* Một lượt. Trả về số lần đổi trạng thái, ghi độ trễ tới trạng thái đúng. */
static uint32_t one_trial(const case_t *c, uint8_t win, int32_t noise, uint32_t *seed,
                          int32_t *latency, int verbose)
{
    slot_t s;
    uint8_t a, b;
    slot_init(&s, win);
    c->fn(0U, &a, &b);
    for (uint8_t k = 0U; k < 10U; k++) { slot_tick(&s, a, b); }  /* nạp đầy bộ lọc */
    s.state = c->start;
    s.settle_ms = 0U;

    uint32_t changes = 0U;
    slot_state_t prev = s.state;
    *latency = -1;
    for (uint32_t t = 0U; t < TRIAL_MS; t += SLOT_TICK_MS) {
        c->fn(t, &a, &b);
        if (rng_hit(seed, noise)) { a ^= 1U; }
        if (rng_hit(seed, noise)) { b ^= 1U; }
        slot_tick(&s, a, b);
        if (s.state != prev) {
            changes += 1U;
            if (verbose) {
                printf("    t=%5u ms  %-7s -> %s\n", (unsigned)t, st_name(prev), st_name(s.state));
            }
            if ((s.state == c->expect) && (*latency < 0)) {
                *latency = (int32_t)t - (int32_t)c->t_change;
            }
            prev = s.state;
        }
    }
    if (prev != c->expect) { *latency = -2; }
    return changes;
}

int demo_fsm(int32_t noise)
{
    printf("\nMay trang thai o do (slot_fsm.c). Chu ky %u ms, on dinh %u ms (trong/co xe),\n",
           (unsigned)SLOT_TICK_MS, (unsigned)SLOT_SETTLE_NORM_MS);
    printf("%u ms (do lech), loc trung vi 3 hoac 5 mau. Doi hang so o slot_fsm.h roi make lai.\n",
           (unsigned)SLOT_SETTLE_MISPARK_MS);

    printf("\n1. Tung tinh huong, khong nhieu, in moi lan doi trang thai\n");
    for (uint8_t k = 0U; k < N_CASE; k++) {
        uint32_t seed = 1U;
        int32_t lat;
        printf("  %s (dung phai la %s):\n", CASES[k].name, st_name(CASES[k].expect));
        if (one_trial(&CASES[k], 3U, 0, &seed, &lat, 1) == 0U) {
            printf("    khong doi trang thai\n");
        }
    }

    printf("\n2. Moi tinh huong 1000 luot, nhieu %d phan nghin moi mau moi cam bien.\n", noise);
    printf("   Doi bang --noise. Chi tieu bao cao: den doi trong 3 giay, bao sai duoi 1%%.\n\n");
    printf("  %-20s %-4s %7s %9s %9s %9s\n", "Tinh huong", "Loc", "Dung", "Tre TB", "Tre max", "Bao sai");
    const uint8_t wins[2] = { 3U, 5U };
    for (uint8_t k = 0U; k < N_CASE; k++) {
        for (uint8_t q = 0U; q < 2U; q++) {
            uint32_t seed = 12345U + k, ok = 0U, wrong = 0U;
            int32_t lat_sum = 0, lat_max = 0;
            const uint32_t need = (CASES[k].start == CASES[k].expect) ? 0U : 1U;
            for (uint32_t r = 0U; r < 1000U; r++) {
                int32_t lat;
                const uint32_t ch = one_trial(&CASES[k], wins[q], noise, &seed, &lat, 0);
                if (ch > need) { wrong += 1U; }
                if (lat >= 0) {
                    ok += 1U; lat_sum += lat;
                    if (lat > lat_max) { lat_max = lat; }
                } else if ((lat == -1) && (need == 0U)) {
                    ok += 1U;
                }
            }
            if (need == 0U) {
                printf("  %-20s %-4u %6u%% %9s %9s %6u.%u%%\n", CASES[k].name, (unsigned)wins[q],
                       ok / 10U, "-", "-", wrong / 10U, wrong % 10U);
            } else {
                printf("  %-20s %-4u %6u%% %6d ms %6d ms %6u.%u%%\n", CASES[k].name, (unsigned)wins[q],
                       ok / 10U, (ok > 0U) ? (int)(lat_sum / (int32_t)ok) : 0, (int)lat_max,
                       wrong / 10U, wrong % 10U);
            }
        }
    }
    printf("\n  Dung: luot ket thuc o dung trang thai. Tre: tu luc xe dung han toi luc o\n");
    printf("  doi trang thai, chua tinh thoi gian bus. Bao sai: luot co them it nhat\n");
    printf("  mot lan doi trang thai khong dung.\n\n");
    return 0;
}
