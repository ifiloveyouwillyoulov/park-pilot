/* config.h — chân và ngưỡng của bộ trung tâm ESP32.
 * Chân lấy theo 03-PHAN-CUNG.md mục 3. Ngưỡng lấy theo báo cáo Chương 2
 * (Bảng 2.1, 2.2, 2.7, 2.10). Chỗ nào là giả định thì ghi rõ "GIẢ ĐỊNH".
 */
#ifndef PP_CONFIG_H
#define PP_CONFIG_H

#include <stdint.h>

/* ---- bus RS-485 (UART2, ESP32 tự lái DE) ---- */
#define PIN_BUS_TX        17
#define PIN_BUS_RX        16
#define PIN_BUS_DE         4
#define BUS_BAUD          115200UL
#define REPLY_TIMEOUT_MS  20U     /* 2 nút cùng im vẫn nằm trong 50 ms (Bảng 2.7) */
/* Chu kỳ hỏi bus của ESP32. Thiết kế (POLL_MS, mã lõi sim/) là 500 ms; 22/12 hạ
 * xuống 100 ms để đèn đổi màu nhanh hơn ~0,4 s. 1 vòng 2 nút tối đa ~42 ms. */
#define BUS_PERIOD_MS    100U

/* ---- I2C: VL53L0X (0x29) và màn hình ---- */
#define PIN_SDA           21
#define PIN_SCL           22

/* ---- cổng: hồng ngoại (cấp 3,3 V, nối thẳng) và servo SG90 (nguồn DC riêng) ---- */
#define PIN_GATE_IN_IR    23
#define PIN_GATE_OUT_IR   25
#define PIN_SERVO_IN      18
#define PIN_SERVO_OUT     19
#define GATE_IR_ACTIVE_LOW   1    /* GIẢ ĐỊNH: mô-đun LM393 kéo OUT xuống khi thấy xe */
/* SG90: ~11,1 µs/độ (500 µs = 0°, 2500 µs = 180°); tăng xung thì quay ngược chiều
 * kim đồng hồ (nhìn từ trên trục). 21/12: vị trí đóng dời 30° theo chiều kim đồng hồ
 * so với 1000 µs cũ (1000 − 30 × 11,1 ≈ 667), mở vẫn quay đúng 90° từ vị trí đóng.
 * Nếu servo quay ngược với ý muốn thì đổi thành 1333U / 2333U. */
#define SERVO_CLOSED_US    667U   /* vị trí đóng (trạng thái ban đầu) */
#define SERVO_OPEN_US     1667U   /* đóng + 90° */
#define SERVO_MIN_US       500U   /* 0 độ hết dải SG90, chỉ dùng cho lệnh thử '3' */
#define SERVO_MAX_US      2500U   /* 180 độ hết dải SG90 */
#define GATE_DEBOUNCE_MS   100U
#define GATE_CLOSE_DELAY_MS 1500U /* xe đã qua hẳn bao lâu thì hạ thanh chắn */

/* ---- mũi tên tại nút giao. GIẢ ĐỊNH: chân chưa có trong 03-PHAN-CUNG.md ---- */
#define PIN_ARROW_LEFT    26
#define PIN_ARROW_RIGHT   27
#define PIN_ARROW_STRAIGHT 32
#define ARROW_HOLD_MS     15000U  /* giữ mũi tên sau khi chỉ định ô */
/* GIẢ ĐỊNH: nhánh 0 (lối gần cổng) rẽ trái, nhánh 1 (lối phía trong) đi thẳng.
 * Đổi theo mặt bằng thật. Hết chỗ hoặc không có xe thì tắt cả 3 mũi tên. */
#define ARROW_BRANCH0     PIN_ARROW_LEFT
#define ARROW_BRANCH1     PIN_ARROW_STRAIGHT

/* ---- đèn dẫn dừng 3 vùng ở ô trình diễn. GIẢ ĐỊNH: chân chưa có trong tài liệu ---- */
#define PIN_STOP_GREEN    33
#define PIN_STOP_ORANGE   13
#define PIN_STOP_RED      14
/* Ngưỡng thật 90 cm và 30 cm (mục 2.1.3), chia theo tỉ lệ tấm trình diễn.
 * GIẢ ĐỊNH tỉ lệ 1:10, chỉnh lại khi có tấm thật. */
#define GUIDE_SLOW_MM       90U
#define GUIDE_STOP_MM       30U
#define GUIDE_DETECT_MM    300U   /* xa hơn mức này coi như chưa có xe, tắt đèn */
#define GUIDE_PERIOD_MS     30U   /* Bảng 2.1 */

/* ---- đèn nhịp tim, watchdog, nhật ký ---- */
#ifndef PIN_HEARTBEAT
#define PIN_HEARTBEAT      2      /* đèn trên bo esp32dev; Vietduino khác thì đổi qua build_flags */
#endif
#define WDT_TIMEOUT_S      8U     /* dư cho lần nối MQTT chặn tối đa ~3 s */
#define LOG_PERIOD_MS   5000U

/* ---- thuật toán (Bảng 2.10) ---- */
#define RESERVE_SEC        60
#define W1 350
#define W2 350
#define W3 150
#define W4 150

/* ---- MQTT ---- */
#define MQTT_PORT          1883
#define MQTT_TOPIC_STATUS  "parkpilot/status"
#define MQTT_TOPIC_ALERT   "parkpilot/alert"
#define MQTT_TOPIC_ONLINE  "parkpilot/online"   /* LWT: "0" khi ESP32 mất kết nối */

#endif
