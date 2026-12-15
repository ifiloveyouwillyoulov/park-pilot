/* slot_fsm.h — máy trạng thái một ô đỗ và bộ lọc trung vị (3 hoặc 5 mẫu)
 * Vai trò B (Cảm biến và lớp lõi): Vũ Thành Lâm (202414929)
 *
 * Hai lớp chống nhiễu nối tiếp:
 *   1. Bộ lọc trung vị (biểu quyết đa số trên win = 3 hoặc 5 mẫu) triệt xung nhiễu.
 *   2. Bộ đếm thời gian ổn định 5 giây (SLOT_SETTLE_MS = 5000 ms, chu kỳ 500 ms)
 *      chặn người đi bộ ngang qua làm đổi trạng thái giả.
 *
 * Thuộc phạm vi MISRA-C: chỉ dùng số nguyên, không cấp phát động, không đệ quy.
 */
#ifndef SLOT_FSM_H
#define SLOT_FSM_H

#include <stdint.h>
#include "slot_state.h"

#define SLOT_MAX_WIN    5U
#define SLOT_SETTLE_MS  5000U   /* 5 giây liên tục mới chốt đổi trạng thái */
#define SLOT_TICK_MS     500U   /* chu kỳ quét bus 500 mi li giây          */

typedef struct {
    slot_state_t state;
    uint8_t      s1;                   /* giá trị S1 sau lọc trung vị */
    uint8_t      s2;                   /* giá trị S2 sau lọc trung vị */
    uint8_t      s1_hist[SLOT_MAX_WIN];
    uint8_t      s2_hist[SLOT_MAX_WIN];
    uint8_t      win;                  /* kích thước cửa sổ lọc (3 hoặc 5) */
    uint8_t      idx;
    uint16_t     settle_ms;            /* bộ đếm thời gian ổn định */
    slot_state_t pending;              /* trạng thái đang được đếm ổn định */
} slot_t;

void slot_init(slot_t *s, uint8_t win);
void slot_tick(slot_t *s, uint8_t s1_raw, uint8_t s2_raw);

#endif
