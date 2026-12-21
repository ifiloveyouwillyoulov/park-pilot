/* STM32 Blue Pill — nút cảm biến (tớ bus), quản 3 ô (tổng 6 ô/2 nút), địa chỉ NODE_ADDR.
 *
 * Đèn PC13 trên bo cho biết tình trạng, không cần thanh WS2812:
 *   nháy chậm 1 Hz   nút chạy bình thường, ESP32 vẫn đang hỏi
 *   nháy nhanh 5 Hz  quá 15 giây không nghe ESP32 hỏi (ESP32 chết hoặc đứt bus);
 *                    lúc này cả 3 ô cũng chuyển trắng mờ qua node_watchdog
 *   đứng yên         chính nút bị treo; IWDG 4 giây sẽ tự khởi động lại
 *
 * Chân theo 03-PHAN-CUNG.md mục 4:
 *   PA0..PA5  cảm biến S1/S2 của ô 1..3 (PA6..PA7 dự phòng nếu mở rộng 4 ô/nút)
 *   PA9/PA10  USART1 TX/RX tới MAX485, PA8 điều khiển DE/RE
 *   PB6       thanh WS2812 8 bóng, TIM4 kênh 1 + DMA1 kênh 7 (ws2812.cpp)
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

static HardwareSerial DebugSerial(PB11, PB10);
static node_t g_node;

static uint8_t   rx_buf[SPG_MAX_FRAME_LEN];
static uint16_t  rx_len  = 0U;
static uint32_t  rx_last = 0U;

static uint8_t read_sensor(uint32_t pin)
{
    const int v = digitalRead(pin);
    return (uint8_t)(SENSOR_ACTIVE_LOW ? (v == LOW) : (v == HIGH));
}

/* Thanh 8 bóng cho 3 ô: mỗi ô 2 bóng, bóng 2 và 5 tắt làm vạch ngăn.
 * Muốn chia khác thì sửa bảng này (chỉ số bóng tính từ đầu vào DIN). */
static const uint8_t SLOT_LED[SLOT_PER_NODE][2] = { { 0, 1 }, { 3, 4 }, { 6, 7 } };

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

static void bus_reply(const uint8_t *tx, uint16_t len)
{
    digitalWrite(PIN_DE, HIGH);
    (void)Serial1.write(tx, len);
    Serial1.flush();                 /* chờ byte cuối ra khỏi thanh ghi dịch */
    digitalWrite(PIN_DE, LOW);
}

/* Gom byte thành khung theo trường độ dài; đủ khung thì giao cho node_on_frame. */
static void bus_poll(uint32_t now)
{
    if ((rx_len > 0U) && ((now - rx_last) > FRAME_GAP_MS)) { rx_len = 0U; }
    while (Serial1.available() > 0) {
        const uint8_t b = (uint8_t)Serial1.read();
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

    Serial1.begin(BUS_BAUD);         /* USART1 trên PA9/PA10 */
#if BUS_TX_OPEN_DRAIN
    /* Thử bus không có MAX3485: nhiều nút chung 1 dây về RX của ESP32. PA9 để
     * AF open-drain (CNF=11, MODE=01) thì nút rảnh thả dây, không đè nút đang
     * trả lời; ESP32 kéo lên. Bỏ cờ này khi lắp MAX3485 (DI cần mức đẩy kéo). */
    GPIOA->CRH = (GPIOA->CRH & ~(0xFUL << 4)) | (0xDUL << 4);
#endif
    ws2812_begin();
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
    leds_show(g_node.led, now);

    const bool master_lost = (now - g_node.last_rx_ms) > OFFLINE_MS;
    if ((now - last_beat) >= (master_lost ? 100U : 500U)) {
        last_beat = now;
        beat = !beat;
        digitalWrite(PIN_HEARTBEAT, beat ? LOW : HIGH);   /* PC13 sáng khi kéo thấp */
    }

    IWatchdog.reload();
}
