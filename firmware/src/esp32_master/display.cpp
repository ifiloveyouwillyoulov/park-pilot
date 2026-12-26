/* display.cpp — biển cổng: số ô trống từng khu và ô vừa chỉ định (Bảng 2.2, 4.2).
 * Báo cáo chưa chốt loại màn hình (OLED hoặc LCD, 03-PHAN-CUNG.md mục 2), nên
 * lúc khởi động quét I2C rồi tự chọn:
 *   0x27 / 0x3F  LCD 16x2 qua mạch PCF8574
 *   0x3C / 0x3D  OLED SSD1306 128x64 (chế độ chữ U8x8)
 * Không thấy màn hình thì chỉ in ra cổng nối tiếp, phần còn lại vẫn chạy.
 * Khu mất liên lạc hiện "--" và không được cộng vào tổng chỗ trống (mục 2.1.3 b).
 */
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <U8x8lib.h>
#include "app.h"
#include "config.h"
#include <esp_task_wdt.h>

typedef enum { DISP_NONE = 0, DISP_LCD, DISP_OLED } disp_kind_t;

static disp_kind_t        s_kind = DISP_NONE;
static LiquidCrystal_I2C *s_lcd  = NULL;
static U8X8_SSD1306_128X64_NONAME_HW_I2C s_oled(U8X8_PIN_NONE);
static char s_shown[4][17];
static uint32_t s_last_ms = 0U;

uint8_t zone_free(uint8_t zone)
{
    if (g_master.online[zone] == 0U) { return 0xFFU; }
    uint8_t n = 0U;
    for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
        if (g_park.state[(zone * SLOT_PER_NODE) + k] == SLOT_FREE) { n++; }
    }
    return n;
}

static bool i2c_present(uint8_t addr)
{
    Wire.beginTransmission(addr);
    return Wire.endTransmission() == 0;
}

void display_begin(void)
{
    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(400000);

    Serial.print("I2C thay:");
    for (uint8_t a = 1U; a < 127U; a++) {
        if (i2c_present(a)) { Serial.printf(" 0x%02X", a); }
    }
    Serial.println();

    const uint8_t lcd_addr[]  = { 0x27, 0x3F };
    const uint8_t oled_addr[] = { 0x3C, 0x3D };
    for (uint8_t i = 0U; (i < 2U) && (s_kind == DISP_NONE); i++) {
        if (i2c_present(oled_addr[i])) {
            s_oled.setI2CAddress((uint8_t)(oled_addr[i] << 1));
            s_oled.begin();
            s_oled.setFont(u8x8_font_chroma48medium8_r);
            s_kind = DISP_OLED;
            Serial.printf("Man hinh: OLED SSD1306 tai 0x%02X\n", oled_addr[i]);
        } else if (i2c_present(lcd_addr[i])) {
            s_lcd = new LiquidCrystal_I2C(lcd_addr[i], 16, 2);
            s_lcd->init();
            s_lcd->backlight();
            s_kind = DISP_LCD;
            Serial.printf("Man hinh: LCD 16x2 tai 0x%02X\n", lcd_addr[i]);
        } else {
            /* thử địa chỉ kế tiếp */
        }
    }
    if (s_kind == DISP_NONE) { Serial.println("Man hinh: KHONG THAY, chi in ra cong noi tiep"); }
    memset(s_shown, 0, sizeof s_shown);
}

static void zone_txt(char *out, size_t cap, char name, uint8_t f)
{
    if (f == 0xFFU) { (void)snprintf(out, cap, "%c:--", name); }
    else            { (void)snprintf(out, cap, "%c:%u", name, (unsigned)f); }
}

static void put_line(uint8_t row, const char *txt)
{
    char pad[17];
    (void)snprintf(pad, sizeof pad, "%-16s", txt);
    if (strcmp(pad, s_shown[row]) == 0) { return; }       /* không đổi thì không ghi I2C */
    memcpy(s_shown[row], pad, sizeof pad);
    if (s_kind == DISP_LCD) {
        s_lcd->setCursor(0, row);
        s_lcd->print(pad);
    } else if (s_kind == DISP_OLED) {
        s_oled.drawString(0, (uint8_t)(row * 2U), pad);   /* cách dòng cho dễ đọc */
    } else {
        /* không có màn hình */
    }
}

void display_update(uint32_t now)
{
    if ((now - s_last_ms) < 250U) { return; }              /* << 3 s (Bảng 4.2) */
    s_last_ms = now;

    const uint8_t fa = zone_free(0U);
    const uint8_t fb = zone_free(1U);
    const unsigned total = (unsigned)(((fa == 0xFFU) ? 0U : fa) + ((fb == 0xFFU) ? 0U : fb));

    char za[8], zb[8], l0[24], l1[24], l2[24], l3[24];
    zone_txt(za, sizeof za, 'A', fa);
    zone_txt(zb, sizeof zb, 'B', fb);
    (void)snprintf(l0, sizeof l0, "Trong %s %s", za, zb);

    const bool recent = (g_assign.at_ms != 0U) && ((now - g_assign.at_ms) < ARROW_HOLD_MS);
    if (recent && (g_assign.slot == NO_SLOT)) {
        (void)snprintf(l1, sizeof l1, "HET CHO  0");
    } else if (recent) {
        (void)snprintf(l1, sizeof l1, "Moi vao o %u", (unsigned)(g_assign.slot + 1U));
    } else if (total == 0U) {
        (void)snprintf(l1, sizeof l1, "HET CHO  0");
    } else {
        (void)snprintf(l1, sizeof l1, "Con %u cho", total);
    }
    put_line(0U, l0);
    put_line(1U, l1);

    if (s_kind == DISP_OLED) {               /* OLED có thêm 2 dòng */
        const uint16_t mm = guide_last_mm();
        if (mm == 0U) { (void)snprintf(l2, sizeof l2, "Dan dung: --"); }
        else          { (void)snprintf(l2, sizeof l2, "Dan dung:%4umm", (unsigned)mm); }
        (void)snprintf(l3, sizeof l3, "Bus loi %lu", (unsigned long)g_master.err_frames);
        put_line(2U, l2);
        put_line(3U, l3);
    }
}

/* Lệnh '4': thử riêng màn hình, không cần nút nào trên bus.
 * Sáng toàn màn hình -> tắt -> chữ to -> đảo màu nháy 3 lần -> đếm 3-2-1,
 * xong vẽ lại màn hình thường. Mỗi bước nạp lại TWDT (khoá cả ~6 s). */
static void test_wait(uint32_t ms)
{
    const uint32_t t0 = millis();
    while ((millis() - t0) < ms) { esp_task_wdt_reset(); delay(10); }
}

void display_test(void)
{
    if (s_kind != DISP_OLED) {
        Serial.println("Thu man hinh: chi ho tro OLED, hien khong thay OLED");
        return;
    }
    Serial.println("Thu OLED: sang het");
    s_oled.fillDisplay();
    test_wait(1000U);
    Serial.println("Thu OLED: tat het");
    s_oled.clearDisplay();
    test_wait(700U);

    Serial.println("Thu OLED: chu to");
    s_oled.draw2x2String(0U, 0U, "PARK");
    s_oled.draw2x2String(0U, 2U, "PILOT");
    s_oled.drawString(0U, 5U, "Nhom 17");
    s_oled.drawString(0U, 7U, "OLED OK  0x3C");
    test_wait(1500U);

    Serial.println("Thu OLED: dao mau 3 lan");
    for (uint8_t i = 0U; i < 3U; i++) {
        s_oled.setInverseFont(1);
        s_oled.drawString(0U, 7U, "OLED OK  0x3C   ");
        test_wait(300U);
        s_oled.setInverseFont(0);
        s_oled.drawString(0U, 7U, "OLED OK  0x3C   ");
        test_wait(300U);
    }

    s_oled.clearDisplay();
    for (uint8_t n = 3U; n > 0U; n--) {
        char b[2] = { (char)('0' + n), '\0' };
        Serial.printf("Thu OLED: %u\n", (unsigned)n);
        s_oled.draw2x2String(7U, 3U, b);
        test_wait(500U);
    }
    s_oled.clearDisplay();
    memset(s_shown, 0, sizeof s_shown);      /* ép vẽ lại màn hình thường */
    Serial.println("Thu OLED: xong");
}
