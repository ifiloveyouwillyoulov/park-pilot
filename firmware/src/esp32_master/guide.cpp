/* guide.cpp — đèn giao thông dẫn dừng ở ô trình diễn bằng VL53L0X (mục 2.1.3 c).
 * Ngưỡng ở config.h (OFFSET_MM, ZONE_*_MM, HYST_MM, STABLE_COUNT_NEED):
 *   d <= 2,2 cm         ĐỎ    -> DUNG NGAY (đỗ okay)
 *   2,2 cm < d <= 4,2   VÀNG  -> GIAM TOC (sắp tới)
 *   4,2 cm < d <= 6,5   XANH  -> TIEN VAO
 *   d > 6,5 cm          XANH  -> SAN SANG (chưa có xe / còn xa)
 * Chống nháy 2 lớp: (1) trễ ngưỡng HYST_MM — đang ở vùng gần thì phải ra xa hơn
 * ngưỡng + 4 mm mới đổi, đang ở xa thì phải vào gần hơn ngưỡng − 4 mm; (2) vùng mới
 * phải lặp lại STABLE_COUNT_NEED lần đo liên tiếp mới đổi màu.
 * Cảm biến đo liên tục 30 ms, chỉ đọc khi có số đo mới nên không chặn vòng lặp.
 * Không thấy cảm biến thì tắt cả 3 đèn.
 */
#include <Wire.h>
#include <VL53L0X.h>
#include "app.h"
#include "config.h"

typedef enum { Z_RED = 0, Z_YELLOW, Z_NEAR_GREEN, Z_FAR_GREEN, Z_NONE = 0xFF } zone_t;

static const uint16_t THR[3] = { ZONE_RED_MM, ZONE_YELLOW_MM, ZONE_GREEN_MM };
static const char *const ZONE_TXT[4] = {
    "DO    (<= 2cm) -> DUNG NGAY!",
    "VANG  (2-4cm)  -> GIAM TOC",
    "XANH  (4-6cm)  -> TIEN VAO",
    "XANH  (> 6cm)  -> SAN SANG",
};

static VL53L0X  s_tof;
static bool     s_ok        = false;
static uint16_t s_last_mm   = 0U;
static uint8_t  s_confirmed = Z_NONE;
static uint8_t  s_cand      = Z_NONE;
static uint8_t  s_cand_n    = 0U;

static void set_traffic_light(bool r, bool y, bool g)
{
    digitalWrite(PIN_STOP_RED,    r ? HIGH : LOW);
    digitalWrite(PIN_STOP_YELLOW, y ? HIGH : LOW);
    digitalWrite(PIN_STOP_GREEN,  g ? HIGH : LOW);
}

/* Vùng của d, có trễ quanh vùng đang chốt `cur`. Ngưỡng cách nhau ~20 mm >> 2×HYST
 * nên đếm số ngưỡng bị vượt vẫn đúng thứ tự. */
static uint8_t zone_of(uint16_t d, uint8_t cur)
{
    uint8_t z = 0U;
    for (uint8_t k = 0U; k < 3U; k++) {
        uint16_t t = THR[k];
        if (cur != Z_NONE) { t = (cur <= k) ? (uint16_t)(t + HYST_MM) : (uint16_t)(t - HYST_MM); }
        if (d > t) { z = (uint8_t)(k + 1U); }
    }
    return z;
}

static void apply(uint8_t z)
{
    if (z == Z_RED)         { set_traffic_light(true,  false, false); }
    else if (z == Z_YELLOW) { set_traffic_light(false, true,  false); }
    else                    { set_traffic_light(false, false, true);  }
    Serial.printf("[dan dung] %s  (d=%u mm)\n", ZONE_TXT[z], (unsigned)s_last_mm);
}

void guide_begin(void)            /* gọi sau display_begin, vì Wire.begin nằm ở đó */
{
    pinMode(PIN_STOP_GREEN, OUTPUT);
    pinMode(PIN_STOP_YELLOW, OUTPUT);
    pinMode(PIN_STOP_RED, OUTPUT);
    set_traffic_light(false, false, false);

    s_tof.setTimeout(50);
    s_ok = s_tof.init();
    if (!s_ok) {
        Serial.println("VL53L0X: KHONG THAY o 0x29, tat den giao thong");
        return;
    }
    s_tof.setMeasurementTimingBudget(GUIDE_PERIOD_MS * 1000UL - 3000UL);
    s_tof.startContinuous(GUIDE_PERIOD_MS);
    Serial.println("VL53L0X: OK, do lien tuc 30 ms");
}

void guide_update(uint32_t now)
{
    (void)now;
    if (!s_ok) { return; }
    if ((s_tof.readReg(VL53L0X::RESULT_INTERRUPT_STATUS) & 0x07U) == 0U) { return; }

    const uint16_t raw = s_tof.readRangeContinuousMillimeters();
    if (s_tof.timeoutOccurred()) { return; }          /* lỗi đọc: giữ nguyên đèn */

    /* Ngoài tầm (~8190) cũng rơi vào "xanh, sẵn sàng". */
    const uint16_t d = (raw > OFFSET_MM) ? (uint16_t)(raw - OFFSET_MM) : 0U;
    s_last_mm = d;

    const uint8_t z = zone_of(d, s_confirmed);
    if (z == s_confirmed) { s_cand_n = 0U; return; }
    if (z != s_cand) { s_cand = z; s_cand_n = 0U; }
    s_cand_n++;
    if (s_cand_n >= STABLE_COUNT_NEED) {
        s_confirmed = z;
        s_cand_n    = 0U;
        apply(z);
    }
}

uint16_t guide_last_mm(void) { return s_last_mm; }
