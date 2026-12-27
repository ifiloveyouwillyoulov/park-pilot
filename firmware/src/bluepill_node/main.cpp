/* STM32 Blue Pill — nút cảm biến (tớ bus), quản 3 ô (tổng 6 ô/2 nút), địa chỉ NODE_ADDR.
 *
 * Đèn PC13 trên bo cho biết tình trạng, không cần bóng WS2812:
 *   nháy chậm 1 Hz   nút chạy bình thường, ESP32 vẫn đang hỏi
 *   nháy nhanh 5 Hz  quá 15 giây không nghe ESP32 hỏi (ESP32 chết hoặc đứt bus);
 *                    lúc này cả 3 ô cũng chuyển trắng mờ qua node_watchdog
 *   đứng yên         chính nút bị treo; IWDG 4 giây sẽ tự khởi động lại
 *
 * Chân theo 03-PHAN-CUNG.md mục 4:
 *   PA0..PA5  cảm biến S1/S2 của ô 1..3 (PA6..PA7 dự phòng nếu mở rộng 4 ô/nút)
 *   PA9/PA10  USART1 TX/RX tới MAX485 (hoặc nối thẳng ESP32), PA8 điều khiển DE/RE
 *   PB7       bóng WS2812B rời nối tiếp, TIM4 kênh 2 + DMA1 kênh 7 (ws2812.cpp,
 *             chọn kênh bằng WS2812_TIM_CH trong platformio.ini)
 *   PB10      USART3 TX, nhật ký gỡ lỗi 115200 (nối mạch USB-UART nếu cần xem)
 */
#include <Arduino.h>
#include <IWatchdog.h>
#include <string.h>
#include "ws2812.h"

/* Gói bo Blue Pill định nghĩa macro LED_GREEN = PC13 (và LED_BUILTIN = LED_GREEN),
 * trùng tên enum màu đèn trong bus_node.h. Bỏ macro đi, đèn trên bo gọi thẳng PC13. */
#undef LED_GREEN
#undef LED_BUILTIN
#define PIN_HEARTBEAT PC13

extern "C" {
#include "bus_node.h"
#include "rs485_protocol.h"
}

#ifndef NODE_ADDR
#error "Can dinh nghia NODE_ADDR (1 = khu A, 2 = khu B) trong platformio.ini"
#endif
#ifndef SENSOR_ACTIVE_LOW
#define SENSOR_ACTIVE_LOW 1      /* mô-đun hồng ngoại kéo OUT xuống thấp khi thấy vật */
#endif
#define FILTER_WIN      3U
#define PIN_DE          PA8
#define BUS_BAUD        115200UL
#define FRAME_GAP_MS    5U       /* im giữa chừng quá lâu thì bỏ khung dở */
#define IWDG_TIMEOUT_US 4000000UL

static const uint32_t SENSOR_PIN[SLOT_PER_NODE][2] = {
    { PA0, PA1 }, { PA2, PA3 }, { PA4, PA5 }
};

#ifndef BUS_ON_USART3
#define BUS_ON_USART3 0          /* 1: bus sang USART3 PB10 TX / PB11 RX (bo hỏng chân PA10) */
#endif
#if BUS_ON_USART3
static HardwareSerial BusSerial(PB11, PB10);   /* bus  : USART3 */
#define DebugSerial Serial1                    /* nhật ký: USART1 TX ra PA9 */
#else
static HardwareSerial DebugSerial(PB11, PB10); /* nhật ký: USART3 TX ra PB10 */
#define BusSerial Serial1                      /* bus  : USART1 PA9/PA10 */
#endif
static node_t g_node;

/* Lệnh thử đèn, ghi qua SWD (openocd "mwb <địa chỉ g_ws_cmd> <lệnh>"):
 *   1  nháy 3 lần đỏ, 3 lần xanh lá, 3 lần xanh dương
 *   2  giữ màu g_ws_rgb = {R, G, B} trong 10 giây
 * Xong thì g_ws_cmd về 0 và đèn trở lại hiển thị trạng thái ô. */
extern "C" {
volatile uint8_t g_ws_cmd    = 0U;
volatile uint8_t g_ws_rgb[3] = { 0U, 0U, 0U };
}

static uint8_t   rx_buf[SPG_MAX_FRAME_LEN];
static uint16_t  rx_len  = 0U;
static uint32_t  rx_last = 0U;

static uint8_t read_sensor(uint32_t pin)
{
    const int v = digitalRead(pin);
    return (uint8_t)(SENSOR_ACTIVE_LOW ? (v == LOW) : (v == HIGH));
}

/* 3 bóng rời/nút, 1 bóng/ô: bóng 0 (gần PB7 nhất) = ô 1, bóng 1 = ô 2, bóng 2 = ô 3.
 * (Bảng cũ cho thanh 8 bóng là { {0,1}, {3,4}, {6,7} }.) */
static const uint8_t SLOT_LED[SLOT_PER_NODE][2] = { { 0, 0 }, { 1, 1 }, { 2, 2 } };

/* Màu {R, G, B}, theo thứ tự enum led_t. Để độ sáng thấp (~15 %): 8 bóng sáng hết
 * cũng chỉ ~70 mA, cấp từ cổng USB được, và đủ thấy trên mô hình. */
static const uint8_t LED_RGB[][3] = {
    { 0, 40, 0 },     /* LED_GREEN        trống          */
    { 0, 40, 0 },     /* LED_GREEN_BLINK  giữ chỗ (nháy) */
    { 40, 0, 0 },     /* LED_RED          có xe đỗ đúng  */
    { 40, 24, 0 },    /* LED_YELLOW       đỗ lệch        */
    { 4, 4, 4 },      /* LED_DIM_WHITE    mất liên lạc   */
};
#define BLINK_MS    250U     /* nháy 2 Hz cho ô giữ chỗ */
#define REFRESH_MS  1000U    /* gửi lại dù không đổi, phòng nhiễu làm bóng sai màu */

static void leds_show(const led_t *led, uint32_t now)
{
    static led_t    shown[SLOT_PER_NODE] = { LED_GREEN, LED_GREEN, LED_GREEN };
    static uint8_t  last[WS2812_NLED][3];
    static uint32_t last_send = 0U;
    static const char *const NAME[] = { "xanh", "xanh-nhay", "do", "vang", "trang-mo" };

    for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
        if (led[k] != shown[k]) {
            shown[k] = led[k];
            DebugSerial.print("o ");
            DebugSerial.print(k + 1U);
            DebugSerial.print(" -> ");
            DebugSerial.println(NAME[led[k]]);
        }
    }

    const bool blink_off = ((now / BLINK_MS) & 1U) != 0U;
    uint8_t frame[WS2812_NLED][3] = { { 0 } };
    for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
        const led_t c = led[k];
        if ((c == LED_GREEN_BLINK) && blink_off) { continue; }
        for (uint8_t j = 0U; j < 2U; j++) {
            memcpy(frame[SLOT_LED[k][j]], LED_RGB[c], 3U);
        }
    }

    const bool changed = memcmp(frame, last, sizeof frame) != 0;
    if (!changed && ((now - last_send) < REFRESH_MS)) { return; }
    if (ws2812_show(frame, (uint8_t)WS2812_NLED)) {    /* bận thì thử lại vòng sau */
        memcpy(last, frame, sizeof frame);
        last_send = now;
    }
}

static void ws_fill(uint8_t r, uint8_t g, uint8_t b)
{
    uint8_t frame[WS2812_NLED][3];
    for (uint8_t i = 0U; i < WS2812_NLED; i++) { frame[i][0] = r; frame[i][1] = g; frame[i][2] = b; }
    while (!ws2812_show(frame, (uint8_t)WS2812_NLED)) { }
}

/* Chặn tới ~5,4 s (lệnh 1) hoặc 10 s (lệnh 2): nạp lại IWDG mỗi 100 ms. */
static void wait_ms(uint32_t ms)
{
    const uint32_t t0 = millis();
    while ((millis() - t0) < ms) { IWatchdog.reload(); delay(10); }
}

static void led_test(uint8_t cmd)
{
    static const uint8_t COL[3][3] = { { 80, 0, 0 }, { 0, 80, 0 }, { 0, 0, 80 } };
    static const char *const CNAME[3] = { "do", "xanh la", "xanh duong" };
    if (cmd == 1U) {
        for (uint8_t c = 0U; c < 3U; c++) {
            DebugSerial.print("thu den: nhay 3 lan ");
            DebugSerial.println(CNAME[c]);
            for (uint8_t k = 0U; k < 3U; k++) {
                ws_fill(COL[c][0], COL[c][1], COL[c][2]);
                wait_ms(300);
                ws_fill(0U, 0U, 0U);
                wait_ms(300);
            }
        }
    } else if (cmd == 2U) {
        ws_fill(g_ws_rgb[0], g_ws_rgb[1], g_ws_rgb[2]);
        wait_ms(10000);
    }
}

static void bus_reply(const uint8_t *tx, uint16_t len)
{
    digitalWrite(PIN_DE, HIGH);
    (void)BusSerial.write(tx, len);
    BusSerial.flush();                 /* chờ byte cuối ra khỏi thanh ghi dịch */
    digitalWrite(PIN_DE, LOW);
}

/* Gom byte thành khung theo trường độ dài; đủ khung thì giao cho node_on_frame. */
static void bus_poll(uint32_t now)
{
    if ((rx_len > 0U) && ((now - rx_last) > FRAME_GAP_MS)) { rx_len = 0U; }
    while (BusSerial.available() > 0) {
        const uint8_t b = (uint8_t)BusSerial.read();
        rx_last = now;
        if ((rx_len == 0U) && (b != SPG_SOF0)) { continue; }
        if ((rx_len == 1U) && (b != SPG_SOF1)) { rx_len = 0U; continue; }
        rx_buf[rx_len] = b;
        rx_len++;
        if ((rx_len == 5U) && (rx_buf[4] > SPG_MAX_PAYLOAD)) { rx_len = 0U; continue; }
        if ((rx_len >= 5U) && (rx_len == (uint16_t)(rx_buf[4] + SPG_FRAME_OVERHEAD))) {
            uint8_t tx[SPG_MAX_FRAME_LEN];
            const uint16_t n = node_on_frame(&g_node, rx_buf, rx_len, tx, sizeof tx, now);
            if (n > 0U) { bus_reply(tx, n); }
            rx_len = 0U;
        }
    }
}

void setup()
{
    DebugSerial.begin(115200);
    DebugSerial.print("=== ParkPilot nut ");
    DebugSerial.print(NODE_ADDR);
    DebugSerial.println(" ===");
    if (IWatchdog.isReset(true)) {
        DebugSerial.println("Ly do khoi dong: IWDG (vong lap bi treo)");
    }

    pinMode(PIN_HEARTBEAT, OUTPUT);
    pinMode(PIN_DE, OUTPUT);
    digitalWrite(PIN_DE, LOW);       /* mặc định nghe */
    for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
        pinMode(SENSOR_PIN[k][0], INPUT_PULLUP);   /* hở dây thì đọc là "không có xe" */
        pinMode(SENSOR_PIN[k][1], INPUT_PULLUP);
    }

    BusSerial.begin(BUS_BAUD);       /* USART1 PA9/PA10, hoặc USART3 PB10/PB11 */
#if BUS_TX_OPEN_DRAIN
    /* Thử bus không có MAX3485: nhiều nút chung 1 dây về RX của ESP32. Chân TX để
     * AF open-drain (CNF=11, MODE=01) thì nút rảnh thả dây, không đè nút đang
     * trả lời; ESP32 kéo lên. Bỏ cờ này khi lắp MAX3485 (DI cần mức đẩy kéo). */
#if BUS_ON_USART3
    GPIOB->CRH = (GPIOB->CRH & ~(0xFUL << 8)) | (0xDUL << 8);   /* PB10 */
#else
    GPIOA->CRH = (GPIOA->CRH & ~(0xFUL << 4)) | (0xDUL << 4);   /* PA9  */
#endif
#endif
    ws2812_begin();
    /* Tự kiểm tra đèn: đỏ → xanh lá → xanh dương, mỗi màu 1 giây. Nhìn là biết
     * bóng có nhận đúng định thời và đúng thứ tự màu (driver gửi theo G-R-B). */
    {
        static const uint8_t TEST[3][3] = { { 40, 0, 0 }, { 0, 40, 0 }, { 0, 0, 40 } };
        static const char *const TNAME[3] = { "do", "xanh la", "xanh duong" };
        for (uint8_t c = 0U; c < 3U; c++) {
            uint8_t frame[WS2812_NLED][3];
            for (uint8_t i = 0U; i < WS2812_NLED; i++) { memcpy(frame[i], TEST[c], 3U); }
            while (!ws2812_show(frame, (uint8_t)WS2812_NLED)) { }
            DebugSerial.print("tu kiem tra den: ");
            DebugSerial.println(TNAME[c]);
            delay(1000);
        }
    }
    node_init(&g_node, (uint8_t)NODE_ADDR, FILTER_WIN);
    IWatchdog.begin(IWDG_TIMEOUT_US);
}

void loop()
{
    static uint32_t last_tick = 0U;
    static uint32_t last_beat = 0U;
    static bool     beat      = false;
    const uint32_t  now       = millis();

    bus_poll(now);

    if ((now - last_tick) >= SLOT_TICK_MS) {
        last_tick = now;
        for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
            slot_tick(&g_node.slot[k], read_sensor(SENSOR_PIN[k][0]),
                      read_sensor(SENSOR_PIN[k][1]));
        }
        node_watchdog(&g_node, now);
    }
    if (g_ws_cmd != 0U) {
        led_test(g_ws_cmd);
        g_ws_cmd = 0U;
    }
    leds_show(g_node.led, now);

    const bool master_lost = (now - g_node.last_rx_ms) > OFFLINE_MS;
    if ((now - last_beat) >= (master_lost ? 100U : 500U)) {
        last_beat = now;
        beat = !beat;
        digitalWrite(PIN_HEARTBEAT, beat ? LOW : HIGH);   /* PC13 sáng khi kéo thấp */
    }

    IWatchdog.reload();
}
