/* ESP32 — bộ điều khiển trung tâm ParkPilot (báo cáo Chương 2, 4).
 *
 * Vòng lặp chính theo lưu đồ mục 2.1.3 d, chu kỳ quét 500 ms:
 *   bus_master   hỏi 2 nút, gộp trạng thái 6 ô (2 khu x 3 ô), đặt đèn, watchdog 15 s
 *   gate         cổng vào: chỉ định ô theo hàm chi phí, giữ chỗ 60 s, servo,
 *                mũi tên; cổng ra: mở thanh chắn
 *   display      biển cổng: số ô trống từng khu
 *   guide        dẫn dừng 3 vùng bằng VL53L0X, 30 ms
 *   telemetry    JSON qua MQTT khi có thay đổi, cảnh báo, Last Will
 *
 * Biết ESP32 còn sống: đèn nhịp tim nháy 1 Hz, task watchdog 8 s tự khởi động
 * lại khi treo, nhật ký mỗi 5 s trên cổng USB, và MQTT parkpilot/online.
 *
 * Lệnh gõ vào cổng nối tiếp (pio device monitor) để thử khi chưa lắp cảm biến:
 *   i  giả xe tới cổng vào     o  giả xe tới cổng ra
 *   s  in trạng thái ngay      r  khởi động lại       h  trợ giúp
 */
#include <Arduino.h>
#include <esp_system.h>
#include <esp_task_wdt.h>
#include "app.h"
#include "config.h"

park_graph_t g_park;
master_t     g_master;

static const char *reset_reason_str(esp_reset_reason_t r)
{
    switch (r) {
        case ESP_RST_POWERON:   return "POWERON (vua cap dien)";
        case ESP_RST_SW:        return "SW (esp_restart)";
        case ESP_RST_PANIC:     return "PANIC (loi chuong trinh)";
        case ESP_RST_INT_WDT:   return "INT_WDT (ngat bi treo)";
        case ESP_RST_TASK_WDT:  return "TASK_WDT (vong lap bi treo)";
        case ESP_RST_WDT:       return "WDT (watchdog khac)";
        case ESP_RST_BROWNOUT:  return "BROWNOUT (sut ap, kiem tra nguon servo)";
        case ESP_RST_DEEPSLEEP: return "DEEPSLEEP";
        case ESP_RST_EXT:       return "EXT (chan EN)";
        default:                return "UNKNOWN";
    }
}

/* Lệnh '5': bỏ UART2, lái tay GPIO17 lên/xuống mỗi 0,5 s trong 20 s để đo ở
 * phía nút xem dây TX có thông không, rồi bật lại bus. */
static void bus_pin_test(void)
{
    Serial.println("> thu day bus: GPIO17 len/xuong 1 Hz trong 20 s");
    Serial2.end();
    pinMode(PIN_BUS_TX, OUTPUT);
    for (uint8_t i = 0U; i < 40U; i++) {
        digitalWrite(PIN_BUS_TX, (i & 1U) ? LOW : HIGH);
        for (uint8_t k = 0U; k < 50U; k++) { esp_task_wdt_reset(); delay(10); }
    }
    digitalWrite(PIN_BUS_TX, HIGH);
    bus_begin();
    Serial.println("> xong, bus chay lai");
}

static void log_status(uint32_t now)
{
    static const char ST[] = "FRBMX";   /* Free Reserved Busy Misparked offline(X) */
    Serial.printf("[%7lu ms] bus %lu us (max %lu) loi=%lu", (unsigned long)now,
                  (unsigned long)bus_last_cycle_us(), (unsigned long)bus_max_cycle_us(),
                  (unsigned long)g_master.err_frames);
    for (uint8_t i = 0U; i < N_NODE; i++) {
        Serial.printf(" | nut %u %s ", (unsigned)(i + 1U),
                      (g_master.online[i] != 0U) ? "ONLINE " : "OFFLINE");
        for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
            Serial.print(ST[g_park.state[(i * SLOT_PER_NODE) + k]]);
        }
    }
    Serial.printf(" | xe=%lu cong vao %s ra %s | heap=%u\n", (unsigned long)g_assign.count,
                  gate_in_open() ? "MO" : "dong", gate_out_open() ? "MO" : "dong",
                  (unsigned)ESP.getFreeHeap());
}

/* Lệnh '7': in mức điện thô của 2 IR cổng (D23, D25) mỗi 200 ms trong 15 s. */
static void gate_ir_raw_test(void)
{
    Serial.println("> doc tho IR: D23 (cong vao)  D25 (cong ra), 15 s");
    for (uint8_t i = 0U; i < 75U; i++) {
        Serial.printf("IR D23=%d  D25=%d\n", digitalRead(PIN_GATE_IN_IR), digitalRead(PIN_GATE_OUT_IR));
        esp_task_wdt_reset();
        delay(200);
    }
}

static void help(void)
{
    Serial.println("Lenh: i = gia xe vao, o = gia xe ra, s = trang thai, r = khoi dong lai, h = tro giup");
    Serial.println("      1 / 2 = thu servo cong vao / cong ra (quay 90 do, cho 2 s ve vi tri nghi, bo qua chon o)");
    Serial.println("      3 = quay ca 2 servo het dai 0 -> 180 do, 2 lan");
    Serial.println("      4 = thu man hinh OLED (sang het, chu to, nhay, dem 3-2-1, 3 mui ten)");
    Serial.println("      5 = thu day bus: GPIO17 len/xuong 1 Hz trong 20 s (do o phia nut)");
    Serial.println("      6 = ep che do thu cong (IR mo thang servo); khong co nut nao tren bus thi tu chay kieu nay");
    Serial.println("      7 = doc tho muc dien IR D23/D25 moi 200 ms trong 15 s");
    Serial.println("Trang thai o: F trong, R giu cho, B co xe, M do lech, X mat lien lac");
}

static void serial_commands(uint32_t now)
{
    while (Serial.available() > 0) {
        const int c = Serial.read();
        switch (c) {
            case 'i': Serial.println("> gia xe toi cong vao"); gate_sim_car(0U); break;
            case 'o': Serial.println("> gia xe toi cong ra");  gate_sim_car(1U); break;
            case '1': Serial.println("> thu servo cong vao"); gate_test(0U, now); break;
            case '2': Serial.println("> thu servo cong ra");  gate_test(1U, now); break;
            case '3': Serial.println("> quay servo 0 -> 180 do"); gate_sweep_test(); break;
            case '4': Serial.println("> thu man hinh OLED"); display_test(); break;
            case '5': bus_pin_test(); break;
            case '6': gate_bench_toggle(); break;
            case '7': gate_ir_raw_test(); break;
            case 's': log_status(now); break;
            case 'r': Serial.println("> khoi dong lai"); Serial.flush(); esp_restart(); break;
            case 'h': case '?': help(); break;
            default: break;
        }
    }
}

void setup()
{
    Serial.begin(115200);
    delay(200);
    Serial.println();
    Serial.println("=== ParkPilot ESP32 bo trung tam ===");
    Serial.printf("Ly do khoi dong: %s\n", reset_reason_str(esp_reset_reason()));
    uint8_t mac[6];
    esp_efuse_mac_get_default(mac);
    Serial.printf("Chip: %s rev %u, %u nhan, MAC %02X:%02X:%02X:%02X:%02X:%02X\n",
                  ESP.getChipModel(), (unsigned)ESP.getChipRevision(),
                  (unsigned)ESP.getChipCores(), mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

    pinMode(PIN_HEARTBEAT, OUTPUT);

    pg_init(&g_park);
    master_init(&g_master);
    bus_begin();
    gate_begin();
    display_begin();
    guide_begin();
    telemetry_begin();
    help();

    (void)esp_task_wdt_init(WDT_TIMEOUT_S, true);
    (void)esp_task_wdt_add(NULL);
}

void loop()
{
    static uint32_t last_poll = 0U;
    static uint32_t last_sec  = 0U;
    static uint32_t last_log  = 0U;
    static uint32_t last_beat = 0U;
    static uint32_t last_tof  = 0U;
    static bool     beat      = false;
    const uint32_t  now       = millis();

    if ((now - last_beat) >= 500U) {              /* nhịp tim 1 Hz */
        last_beat = now;
        beat = !beat;
        digitalWrite(PIN_HEARTBEAT, beat ? HIGH : LOW);
    }
    if ((now - last_poll) >= BUS_PERIOD_MS) {
        last_poll = now;
        bus_cycle(now);
    }
    if ((now - last_sec) >= 1000U) {              /* hết 60 s thì trả chỗ giữ */
        last_sec = now;
        const int32_t expired = pg_tick(&g_park);
        if (expired > 0) { Serial.printf("[giu cho] %ld cho het han, tra lai o trong\n", (long)expired); }
    }
    if ((now - last_tof) >= 5U) {
        last_tof = now;
        guide_update(now);
    }
    gate_update(now);
    display_update(now);
    telemetry_update(now);
    serial_commands(now);
    if ((now - last_log) >= LOG_PERIOD_MS) {
        last_log = now;
        log_status(now);
    }

    esp_task_wdt_reset();
    delay(1);
}
