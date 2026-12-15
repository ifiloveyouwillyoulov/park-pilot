/* sim_modes.h — các chế độ chạy của ./sim, mỗi chế độ ứng với phần của một người. */
#ifndef SIM_MODES_H
#define SIM_MODES_H
#include <stdint.h>

int demo_bus(void);                       /* ./sim --bus   : khung truyền, CRC-16  */
int demo_fsm(int32_t noise_pm);           /* ./sim --fsm   : bộ lọc, máy trạng thái */

/* Bộ sinh số giả ngẫu nhiên xorshift32. Cùng hạt giống thì cùng chuỗi số, để
 * mọi lần chạy cho cùng kết quả.
 */
static inline uint32_t rng_next(uint32_t *s)
{
    uint32_t x = *s;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *s = x;
    return x;
}
/* 1 với xác suất pm phần nghìn */
static inline uint8_t rng_hit(uint32_t *s, int32_t pm)
{
    return ((int32_t)(rng_next(s) % 1000U) < pm) ? 1U : 0U;
}
#endif
