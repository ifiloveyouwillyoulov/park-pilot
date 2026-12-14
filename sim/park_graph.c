#include "park_graph.h"

/* Mặt bằng mô hình, đo trực tiếp trên bản vẽ sàn.
 * Nhánh 0 gồm ô 0 đến ô 3: lối đi gần cổng vào.
 * Nhánh 1 gồm ô 4 đến ô 7: lối đi phía trong.
 * Cửa ra cho người nằm giữa sàn, nên ô ở giữa mỗi nhánh có quãng đi bộ ngắn
 * nhất, còn ô ở hai đầu thì xa. Khoảng cách không theo cấp số cộng, vì sàn
 * thật có cột và lối rẽ.
 *
 * Nhánh 0 tốt hơn nhánh 1 trên cả hai mặt. Đó là lý do bài toán chỉ định ô
 * có ý nghĩa: phải cân giữa việc dồn xe vào nhánh tốt và việc giữ cho hai
 * nhánh không lệch tải.
 */
static const int32_t D_DRIVE[N_SLOT] = { 18, 24, 33, 41, 56, 63, 71, 80 };
static const int32_t D_WALK [N_SLOT] = { 44, 35, 24, 20, 16, 26, 38, 52 };
static const uint8_t HARD   [N_SLOT] = {  1,  0,  0,  0,  0,  0,  0,  1 };
static const uint8_t BRANCH [N_SLOT] = {  0,  0,  0,  0,  1,  1,  1,  1 };

void pg_init(park_graph_t *g)
{
    for (uint8_t j = 0U; j < N_SLOT; j++) {
        g->d_drive[j]     = D_DRIVE[j];
        g->d_walk[j]      = D_WALK[j];
        g->hard[j]        = HARD[j];
        g->branch_of[j]   = BRANCH[j];
        g->state[j]       = SLOT_FREE;
        g->reserve_left[j]= 0;
    }
    g->d_drive_max = 80;
    g->d_walk_max  = 52;
    g->load_max    = 4;
    g->branch_load[0] = 0;
    g->branch_load[1] = 0;
}

/* Giữ chỗ: ô rời danh sách ứng viên, nhánh chứa ô thêm một xe đang trên đường. */
void pg_reserve(park_graph_t *g, uint8_t j, int32_t seconds)
{
    g->state[j]        = SLOT_RESERVED;
    g->reserve_left[j] = seconds;
    g->branch_load[g->branch_of[j]] += 1;
}

/* Bỏ chỗ giữ, do xe đã tới nơi hoặc do hết hạn. */
void pg_drop_reservation(park_graph_t *g, uint8_t j)
{
    g->state[j]        = SLOT_FREE;
    g->reserve_left[j] = 0;
    g->branch_load[g->branch_of[j]] -= 1;
}

/* Mỗi giây: giảm thời hạn chỗ giữ, hết hạn thì trả ô về trạng thái trống. */
int32_t pg_tick(park_graph_t *g)
{
    int32_t expired = 0;
    for (uint8_t j = 0U; j < N_SLOT; j++) {
        if (g->state[j] == SLOT_RESERVED) {
            g->reserve_left[j] -= 1;
            if (g->reserve_left[j] <= 0) {
                pg_drop_reservation(g, j);
                expired += 1;
            }
        }
    }
    return expired;
}
