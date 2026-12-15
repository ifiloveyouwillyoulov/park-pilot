#include "slot_fsm.h"
#include <stddef.h>

static uint8_t median_win(const uint8_t *h, uint8_t win)
{
    uint8_t sum = 0U;
    for (uint8_t i = 0U; i < win; i++) {
        sum = (uint8_t)(sum + h[i]);
    }
    return (sum > (uint8_t)(win / 2U)) ? 1U : 0U;
}

static uint16_t settle_threshold_ms(slot_state_t target)
{
    return (target == SLOT_MISPARKED) ? SLOT_SETTLE_MISPARK_MS : SLOT_SETTLE_NORM_MS;
}

void slot_init(slot_t *s, uint8_t win)
{
    if (s == NULL) {
        return;
    }
    s->state     = SLOT_FREE;
    s->s1        = 0U;
    s->s2        = 0U;
    s->win       = ((win >= 3U) && (win <= SLOT_MAX_WIN) && ((win & 1U) == 1U)) ? win : 3U;
    s->idx       = 0U;
    s->settle_ms = 0U;
    s->pending   = SLOT_FREE;
    for (uint8_t i = 0U; i < SLOT_MAX_WIN; i++) {
        s->s1_hist[i] = 0U;
        s->s2_hist[i] = 0U;
    }
}

void slot_tick(slot_t *s, uint8_t s1_raw, uint8_t s2_raw)
{
    if (s == NULL) {
        return;
    }
    s->s1_hist[s->idx] = (s1_raw != 0U) ? 1U : 0U;
    s->s2_hist[s->idx] = (s2_raw != 0U) ? 1U : 0U;
    s->idx = (uint8_t)((s->idx + 1U) % s->win);

    s->s1 = median_win(s->s1_hist, s->win);
    s->s2 = median_win(s->s2_hist, s->win);

    slot_state_t want;
    if ((s->s1 == 1U) && (s->s2 == 1U)) {
        want = SLOT_OCCUPIED;
    } else if ((s->s1 == 0U) && (s->s2 == 0U)) {
        want = SLOT_FREE;
    } else {
        want = SLOT_MISPARKED;          /* một bên thấy, một bên không */
    }

    if (want == s->state) {
        s->pending   = s->state;
        s->settle_ms = 0U;
    } else if (want != s->pending) {
        /* Đổi ý giữa chừng thì đếm lại từ đầu, không cộng dồn qua trạng thái khác. */
        s->pending   = want;
        s->settle_ms = SLOT_TICK_MS;
    } else {
        s->settle_ms = (uint16_t)(s->settle_ms + SLOT_TICK_MS);
        if (s->settle_ms >= settle_threshold_ms(want)) {
            s->state     = want;
            s->pending   = want;
            s->settle_ms = 0U;
        }
    }
}
