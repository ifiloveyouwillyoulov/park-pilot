/* display.cpp — biển cổng: số ô trống từng khu và ô vừa chỉ định (Bảng 2.2, 4.2).
 * Báo cáo chưa chốt loại màn hình (OLED hoặc LCD, 03-PHAN-CUNG.md mục 2), nên
 * lúc khởi động quét I2C rồi tự chọn:
 *   0x27 / 0x3F  LCD 16x2 qua mạch PCF8574
 *   0x3C / 0x3D  OLED SSD1306 128x64 (chế độ chữ U8x8)
 * Không thấy màn hình thì chỉ in ra cổng nối tiếp, phần còn lại vẫn chạy.
 * Khu mất liên lạc hiện "--" và không được cộng vào tổng chỗ trống (mục 2.1.3 b).
 * OLED: hàng trên là số chỗ còn lại (chữ to) và số trống từng khu; nửa dưới là
 * mũi tên lớn gợi ý rẽ TRAI (Khu A) / PHAI (Khu B) theo ô hàm chi phí sẽ chọn,
 * 15 s sau khi chỉ định ô thì đổi thành "vao o N" của xe vừa vào.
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
static uint8_t  s_arrow_shown = 0xFFU;   /* mũi tên đang vẽ trên OLED (0xFF = không) */

typedef enum { DIR_LEFT = 0, DIR_STRAIGHT, DIR_RIGHT } dir_t;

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

/* Mũi tên 32x32 điểm (4x4 ô chữ U8x8), vẽ bằng công thức nên không cần bảng ảnh.
 * Mũi tên "thẳng" chĩa lên: đầu tam giác ở 16 hàng trên, thân rộng 12 điểm ở dưới.
 * Trái/phải là mũi tên thẳng xoay 90 độ. */
static bool arrow_up_px(uint8_t u, uint8_t v)
{
    if (v < 16U) {                                    /* đầu mũi tên */
        const int d = (int)u * 2 - 31;                /* khoảng cách tới trục, x2 */
        return (d <= (int)v * 2 + 1) && (d >= -((int)v * 2 + 1));
    }
    return (u >= 10U) && (u <= 21U) && (v <= 30U);   /* thân */
}

static bool arrow_px(dir_t dir, uint8_t x, uint8_t y)
{
    if (dir == DIR_LEFT)  { return arrow_up_px(y, x); }
    if (dir == DIR_RIGHT) { return arrow_up_px(y, (uint8_t)(31U - x)); }
    return arrow_up_px(x, y);
}

static void draw_arrow(dir_t dir, const char *sub)
{
    static const char *const NAME[3] = { "TRAI", "THANG", "PHAI" };
    for (uint8_t r = 4U; r < 8U; r++) { s_oled.clearLine(r); }
    for (uint8_t ty = 0U; ty < 4U; ty++) {
        uint8_t tiles[32];                            /* 4 ô ngang x 8 cột */
        for (uint8_t tx = 0U; tx < 4U; tx++) {
            for (uint8_t c = 0U; c < 8U; c++) {
                uint8_t col = 0U;                     /* 1 byte = 8 điểm dọc, bit 0 ở trên */
                for (uint8_t b = 0U; b < 8U; b++) {
                    if (arrow_px(dir, (uint8_t)(tx * 8U + c), (uint8_t)(ty * 8U + b))) {
                        col |= (uint8_t)(1U << b);
                    }
                }
                tiles[tx * 8U + c] = col;
            }
        }
        s_oled.drawTile(1U, (uint8_t)(4U + ty), 4U, tiles);
    }
    s_oled.draw2x2String(6U, 4U, NAME[dir]);
    s_oled.drawString(6U, 7U, sub);
}

/* Hướng đi tới ô theo nhánh: nhánh 0 = Khu A, nhánh 1 = Khu B (config.h). */
static dir_t slot_dir(uint8_t slot)
{
    const uint8_t pin = (g_park.branch_of[slot] == 0U) ? (uint8_t)ARROW_BRANCH0
                                                        : (uint8_t)ARROW_BRANCH1;
    if (pin == PIN_ARROW_LEFT)  { return DIR_LEFT; }
    if (pin == PIN_ARROW_RIGHT) { return DIR_RIGHT; }
    return DIR_STRAIGHT;
}

/* ---- OLED: mỗi hàng chữ (0..7) có bản nhớ, nội dung không đổi thì không ghi I2C ---- */
static char s_row[8][18];

static void oled_small(uint8_t row, const char *txt)
{
    char pad[18];
    (void)snprintf(pad, sizeof pad, " %-16s", txt);  /* ký tự đầu ' ' = chữ thường */
    if (strcmp(pad, s_row[row]) == 0) { return; }
    memcpy(s_row[row], pad, sizeof pad);
    s_oled.drawString(0U, row, &pad[1]);
}

static bool oled_big(uint8_t row, const char *txt)    /* chữ 2x2: chiếm hàng row, row+1; true nếu vừa vẽ lại */
{
    char pad[18];
    (void)snprintf(pad, sizeof pad, "B%-8s", txt);   /* ký tự đầu 'B' = chữ to */
    if (strcmp(pad, s_row[row]) == 0) { return false; }
    memcpy(s_row[row], pad, sizeof pad);
    s_row[row + 1U][0] = '\0';
    s_oled.clearLine(row);
    s_oled.clearLine((uint8_t)(row + 1U));
    s_oled.draw2x2String(0U, row, &pad[1]);
    return true;
}

static void oled_forget(void) { memset(s_row, 0, sizeof s_row); s_arrow_shown = 0xFFU; }

static const weights_t W_DISP = { W1, W2, W3, W4 };

/* Màn hình OLED 128x64:
 *   hàng 0-1  CON n cho  (chữ to)  | HET CHO | LOI BUS
 *   hàng 2    Khu A:x  B:y         ("--" = khu mất liên lạc)
 *   hàng 3    "Goi y huong di:" hoặc "Moi vao o N:" (15 s sau khi chỉ định ô)
 *   hàng 4-7  mũi tên lớn TRAI/PHAI + "khu A"/"vao o N"
 * Gợi ý = ô hàm chi phí sẽ chọn cho xe kế tiếp (alloc_choose chỉ đọc, không giữ chỗ). */
static void oled_update(uint8_t fa, uint8_t fb, unsigned total, bool recent, uint32_t now)
{
    (void)now;
    char b[24];
    const bool bus_dead = (fa == 0xFFU) && (fb == 0xFFU);

    if (bus_dead)          { (void)oled_big(0U, "LOI BUS"); }
    else if (total == 0U)  { (void)oled_big(0U, "HET CHO"); }
    else {
        (void)snprintf(b, sizeof b, "CON %u", total);
        if (oled_big(0U, b)) { s_oled.drawString(11U, 1U, "cho"); }   /* cạnh chữ to */
    }

    char za[8], zb[8];
    zone_txt(za, sizeof za, 'A', fa);
    zone_txt(zb, sizeof zb, 'B', fb);
    (void)snprintf(b, sizeof b, "Khu %s  %s", za, zb);
    oled_small(2U, b);

    uint8_t slot = NO_SLOT;
    if (recent && (g_assign.slot != NO_SLOT)) {
        slot = g_assign.slot;
        (void)snprintf(b, sizeof b, "Moi vao o %u:", (unsigned)(slot + 1U));
    } else if (!bus_dead) {
        slot = alloc_choose(&g_park, &W_DISP, POLICY_PARKPILOT);
        (void)snprintf(b, sizeof b, "Goi y huong di:");
    } else {
        b[0] = '\0';
    }
    oled_small(3U, (slot == NO_SLOT) ? "" : b);

    if (slot != NO_SLOT) {
        const dir_t   d   = slot_dir(slot);
        const uint8_t key = (uint8_t)(((recent ? 1U : 0U) << 7) | ((uint8_t)d << 4) | slot);
        if (key != s_arrow_shown) {
            char sub[12];
            if (recent) { (void)snprintf(sub, sizeof sub, "vao o %u", (unsigned)(slot + 1U)); }
            else        { (void)snprintf(sub, sizeof sub, "khu %c", (slot < SLOT_PER_NODE) ? 'A' : 'B'); }
            draw_arrow(d, sub);
            s_arrow_shown = key;
            for (uint8_t r = 4U; r < 8U; r++) { s_row[r][0] = '\0'; }
        }
    } else {
        if (s_arrow_shown != 0xFFU) {
            for (uint8_t r = 4U; r < 8U; r++) { s_oled.clearLine(r); s_row[r][0] = '\0'; }
            s_arrow_shown = 0xFFU;
        }
        oled_small(4U, "");
        oled_small(5U, bus_dead ? "  Kiem tra bus" : "  Bai da day");
        oled_small(6U, bus_dead ? "" : "  Vui long cho");
        oled_small(7U, "");
    }
}

void display_update(uint32_t now)
{
    if ((now - s_last_ms) < 250U) { return; }              /* << 3 s (Bảng 4.2) */
    s_last_ms = now;

    const uint8_t fa = zone_free(0U);
    const uint8_t fb = zone_free(1U);
    const unsigned total = (unsigned)(((fa == 0xFFU) ? 0U : fa) + ((fb == 0xFFU) ? 0U : fb));
    const bool recent = (g_assign.at_ms != 0U) && ((now - g_assign.at_ms) < ARROW_HOLD_MS);

    if (s_kind == DISP_OLED) { oled_update(fa, fb, total, recent, now); return; }

    /* LCD 16x2 (dự phòng): 2 dòng chữ */
    char za[8], zb[8], l0[24], l1[24];
    zone_txt(za, sizeof za, 'A', fa);
    zone_txt(zb, sizeof zb, 'B', fb);
    (void)snprintf(l0, sizeof l0, "Trong %s %s", za, zb);
    if (recent && (g_assign.slot != NO_SLOT)) {
        (void)snprintf(l1, sizeof l1, "Vao o %u  %s", (unsigned)(g_assign.slot + 1U),
                       (slot_dir(g_assign.slot) == DIR_LEFT) ? "<TRAI" : "PHAI>");
    } else if (total == 0U) {
        (void)snprintf(l1, sizeof l1, "HET CHO  0");
    } else {
        (void)snprintf(l1, sizeof l1, "Con %u cho", total);
    }
    put_line(0U, l0);
    put_line(1U, l1);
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
    for (uint8_t d = 0U; d < 3U; d++) {
        static const char *const DN[3] = { "trai", "thang", "phai" };
        Serial.printf("Thu OLED: mui ten %s\n", DN[d]);
        draw_arrow((dir_t)d, "vao o 1");
        test_wait(1000U);
    }
    s_oled.clearDisplay();
    memset(s_shown, 0, sizeof s_shown);      /* ép vẽ lại màn hình thường */
    oled_forget();
    Serial.println("Thu OLED: xong");
}
