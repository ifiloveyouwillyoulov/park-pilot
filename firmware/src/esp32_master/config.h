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
/* Mức tín hiệu khi thấy xe, riêng từng IR. Mô-đun LM393: OUT xuống 0 khi thấy xe.
 * 27/12: D25 từng báo "có xe" liên tục nhưng đèn mô-đun không sáng -> lỗi dây/nguồn
 * mô-đun, không phải ngược mức; giữ 1. Mô-đun nào thật sự ngược thì đặt 0. */
#define GATE_IN_IR_ACTIVE_LOW    1
#define GATE_OUT_IR_ACTIVE_LOW   1
/* SG90: ~11,1 µs/độ (500 µs = 0°, 2500 µs = 180°); TĂNG xung = quay NGƯỢC chiều kim
 * đồng hồ (nhìn từ trên trục), GIẢM xung = quay THEO chiều kim đồng hồ.
 * 27/12: mỗi servo mở đúng 90° từ vị trí nghỉ (đóng), chiều ngược nhau:
 *   cổng vào (GPIO18, theo IR D23): CHỐT 27/12 — đóng 667, mở 1667 µs (90° ngược chiều kim đồng hồ)
 *   cổng ra  (GPIO19, theo IR D25): CHỐT 27/12 — đóng 1667, mở 667 µs (90° theo chiều kim đồng hồ)
 * Muốn đổi chiều servo nào thì tráo 2 số CLOSED/OPEN của servo đó. */
#define SERVO_IN_CLOSED_US    667U   /* 27/12: tráo lại theo thử thật (đóng/mở bị ngược) */
#define SERVO_IN_OPEN_US     1667U
#define SERVO_OUT_CLOSED_US  1667U   /* 27/12: tráo theo thử thật (đóng/mở bị ngược) */
#define SERVO_OUT_OPEN_US     667U
#define SERVO_MIN_US       500U   /* 0 độ hết dải SG90, chỉ dùng cho lệnh thử '3' */
#define SERVO_MAX_US      2500U   /* 180 độ hết dải SG90 */
#define GATE_DEBOUNCE_MS   100U
#define GATE_CLOSE_DELAY_MS 2000U /* mở xong (hoặc xe đã qua hẳn) 2 s thì hạ về vị trí nghỉ */
#define GATE_RETRY_MS      2000U  /* hết chỗ mà xe vẫn chờ ở cổng: bao lâu thử lại */

/* ---- mũi tên tại nút giao. GIẢ ĐỊNH: chân chưa có trong 03-PHAN-CUNG.md ---- */
#define PIN_ARROW_LEFT    26
#define PIN_ARROW_RIGHT   27
#define PIN_ARROW_STRAIGHT 32
#define ARROW_HOLD_MS     15000U  /* giữ mũi tên sau khi chỉ định ô */
/* Nhánh 0 = Khu A rẽ TRÁI, nhánh 1 = Khu B rẽ PHẢI (06-QUY-TRINH-9-BUOC.md, đầu ra
 * mũi tên). Đổi theo mặt bằng thật. Hết chỗ hoặc không có xe thì tắt cả 3 mũi tên.
 * Từ 27/12 mũi tên hiện trên OLED, 3 LED này không bắt buộc lắp. */
#define ARROW_BRANCH0     PIN_ARROW_LEFT
#define ARROW_BRANCH1     PIN_ARROW_RIGHT

/* ---- đèn giao thông dẫn dừng ở ô trình diễn (VL53L0X) ---- */
#define PIN_STOP_GREEN    33
#define PIN_STOP_YELLOW   13
#define PIN_STOP_RED      14
/* 3 vùng 2 cm - 4 cm - 6,5 cm + chống nháy (ngưỡng nhóm chốt 27/12).
 * d = số đo - OFFSET_MM (bù sai số vùng sát mặt của VL53L0X).
 *   d <= ZONE_RED_MM      đỏ   : DỪNG NGAY (đỗ okay)
 *   d <= ZONE_YELLOW_MM   vàng : sắp tới, GIẢM TỐC
 *   d >  ZONE_YELLOW_MM   xanh : TIẾN VÀO (<= ZONE_GREEN_MM) / SẴN SÀNG (xa hơn) */
#define OFFSET_MM           12U
#define ZONE_RED_MM         22U   /* <= 2,2 cm */
#define ZONE_YELLOW_MM      42U   /* 2,2 - 4,2 cm */
#define ZONE_GREEN_MM       65U   /* 4,2 - 6,5 cm */
#define HYST_MM              4U   /* phải vượt ngưỡng 4 mm mới đổi vùng */
#define STABLE_COUNT_NEED    3U   /* 3 lần đo liên tiếp cùng vùng mới đổi màu */
#define GUIDE_PERIOD_MS     30U   /* Bảng 2.1; 3 lần đo = ~90 ms */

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
