/* guide.cpp — dẫn dừng 3 vùng ở ô trình diễn bằng VL53L0X (mục 2.1.3 c).
 *   d > GUIDE_SLOW_MM                 đèn xanh  (còn xa, tiếp tục tiến)
 *   GUIDE_STOP_MM < d <= GUIDE_SLOW_MM đèn cam   (vùng giảm tốc)
 *   d <= GUIDE_STOP_MM                đèn đỏ    (tới giới hạn, phải dừng)
 *   d > GUIDE_DETECT_MM hoặc đo lỗi   tắt cả 3  (chưa có xe)
 * Cảm biến chạy liên tục chu kỳ 30 ms. Chỉ đọc khi cờ có dữ liệu mới đã bật,
 * nên không chặn vòng lặp chính và không làm chậm chu kỳ quét bus.
 */
#include <Wire.h>
#include <VL53L0X.h>
#include "app.h"
#include "config.h"

static VL53L0X  s_tof;
static bool     s_ok      = false;
static uint16_t s_last_mm = 0U;

static void lights(bool g, bool o, bool r)
{
    digitalWrite(PIN_STOP_GREEN,  g ? HIGH : LOW);
    digitalWrite(PIN_STOP_ORANGE, o ? HIGH : LOW);
    digitalWrite(PIN_STOP_RED,    r ? HIGH : LOW);
}

void guide_begin(void)            /* gọi sau display_begin, vì Wire.begin nằm ở đó */
{
    pinMode(PIN_STOP_GREEN, OUTPUT);
    pinMode(PIN_STOP_ORANGE, OUTPUT);
    pinMode(PIN_STOP_RED, OUTPUT);
    lights(false, false, false);

    s_tof.setTimeout(50);
    s_ok = s_tof.init();
    if (!s_ok) {
        Serial.println("VL53L0X: KHONG THAY o 0x29, tat dan dung");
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

    const uint16_t mm = s_tof.readRangeContinuousMillimeters();
    if (s_tof.timeoutOccurred() || (mm > GUIDE_DETECT_MM)) {
        s_last_mm = 0U;
        lights(false, false, false);
        return;
    }
    s_last_mm = mm;
    if (mm <= GUIDE_STOP_MM)      { lights(false, false, true); }
    else if (mm <= GUIDE_SLOW_MM) { lights(false, true, false); }
    else                          { lights(true, false, false); }
}

uint16_t guide_last_mm(void) { return s_last_mm; }
