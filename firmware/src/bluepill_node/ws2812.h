/* ws2812.h — phát màu ra thanh WS2812 trên PB6 bằng TIM4 kênh 1 + DMA1 kênh 7.
 *
 * Mỗi bit WS2812 là 1 chu kỳ PWM 800 kHz (1,25 µs). Bit 0 giữ mức cao ~0,4 µs,
 * bit 1 giữ ~0,8 µs. DMA chép độ rộng xung của từng bit vào TIM4->CCR1 mỗi lần
 * bộ định thời tràn (TIM4_UP → DMA1 kênh 7), nên CPU không phải đợi và ngắt
 * khác (USART, SysTick) không làm sai định thời.
 */
#ifndef WS2812_H
#define WS2812_H

#include <stdbool.h>
#include <stdint.h>

#define WS2812_NLED     8U       /* thanh 8 bóng (03-PHAN-CUNG.md mục 2)       */
#define WS2812_RESET_US 300U     /* WS2812B đời mới cần im mức thấp ≥ 280 µs   */

void ws2812_begin(void);

/* Bắt đầu gửi khung mới, rgb[i] = {R, G, B} của bóng i. Trả về false (bỏ qua)
 * nếu khung trước chưa gửi xong hoặc chưa đủ thời gian chốt. Không chặn: một
 * khung 8 bóng mất ~245 µs, chạy nền bằng DMA. */
bool ws2812_show(const uint8_t rgb[][3], uint8_t n);

bool     ws2812_busy(void);
uint32_t ws2812_frames(void);    /* số khung đã gửi xong, để kiểm tra qua SWD   */

#endif
