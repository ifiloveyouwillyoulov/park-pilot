/* park_graph.h — mô hình đồ thị bãi đỗ ParkPilot
 * Bãi mô hình: 6 ô, 2 nhánh lối đi (3 ô/nhánh), 1 cổng vào xe, 1 cửa ra cho người.
 * Mọi khoảng cách tính bằng xen ti mét, đo trên mặt bằng mô hình tỉ lệ 1:64.
 * Toàn bộ số liệu là số nguyên, theo phạm vi MISRA-C của đề tài.
 */
#ifndef PARK_GRAPH_H
#define PARK_GRAPH_H

#include <stdint.h>
#include "slot_state.h"

#define N_SLOT    6U
#define N_BRANCH  2U

typedef struct {
    int32_t d_drive[N_SLOT];      /* cổng vào tới ô, xen ti mét        */
    int32_t d_walk[N_SLOT];       /* ô tới cửa ra cho người, xen ti mét*/
    uint8_t hard[N_SLOT];         /* 1 nếu ô sát cột hoặc ở góc        */
    uint8_t branch_of[N_SLOT];    /* ô thuộc nhánh nào                 */
    int32_t d_drive_max;
    int32_t d_walk_max;
    int32_t load_max;             /* số xe tối đa trên một nhánh       */

    slot_state_t state[N_SLOT];
    int32_t      reserve_left[N_SLOT];  /* giây còn lại của chỗ giữ    */
    int32_t      branch_load[N_BRANCH]; /* xe đã chỉ định, chưa tới nơi*/
} park_graph_t;

void    pg_init(park_graph_t *g);
void    pg_reserve(park_graph_t *g, uint8_t j, int32_t seconds);
void    pg_drop_reservation(park_graph_t *g, uint8_t j);
int32_t pg_tick(park_graph_t *g);   /* gọi mỗi giây, trả về số chỗ giữ vừa hết hạn */

#endif
