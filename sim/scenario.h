/* scenario.h — kịch bản cố định 30 xe.
 * Cố định để kết quả lặp lại được: chạy bao nhiêu lần cũng ra cùng một số.
 */
#ifndef SCENARIO_H
#define SCENARIO_H
#include <stdint.h>

#define N_CAR 30U

/* Giây xe tới cổng, tính từ lúc bắt đầu mô phỏng. */
static const int32_t ARRIVE[N_CAR] = {
      0,  38,  71, 105, 142, 176, 213, 248, 284, 319,
    356, 390, 427, 461, 498, 533, 569, 604, 640, 675,
    712, 746, 783, 817, 854, 889, 925, 960, 996, 1031
};

/* Số giây xe đỗ trong ô trước khi rời bãi. */
static const int32_t DWELL[N_CAR] = {
    210, 135, 290, 165, 195, 150, 245, 120, 270, 180,
    225, 140, 255, 160, 205, 130, 235, 170, 265, 145,
    215, 175, 240, 132, 190, 222, 152, 258, 158, 185
};
#endif
