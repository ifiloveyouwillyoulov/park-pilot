/* bus_node.h — hai đầu của bus: nút cảm biến (tớ) và bộ trung tâm (chủ).
 * Một nút quản 3 ô (6 ô tổng, 2 nút). Bộ trung tâm hỏi từng nút mỗi 500 mi li giây.
 */
#ifndef BUS_NODE_H
#define BUS_NODE_H

#include <stdint.h>
#include "slot_fsm.h"
#include "park_graph.h"
#include "rs485_protocol.h"

#define SLOT_PER_NODE    3U
#define N_NODE           (N_SLOT / SLOT_PER_NODE)
#define POLL_MS        500U
#define OFFLINE_MS   15000U    /* im lặng quá mức này thì coi là mất liên lạc */

typedef enum {
    LED_GREEN = 0,    /* trống            */
    LED_GREEN_BLINK,  /* đã giữ chỗ       */
    LED_RED,          /* có xe, đỗ đúng   */
    LED_YELLOW,       /* có xe, đỗ lệch   */
    LED_DIM_WHITE     /* mất liên lạc     */
} led_t;

/* ---- nút cảm biến ---- */
typedef struct {
    uint8_t  addr;
    slot_t   slot[SLOT_PER_NODE];
    led_t    led[SLOT_PER_NODE];
    uint32_t last_rx_ms;        /* lần cuối nhận khung hợp lệ */
} node_t;

void     node_init(node_t *n, uint8_t addr, uint8_t win);
void     node_watchdog(node_t *n, uint32_t now_ms);
uint16_t node_on_frame(node_t *n, const uint8_t *rx, uint16_t len,
                       uint8_t *tx, uint16_t cap, uint32_t now_ms);

/* ---- bộ trung tâm ---- */
typedef struct {
    uint32_t last_ok_ms[N_NODE];
    uint8_t  online[N_NODE];
    led_t    led_seen[N_SLOT];  /* màu đèn nút vừa báo lại */
    uint32_t err_frames;        /* khung trả lời hỏng hoặc mất */
} master_t;

void         master_init(master_t *m);
spg_status_t master_on_reply(master_t *m, park_graph_t *g, uint8_t node,
                             const uint8_t *rx, uint16_t len, uint32_t now_ms);
void         master_watchdog(master_t *m, park_graph_t *g, uint32_t now_ms);
uint8_t      master_led_frame_needed(const master_t *m, const park_graph_t *g,
                                     uint8_t node, uint8_t *colors);
led_t        led_for_state(slot_state_t s);

#endif
