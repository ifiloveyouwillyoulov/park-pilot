/* telemetry.cpp — đẩy trạng thái toàn bãi lên tầng vận hành qua MQTT (Bảng 2.2).
 *   parkpilot/status  JSON < 256 byte, chỉ gửi khi có thay đổi
 *   parkpilot/alert   cảnh báo đỗ lệch, nút mất liên lạc (Bảng 4.4)
 *   parkpilot/online  "1" giữ lại trên broker; ESP32 rớt mạng hoặc chết thì
 *                     broker tự đăng "0" (Last Will) -> biết ESP32 còn sống không
 * Thông tin Wi-Fi và broker nằm trong secrets.h (không đưa lên git, xem
 * secrets.example.h). Thiếu tệp đó thì bỏ qua MQTT, phần còn lại vẫn chạy.
 */
#include "app.h"
#include "config.h"

#if __has_include("secrets.h")
#include "secrets.h"
#endif

#if defined(WIFI_SSID) && defined(MQTT_HOST)
#include <WiFi.h>
#include <PubSubClient.h>

static WiFiClient   s_net;
static PubSubClient s_mqtt(s_net);
static uint32_t     s_retry_ms = 0U;
static char         s_last_json[256];
static bool         s_need_full = true;
#endif

static slot_state_t s_prev_state[N_SLOT];
static uint8_t      s_prev_online[N_NODE];

static void publish(const char *topic, const char *msg, bool retain)
{
#if defined(WIFI_SSID) && defined(MQTT_HOST)
    if (s_mqtt.connected()) { (void)s_mqtt.publish(topic, msg, retain); }
#else
    (void)topic; (void)msg; (void)retain;
#endif
}

void telemetry_begin(void)
{
    for (uint8_t j = 0U; j < N_SLOT; j++) { s_prev_state[j] = g_park.state[j]; }
    for (uint8_t i = 0U; i < N_NODE; i++) { s_prev_online[i] = g_master.online[i]; }
#if defined(WIFI_SSID) && defined(MQTT_HOST)
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    s_mqtt.setServer(MQTT_HOST, MQTT_PORT);
    s_mqtt.setSocketTimeout(2);
    s_net.setTimeout(2);
    memset(s_last_json, 0, sizeof s_last_json);
    Serial.printf("MQTT: dang noi Wi-Fi \"%s\", broker %s:%d\n", WIFI_SSID, MQTT_HOST, MQTT_PORT);
#else
    Serial.println("MQTT: tat (chua co src/esp32_master/secrets.h)");
#endif
}

static void check_alerts(void)
{
    char msg[64];
    for (uint8_t j = 0U; j < N_SLOT; j++) {
        if ((g_park.state[j] == SLOT_MISPARKED) && (s_prev_state[j] != SLOT_MISPARKED)) {
            (void)snprintf(msg, sizeof msg, "{\"slot\":%u,\"alert\":\"misparked\"}", (unsigned)(j + 1U));
            publish(MQTT_TOPIC_ALERT, msg, false);
            Serial.printf("[canh bao] o %u do lech\n", (unsigned)(j + 1U));
        }
        s_prev_state[j] = g_park.state[j];
    }
    for (uint8_t i = 0U; i < N_NODE; i++) {
        if (g_master.online[i] != s_prev_online[i]) {
            (void)snprintf(msg, sizeof msg, "{\"node\":%u,\"alert\":\"%s\"}", (unsigned)(i + 1U),
                           (g_master.online[i] != 0U) ? "online" : "offline");
            publish(MQTT_TOPIC_ALERT, msg, false);
            Serial.printf("[canh bao] nut %u %s\n", (unsigned)(i + 1U),
                          (g_master.online[i] != 0U) ? "LIEN LAC LAI" : "MAT LIEN LAC");
            s_prev_online[i] = g_master.online[i];
        }
    }
}

#if defined(WIFI_SSID) && defined(MQTT_HOST)
static void publish_status_if_changed(void)
{
    static const char ST[] = "FRBMX";     /* Free Reserved Busy Misparked offline */
    char slots[N_SLOT + 1U];
    for (uint8_t j = 0U; j < N_SLOT; j++) { slots[j] = ST[g_park.state[j]]; }
    slots[N_SLOT] = '\0';

    const uint8_t fa = zone_free(0U);
    const uint8_t fb = zone_free(1U);
    char json[256];
    (void)snprintf(json, sizeof json,
                   "{\"slots\":\"%s\",\"free\":[%d,%d],\"online\":[%u,%u],"
                   "\"gate_in\":%u,\"gate_out\":%u,\"last_slot\":%d,\"cars\":%lu}",
                   slots, (fa == 0xFFU) ? -1 : (int)fa, (fb == 0xFFU) ? -1 : (int)fb,
                   (unsigned)g_master.online[0], (unsigned)g_master.online[1],
                   gate_in_open() ? 1U : 0U, gate_out_open() ? 1U : 0U,
                   (g_assign.slot == NO_SLOT) ? 0 : (int)(g_assign.slot + 1U),
                   (unsigned long)g_assign.count);
    if (!s_need_full && (strcmp(json, s_last_json) == 0)) { return; }
    if (s_mqtt.publish(MQTT_TOPIC_STATUS, json, true)) {
        memcpy(s_last_json, json, sizeof json);
        s_need_full = false;
    }
}
#endif

void telemetry_update(uint32_t now)
{
#if defined(WIFI_SSID) && defined(MQTT_HOST)
    if (WiFi.status() == WL_CONNECTED) {
        if (!s_mqtt.connected() && ((now - s_retry_ms) >= 5000U)) {
            s_retry_ms = now;
            char id[24];
            (void)snprintf(id, sizeof id, "parkpilot-%06llx", ESP.getEfuseMac() & 0xFFFFFFULL);
            if (s_mqtt.connect(id, NULL, NULL, MQTT_TOPIC_ONLINE, 1, true, "0")) {
                (void)s_mqtt.publish(MQTT_TOPIC_ONLINE, "1", true);
                s_need_full = true;
                Serial.printf("MQTT: da noi, IP %s\n", WiFi.localIP().toString().c_str());
            } else {
                Serial.printf("MQTT: noi that bai (ma %d), thu lai sau 5 s\n", s_mqtt.state());
            }
        }
        s_mqtt.loop();
    }
    check_alerts();
    if (s_mqtt.connected()) { publish_status_if_changed(); }
#else
    (void)now;
    check_alerts();
#endif
}
