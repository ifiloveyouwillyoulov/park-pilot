/* gate.cpp — cổng vào, cổng ra, chỉ định ô, mũi tên nút giao.
 * Thuật toán mục 4.5: có xe ở cổng vào thì tính hàm chi phí cho mọi ô trống,
 * chọn ô rẻ nhất (hoà thì lấy ô số nhỏ, do alloc_choose duyệt từ ô 0), giữ chỗ
 * 60 giây, mở thanh chắn và bật mũi tên. Hết ô thì giữ thanh chắn đóng.
 * Thanh chắn chỉ hạ khi cảm biến đã trống liên tục GATE_CLOSE_DELAY_MS, để
 * không bao giờ hạ xuống nóc xe.
 */
#include "app.h"
#include "config.h"

typedef struct {
    uint8_t  pin_ir;
    uint8_t  pin_servo;
    uint8_t  ch;           /* kênh LEDC */
    bool     active_low;   /* IR kéo OUT xuống 0 khi thấy xe */
    uint16_t closed_us;    /* vị trí nghỉ */
    uint16_t open_us;      /* nghỉ ± 90° */
    bool     raw;
    bool     stable;       /* có xe, sau chống dội */
    uint32_t raw_ms;       /* lúc raw đổi lần cuối */
    bool     open;
    uint32_t clear_ms;     /* lần cuối còn thấy xe khi thanh chắn đang mở */
    uint32_t sim_until;    /* xe giả lập bằng lệnh từ cổng nối tiếp */
} gate_t;

static gate_t s_in  = { PIN_GATE_IN_IR,  PIN_SERVO_IN,  0U, GATE_IN_IR_ACTIVE_LOW != 0,  SERVO_IN_CLOSED_US,  SERVO_IN_OPEN_US,  false, false, 0U, false, 0U, 0U };
static gate_t s_out = { PIN_GATE_OUT_IR, PIN_SERVO_OUT, 1U, GATE_OUT_IR_ACTIVE_LOW != 0, SERVO_OUT_CLOSED_US, SERVO_OUT_OPEN_US, false, false, 0U, false, 0U, 0U };

assign_t g_assign = { NO_SLOT, 0U, 0U, 0U };

static const weights_t W = { W1, W2, W3, W4 };
static bool s_bench = false;   /* lệnh '6': IR mở thẳng servo, bỏ qua chọn ô (thử khi chưa có nút) */

/* SG90: chu kỳ 20 ms. LEDC 16 bit ở 50 Hz, một bước = 20000/65536 micro giây. */
static void servo_write_us(uint8_t ch, uint32_t us)
{
    ledcWrite(ch, (us * 65536UL) / 20000UL);
}

static void gate_set(gate_t *g, bool open, uint32_t now)
{
    g->open = open;
    g->clear_ms = now;
    servo_write_us(g->ch, open ? g->open_us : g->closed_us);
}

/* Trả về true đúng một lần khi xe vừa tới cảm biến. */
static bool gate_sense(gate_t *g, uint32_t now)
{
    const int v = digitalRead(g->pin_ir);
    const bool hw = g->active_low ? (v == LOW) : (v == HIGH);
    const bool raw = hw || ((int32_t)(g->sim_until - now) > 0);
    if (raw != g->raw) { g->raw = raw; g->raw_ms = now; }
    if ((g->stable != g->raw) && ((now - g->raw_ms) >= GATE_DEBOUNCE_MS)) {
        g->stable = g->raw;
        Serial.printf("[%s] IR GPIO%u: %s\n", (g == &s_out) ? "cong ra" : "cong vao",
                      (unsigned)g->pin_ir, g->stable ? "THAY XE" : "het xe");
        return g->stable;
    }
    return false;
}

static void gate_auto_close(gate_t *g, uint32_t now)
{
    if (!g->open) { return; }
    if (g->stable) { g->clear_ms = now; return; }
    if ((now - g->clear_ms) >= GATE_CLOSE_DELAY_MS) { gate_set(g, false, now); }
}

static void admit_car(uint32_t now)
{
    const uint32_t t0 = micros();
    const uint8_t j = alloc_choose(&g_park, &W, POLICY_PARKPILOT);
    g_assign.cost_us = micros() - t0;
    g_assign.slot    = j;
    g_assign.at_ms   = now;

    if (j == NO_SLOT) {
        Serial.println("[cong vao] HET CHO: giu thanh chan dong");
        return;
    }
    pg_reserve(&g_park, j, RESERVE_SEC);
    g_assign.count += 1U;
    gate_set(&s_in, true, now);
    Serial.printf("[cong vao] xe #%lu -> o %u (khu %c, nhanh %u), chi phi %ld, tinh trong %lu us\n",
                  (unsigned long)g_assign.count, (unsigned)(j + 1U),
                  (j < SLOT_PER_NODE) ? 'A' : 'B', (unsigned)g_park.branch_of[j],
                  (long)alloc_cost(&g_park, &W, j), (unsigned long)g_assign.cost_us);
}

static void arrows_update(uint32_t now)
{
    uint8_t on = 0xFFU;
    if ((g_assign.at_ms != 0U) && (g_assign.slot != NO_SLOT) &&
        ((now - g_assign.at_ms) < ARROW_HOLD_MS)) {
        on = (g_park.branch_of[g_assign.slot] == 0U) ? (uint8_t)ARROW_BRANCH0 : (uint8_t)ARROW_BRANCH1;
    }
    digitalWrite(PIN_ARROW_LEFT,     (on == PIN_ARROW_LEFT)     ? HIGH : LOW);
    digitalWrite(PIN_ARROW_RIGHT,    (on == PIN_ARROW_RIGHT)    ? HIGH : LOW);
    digitalWrite(PIN_ARROW_STRAIGHT, (on == PIN_ARROW_STRAIGHT) ? HIGH : LOW);
}

void gate_begin(void)
{
    pinMode(PIN_GATE_IN_IR,  s_in.active_low  ? INPUT_PULLUP : INPUT_PULLDOWN);
    pinMode(PIN_GATE_OUT_IR, s_out.active_low ? INPUT_PULLUP : INPUT_PULLDOWN);
    pinMode(PIN_ARROW_LEFT, OUTPUT);
    pinMode(PIN_ARROW_RIGHT, OUTPUT);
    pinMode(PIN_ARROW_STRAIGHT, OUTPUT);

    ledcSetup(s_in.ch, 50, 16);
    ledcSetup(s_out.ch, 50, 16);
    ledcAttachPin(PIN_SERVO_IN, s_in.ch);
    ledcAttachPin(PIN_SERVO_OUT, s_out.ch);
    gate_set(&s_in, false, 0U);
    gate_set(&s_out, false, 0U);
}

void gate_update(uint32_t now)
{
    /* Không nút nào trên bus (chưa cắm / mất bus) thì cổng vào chạy như barie thường:
     * IR thấy xe là mở, không chọn ô. Lệnh '6' ép chế độ này cả khi có nút. */
    const bool direct = s_bench || ((g_master.online[0] == 0U) && (g_master.online[1] == 0U));
    if (gate_sense(&s_in, now) && !s_in.open) {
        if (direct) { gate_set(&s_in, true, now); Serial.println("[cong vao] (khong chon o) mo thanh chan"); }
        else        { admit_car(now); }
    }
    /* Xe đứng chờ ở cổng vào lúc hết chỗ: cứ 2 s thử chỉ định lại, có ô trống là mở. */
    if (!direct && s_in.stable && !s_in.open && (g_assign.slot == NO_SLOT) &&
        ((now - g_assign.at_ms) >= GATE_RETRY_MS)) {
        admit_car(now);
    }
    gate_auto_close(&s_in, now);

    if (gate_sense(&s_out, now) && !s_out.open) {
        gate_set(&s_out, true, now);
        Serial.println("[cong ra] xe ra: mo thanh chan");
    }
    gate_auto_close(&s_out, now);

    arrows_update(now);
}

void gate_sim_car(uint8_t exit_gate)
{
    gate_t *g = (exit_gate != 0U) ? &s_out : &s_in;
    g->sim_until = millis() + 1000U;     /* giả một xe đứng dưới cảm biến 1 giây */
}

/* Thử servo khi chưa có nút/cảm biến: mở thẳng thanh chắn, không qua hàm chọn ô
 * (lúc chưa nối nút thì 6 ô đều X, admit_car sẽ coi là hết chỗ và không mở).
 * gate_auto_close tự hạ sau GATE_CLOSE_DELAY_MS. */
void gate_test(uint8_t exit_gate, uint32_t now)
{
    gate_t *g = (exit_gate != 0U) ? &s_out : &s_in;
    gate_set(g, true, now);
    Serial.printf("[thu servo] %s GPIO%u: %u -> %u us (90 do %s), ve %u us sau %u ms\n",
                  (exit_gate != 0U) ? "cong ra" : "cong vao", (unsigned)g->pin_servo,
                  (unsigned)g->closed_us, (unsigned)g->open_us,
                  (g->open_us < g->closed_us) ? "theo chieu kim dong ho" : "nguoc chieu kim dong ho",
                  (unsigned)g->closed_us, (unsigned)GATE_CLOSE_DELAY_MS);
}

/* Lệnh '3': quay cả 2 servo hết dải 0° → 180° rồi về vị trí đóng, để xem servo
 * quay đủ góc. Chặn ~3,5 s (WDT 8 s nên không sao); bus tạm ngừng hỏi trong lúc đó. */
void gate_sweep_test(void)
{
    static const uint32_t STEP_US[] = { SERVO_MIN_US, SERVO_MAX_US, SERVO_MIN_US, SERVO_MAX_US };
    for (uint8_t i = 0U; i < (uint8_t)(sizeof STEP_US / sizeof STEP_US[0]); i++) {
        Serial.printf("[thu servo] ca 2 servo -> %lu us (%s)\n", (unsigned long)STEP_US[i],
                      (STEP_US[i] == SERVO_MAX_US) ? "180 do" : "0 do");
        servo_write_us(s_in.ch, STEP_US[i]);
        servo_write_us(s_out.ch, STEP_US[i]);
        delay(800);
    }
    const uint32_t now = millis();
    gate_set(&s_in, false, now);
    gate_set(&s_out, false, now);
    Serial.println("[thu servo] ve vi tri dong");
}

void gate_bench_toggle(void)
{
    s_bench = !s_bench;
    Serial.printf("> che do thu cong: %s\n", s_bench ? "BAT (IR mo thang servo, bo qua chon o)"
                                                    : "TAT (cong vao phai chon duoc o moi mo)");
}

bool gate_in_open(void)  { return s_in.open; }
bool gate_out_open(void) { return s_out.open; }
