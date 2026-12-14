/* allocator.h — hai chính sách chỉ định ô đỗ
 *   POLICY_PARKPILOT : hàm chi phí 4 thành phần, có chuẩn hoá và trọng số
 *   POLICY_G         : phương án đối chứng G, lấy từ bài báo Geng và
 *                      Cassandras 2013, trùng với cách làm của kho
 *                      aymanmali/smart-parking-guidance-system
 */
#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include "park_graph.h"

typedef enum { POLICY_PARKPILOT = 0, POLICY_G = 1 } policy_t;

typedef struct { int32_t w1, w2, w3, w4; } weights_t;   /* tổng bằng 1000 */

#define NO_SLOT 0xFFU

int32_t alloc_cost(const park_graph_t *g, const weights_t *w, uint8_t j);
uint8_t alloc_choose(const park_graph_t *g, const weights_t *w, policy_t p);

#endif
