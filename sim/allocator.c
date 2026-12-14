#include "allocator.h"

/* Mọi đại lượng nhân 1000 rồi giữ ở số nguyên. Không dùng dấu phẩy động,
 * để hàm này dùng được nguyên vẹn trên vi điều khiển.
 */
int32_t alloc_cost(const park_graph_t *g, const weights_t *w, uint8_t j)
{
    const int32_t a = (g->d_drive[j] * 1000) / g->d_drive_max;
    const int32_t b = (g->d_walk[j]  * 1000) / g->d_walk_max;
    const int32_t c = (int32_t)g->hard[j] * 1000;
    const int32_t d = (g->branch_load[g->branch_of[j]] * 1000) / g->load_max;
    return ((w->w1 * a) + (w->w2 * b) + (w->w3 * c) + (w->w4 * d)) / 1000;
}

static uint8_t choose_parkpilot(const park_graph_t *g, const weights_t *w)
{
    uint8_t best = NO_SLOT;
    int32_t best_cost = 0;
    for (uint8_t j = 0U; j < N_SLOT; j++) {
        if (g->state[j] != SLOT_FREE) { continue; }
        const int32_t c = alloc_cost(g, w, j);
        if ((best == NO_SLOT) || (c < best_cost)) {
            best = j;
            best_cost = c;
        }
    }
    return best;
}

/* Đối chứng G: chọn nhánh đang mở có nhiều ô trống nhất, lấy từ danh sách
 * ưu tiên viết cứng. Khi hoà thì lấy nhánh đứng trước trong danh sách.
 * Trong nhánh, lấy ô trống đầu tiên. Không xét khoảng cách, không chuẩn hoá.
 */
static uint8_t choose_g(const park_graph_t *g)
{
    static const uint8_t BRANCH_PREF[N_BRANCH] = { 0U, 1U };

    int32_t free_in[N_BRANCH] = { 0, 0 };
    for (uint8_t j = 0U; j < N_SLOT; j++) {
        if (g->state[j] == SLOT_FREE) {
            free_in[g->branch_of[j]] += 1;
        }
    }

    uint8_t pick = NO_SLOT;
    int32_t best_free = 0;
    for (uint8_t k = 0U; k < N_BRANCH; k++) {
        const uint8_t br = BRANCH_PREF[k];
        if (free_in[br] > best_free) {
            best_free = free_in[br];
            pick = br;
        }
    }
    if (pick == NO_SLOT) { return NO_SLOT; }

    for (uint8_t j = 0U; j < N_SLOT; j++) {
        if ((g->branch_of[j] == pick) && (g->state[j] == SLOT_FREE)) {
            return j;
        }
    }
    return NO_SLOT;
}

uint8_t alloc_choose(const park_graph_t *g, const weights_t *w, policy_t p)
{
    return (p == POLICY_G) ? choose_g(g) : choose_parkpilot(g, w);
}
