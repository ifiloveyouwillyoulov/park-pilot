/* ws2812.cpp — xem ws2812.h.
 *
 * Bộ đệm DMA: [0] + 24 bit × NLED + [0, 0].
 *  - CCR1 có thanh ghi đệm (OC1PE): giá trị DMA ghi ở lần tràn thứ k chỉ có hiệu
 *    lực từ chu kỳ k+1, nên bit đầu tiên luôn bắt đầu đúng biên chu kỳ.
 *  - Ô 0 ở đầu: yêu cầu DMA của lần tràn trước có thể còn treo, kênh vừa bật là
 *    chép ngay 1 phần tử; phần tử đó là 0 nên chỉ làm chậm 1 chu kỳ.
 *  - 2 ô 0 ở cuối: khi DMA báo xong (TCIF), bit dữ liệu cuối đã phát hết và
 *    CCR1 dừng ở 0, đường dữ liệu nằm mức thấp (= tín hiệu chốt).
 * TIM4 chạy liên tục với CCR1 = 0 giữa các khung, chân PB6 luôn ở mức thấp.
 */
#include <Arduino.h>
#include "ws2812.h"

#define WS_BITS   (WS2812_NLED * 24U)
#define WS_LEN    (1U + WS_BITS + 2U)

static uint16_t s_buf[WS_LEN];
static uint16_t s_t0 = 0U;
static uint16_t s_t1 = 0U;
static bool     s_busy = false;
static uint32_t s_done_us = 0U;
static volatile uint32_t s_frames = 0U;

void ws2812_begin(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_AFIOEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
    RCC->AHBENR  |= RCC_AHBENR_DMA1EN;
    (void)RCC->AHBENR;                                   /* đợi xung nhịp bật xong */

    /* PB6 = TIM4_CH1, ra luân phiên đẩy kéo 50 MHz (CNF=10, MODE=11). */
    GPIOB->CRL = (GPIOB->CRL & ~(0xFUL << 24)) | (0xBUL << 24);

    /* Xung nhịp bộ định thời APB1: gấp đôi PCLK1 nếu APB1 có chia (72 MHz trên Blue Pill). */
    const uint32_t pclk1 = HAL_RCC_GetPCLK1Freq();
    const uint32_t tclk  = ((RCC->CFGR & RCC_CFGR_PPRE1) == RCC_CFGR_PPRE1_DIV1) ? pclk1 : (2U * pclk1);
    const uint32_t ticks = (tclk + 400000U) / 800000U;  /* số nhịp / bit, 90 ở 72 MHz */
    s_t0 = (uint16_t)((ticks * 32U + 50U) / 100U);      /* 0,40 µs (WS2812B: 0,25–0,55) */
    s_t1 = (uint16_t)((ticks * 64U + 50U) / 100U);      /* 0,80 µs (WS2812B: 0,65–0,95) */

    TIM4->CR1   = 0U;
    TIM4->DIER  = 0U;
    TIM4->PSC   = 0U;
    TIM4->ARR   = (uint16_t)(ticks - 1U);
    TIM4->CCR1  = 0U;
    TIM4->CCMR1 = (TIM4->CCMR1 & ~0x00FFUL)
                | TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1     /* PWM mode 1 */
                | TIM_CCMR1_OC1PE;                        /* đệm CCR1 */
    TIM4->CCER  = (TIM4->CCER & ~(TIM_CCER_CC1P)) | TIM_CCER_CC1E;
    TIM4->CR1   = TIM_CR1_ARPE;
    TIM4->EGR   = TIM_EGR_UG;                             /* nạp ARR/CCR1 vào thanh ghi bóng */
    TIM4->DIER  = TIM_DIER_UDE;                           /* tràn → yêu cầu DMA1 kênh 7 */
    TIM4->CR1  |= TIM_CR1_CEN;

    DMA1_Channel7->CCR  = 0U;
    DMA1_Channel7->CPAR = (uint32_t)&TIM4->CCR1;
    DMA1->IFCR = DMA_IFCR_CGIF7;
}

bool ws2812_busy(void)
{
    if (s_busy && ((DMA1->ISR & DMA_ISR_TCIF7) != 0U)) {
        DMA1_Channel7->CCR &= ~DMA_CCR_EN;
        DMA1->IFCR = DMA_IFCR_CGIF7;
        s_busy    = false;
        s_done_us = micros();
        s_frames++;
    }
    return s_busy || ((micros() - s_done_us) < WS2812_RESET_US);
}

bool ws2812_show(const uint8_t rgb[][3], uint8_t n)
{
    if (ws2812_busy()) { return false; }
    if (n > WS2812_NLED) { n = (uint8_t)WS2812_NLED; }

    uint16_t *p = s_buf;
    *p++ = 0U;
    for (uint8_t i = 0U; i < WS2812_NLED; i++) {
        /* WS2812 nhận theo thứ tự G, R, B, bit cao trước. Bóng dư thì tắt. */
        const uint8_t g = (i < n) ? rgb[i][1] : 0U;
        const uint8_t r = (i < n) ? rgb[i][0] : 0U;
        const uint8_t b = (i < n) ? rgb[i][2] : 0U;
        const uint32_t grb = ((uint32_t)g << 16) | ((uint32_t)r << 8) | b;
        for (int8_t bit = 23; bit >= 0; bit--) {
            *p++ = ((grb >> bit) & 1U) ? s_t1 : s_t0;
        }
    }
    *p++ = 0U;
    *p   = 0U;

    DMA1_Channel7->CCR   = 0U;
    DMA1->IFCR           = DMA_IFCR_CGIF7;
    DMA1_Channel7->CMAR  = (uint32_t)s_buf;
    DMA1_Channel7->CNDTR = WS_LEN;
    DMA1_Channel7->CCR   = DMA_CCR_DIR                       /* bộ nhớ → ngoại vi */
                         | DMA_CCR_MINC
                         | DMA_CCR_MSIZE_0 | DMA_CCR_PSIZE_0 /* 16 bit ↔ 16 bit */
                         | DMA_CCR_PL_1                      /* ưu tiên cao */
                         | DMA_CCR_EN;
    s_busy = true;
    return true;
}

uint32_t ws2812_frames(void) { return s_frames; }
