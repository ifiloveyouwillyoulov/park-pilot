#include "bus_node.h"

/* Mỗi ô 1 byte trong khung 0x11:
 *   bit 0    cảm biến S1 sau lọc
 *   bit 1    cảm biến S2 sau lọc
 *   bit 2-3  trạng thái đã công nhận
 *   bit 4-6  màu đèn nút đang hiện
 * Ba bit màu đèn là để bộ trung tâm biết lệnh 0x02 trước đó có tới nơi không.
 * Lệnh 0x02 chỉ gửi khi có thay đổi, nên nếu khung đó hỏng trên đường mà không
 * ai báo lại thì đèn sẽ sai mãi.
 */
static uint8_t pack_slot(const slot_t *s, led_t led)
{
    return (uint8_t)(s->s1 | (uint8_t)(s->s2 << 1) |
                     (uint8_t)((uint8_t)s->state << 2) |
                     (uint8_t)((uint8_t)led << 4));
}

led_t led_for_state(slot_state_t s)
{
    led_t c;
    switch (s) {
        case SLOT_FREE:      c = LED_GREEN;       break;
        case SLOT_RESERVED:  c = LED_GREEN_BLINK; break;
        case SLOT_OCCUPIED:  c = LED_RED;         break;
        case SLOT_MISPARKED: c = LED_YELLOW;      break;
        default:             c = LED_DIM_WHITE;   break;
    }
    return c;
}

/* ------------------------------ nút cảm biến ----------------------------- */

void node_init(node_t *n, uint8_t addr, uint8_t win)
{
    n->addr = addr;
    n->last_rx_ms = 0U;
    for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
        slot_init(&n->slot[k], win);
        n->led[k] = LED_GREEN;
    }
}

/* Khi đứt bus, bộ trung tâm không còn cách nào ra lệnh đổi đèn. Nút phải tự
 * nhận ra mình bị bỏ rơi và tự chuyển đèn sang trắng mờ.
 */
void node_watchdog(node_t *n, uint32_t now_ms)
{
    if ((now_ms - n->last_rx_ms) > OFFLINE_MS) {
        for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) { n->led[k] = LED_DIM_WHITE; }
    }
}

/* Xử lý một khung nhận được. Trả về độ dài khung trả lời, 0 là không trả lời.
 * Khung hỏng hoặc khung của nút khác thì im lặng, không được chen vào bus.
 */
uint16_t node_on_frame(node_t *n, const uint8_t *rx, uint16_t len,
                       uint8_t *tx, uint16_t cap, uint32_t now_ms)
{
    spg_frame_t f;
    if (spg_decode_frame(rx, len, &f) != SPG_OK) { return 0U; }
    if (f.addr != n->addr)                       { return 0U; }
    n->last_rx_ms = now_ms;

    if ((f.cmd == CMD_SET_LED) && (f.len == SLOT_PER_NODE)) {
        for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
            if (f.payload[k] <= (uint8_t)LED_DIM_WHITE) { n->led[k] = (led_t)f.payload[k]; }
        }
        return 0U;
    }
    if (f.cmd == CMD_POLL) {
        uint8_t p[SLOT_PER_NODE];
        for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) { p[k] = pack_slot(&n->slot[k], n->led[k]); }
        return spg_encode_frame(tx, cap, n->addr, CMD_STATUS, p, (uint8_t)SLOT_PER_NODE);
    }
    return 0U;
}

/* ------------------------------ bộ trung tâm ----------------------------- */

void master_init(master_t *m)
{
    m->err_frames = 0U;
    for (uint8_t i = 0U; i < N_NODE; i++) { m->last_ok_ms[i] = 0U; m->online[i] = 1U; }
    for (uint8_t j = 0U; j < N_SLOT; j++) { m->led_seen[j] = LED_GREEN; }
}

/* Gộp trạng thái nút báo về vào bảng trạng thái gốc. Nút không biết chuyện giữ
 * chỗ, nên nút báo trống mà ô đang được giữ thì giữ nguyên chỗ giữ.
 */
static void merge_state(park_graph_t *g, uint8_t j, slot_state_t rep)
{
    if (g->state[j] == SLOT_RESERVED) {
        if (rep == SLOT_FREE) { return; }
        pg_drop_reservation(g, j);      /* xe đã tới nơi */
    }
    g->state[j] = rep;
}

spg_status_t master_on_reply(master_t *m, park_graph_t *g, uint8_t node,
                             const uint8_t *rx, uint16_t len, uint32_t now_ms)
{
    spg_frame_t f;
    const spg_status_t st = spg_decode_frame(rx, len, &f);
    if (st != SPG_OK) { m->err_frames += 1U; return st; }
    if ((f.addr != (uint8_t)(node + 1U)) || (f.cmd != CMD_STATUS) ||
        (f.len != SLOT_PER_NODE)) {
        m->err_frames += 1U;
        return SPG_ERR_LEN;
    }
    m->last_ok_ms[node] = now_ms;
    m->online[node]     = 1U;
    for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
        const uint8_t j = (uint8_t)((node * SLOT_PER_NODE) + k);
        merge_state(g, j, (slot_state_t)((f.payload[k] >> 2) & 3U));
        m->led_seen[j] = (led_t)((f.payload[k] >> 4) & 7U);
    }
    return SPG_OK;
}

/* Nút im lặng quá 15 giây thì loại cả 3 ô của nó khỏi mọi tính toán. */
void master_watchdog(master_t *m, park_graph_t *g, uint32_t now_ms)
{
    for (uint8_t i = 0U; i < N_NODE; i++) {
        if ((m->online[i] == 0U) || ((now_ms - m->last_ok_ms[i]) <= OFFLINE_MS)) { continue; }
        m->online[i] = 0U;
        for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
            const uint8_t j = (uint8_t)((i * SLOT_PER_NODE) + k);
            if (g->state[j] == SLOT_RESERVED) { pg_drop_reservation(g, j); }
            g->state[j] = SLOT_OFFLINE;
        }
    }
}

/* Trả về 1 nếu đèn của nút đang khác với đèn phải hiện, kèm 4 màu cần gửi. */
uint8_t master_led_frame_needed(const master_t *m, const park_graph_t *g,
                                uint8_t node, uint8_t *colors)
{
    uint8_t diff = 0U;
    for (uint8_t k = 0U; k < SLOT_PER_NODE; k++) {
        const uint8_t j = (uint8_t)((node * SLOT_PER_NODE) + k);
        const led_t   c = led_for_state(g->state[j]);
        colors[k] = (uint8_t)c;
        if (c != m->led_seen[j]) { diff = 1U; }
    }
    return diff;
}
