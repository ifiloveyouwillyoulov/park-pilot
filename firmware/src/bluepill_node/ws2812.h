/* ws2812.h — phát màu ra bóng WS2812B bằng TIM4 kênh WS2812_TIM_CH + DMA1 kênh 7
 * (platformio.ini đặt kênh 2 = PB7; mặc định trong tệp này là kênh 1 = PB6).
 *
 * Mỗi bit là 1 chu kỳ PWM 800 kHz (1,25 µs). Bit 0 giữ mức cao 0,28 µs, bit 1
 * giữ 0,75 µs, chạy được cả WS2812/WS2812B lẫn WS2818. DMA chép độ rộng xung của từng bit vào TIM4->CCRx mỗi lần
 * bộ định thời tràn (TIM4_UP → DMA1 kênh 7), nên CPU không phải đợi và ngắt
 * khác (USART, SysTick) không làm sai định thời.
 */
#ifndef WS2812_H
#define WS2812_H

#include <stdbool.h>
#include <stdint.h>

#ifndef WS2812_TIM_CH
#define WS2812_TIM_CH   1        /* TIM4 kênh 1..4 = chân PB6..PB9 */
#endif
#ifndef WS2812_OPEN_DRAIN
#define WS2812_OPEN_DRAIN 0
#endif
#define WS2812_NLED     3U       /* 3 bóng WS2812B rời/nút, nối nối tiếp DOUT→DIN */
#define WS2812_RESET_US 300U     /* WS2812B đời mới cần im mức thấp ≥ 280 µs   */

void ws2812_begin(void);

/* Bắt đầu gửi khung mới, rgb[i] = {R, G, B} của bóng i. Trả về false (bỏ qua)
 * nếu khung trước chưa gửi xong hoặc chưa đủ thời gian chốt. Không chặn: một
 * khung 3 bóng mất ~90 µs, chạy nền bằng DMA. */
bool ws2812_show(const uint8_t rgb[][3], uint8_t n);

bool     ws2812_busy(void);
uint32_t ws2812_frames(void);    /* số khung đã gửi xong, để kiểm tra qua SWD   */

#endif
