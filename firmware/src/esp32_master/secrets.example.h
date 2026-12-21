/* Chép tệp này thành secrets.h (cùng thư mục) rồi điền thông tin thật.
 * secrets.h đã nằm trong .gitignore, không bị đẩy lên GitHub.
 * Không có secrets.h thì firmware vẫn chạy, chỉ tắt Wi-Fi/MQTT.
 *
 * Thử nhanh bằng broker công cộng: MQTT_HOST "test.mosquitto.org", rồi trên máy:
 *   mosquitto_sub -h test.mosquitto.org -t 'parkpilot/#' -v
 */
#define WIFI_SSID  "ten-wifi"
#define WIFI_PASS  "mat-khau-wifi"
#define MQTT_HOST  "192.168.1.10"
