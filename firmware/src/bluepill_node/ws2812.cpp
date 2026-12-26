/* ws2812.cpp — xem ws2812.h.
 *
 * Bộ đệm DMA: [0] + 24 bit × NLED + [0, 0].
 *  - CCR1 có thanh ghi đệm (OC1PE): giá trị DMA ghi ở lần tràn thứ k chỉ có hiệu
 *    lực từ chu kỳ k+1, nên bit đầu tiên luôn bắt đầu đúng biên chu kỳ.
 *  - Ô 0 ở đầu: yêu cầu DMA của lần tràn trước có thể còn treo, kênh vừa bật là
 *    chép ngay 1 phần tử; phần tử đó là 0 nên chỉ làm chậm 1 chu kỳ.
 *  - 2 ô 0 ở cuối: khi DMA báo xong (TCIF), bit dữ liệu cuối đã phát hết và
 *    CCR1 dừng ở 0, đường dữ liệu nằm mức thấp (= tín hiệu chốt).
 * TIM4 chạy liên tục với CCRx = 0 giữa các khung, chân ra luôn ở mức thấp.
 * (Ghi chú nói CCR1/PB6 là kênh mặc định; kênh khác chạy y hệt.)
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
static volatile uint32_t *s_ccr = nullptr;   /* TIM4->CCRx của kênh đang dùng */

void ws2812_begin(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_AFIOEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
    RCC->AHBENR  |= RCC_AHBENR_DMA1EN;
    (void)RCC->AHBENR;                                   /* đợi xung nhịp bật xong */

    /* Chân ra: TIM4 kênh WS2812_TIM_CH (1..4) = PB6..PB9 (không remap). Mặc định
     * kênh 1 = PB6; đổi chân bằng -DWS2812_TIM_CH=2 (PB7), 3 (PB8), 4 (PB9).
     * Mode chân: AF đẩy kéo 50 MHz (0xB), hoặc AF open-drain (0xF) nếu
     * WS2812_OPEN_DRAIN = 1: PB6..PB9 chịu 5 V (FT), kéo DIN lên 5 V bằng 1 kΩ
     * thì đèn nhận mức cao 5 V thay vì 3,3 V (dưới ngưỡng 0,7·VDD = 3,5 V). */
    const uint32_t mode = WS2812_OPEN_DRAIN ? 0xFUL : 0xBUL;
    const uint32_t pin  = 5U + (uint32_t)WS2812_TIM_CH;          /* 6..9 */
    volatile uint32_t *cr = (pin < 8U) ? &GPIOB->CRL : &GPIOB->CRH;
    const uint32_t     psh = (pin & 7U) * 4U;
    *cr = (*cr & ~(0xFUL << psh)) | (mode << psh);

    /* Xung nhịp bộ định thời APB1: gấp đôi PCLK1 nếu APB1 có chia (72 MHz trên Blue Pill). */
    const uint32_t pclk1 = HAL_RCC_GetPCLK1Freq();
    const uint32_t tclk  = ((RCC->CFGR & RCC_CFGR_PPRE1) == RCC_CFGR_PPRE1_DIV1) ? pclk1 : (2U * pclk1);
    const uint32_t ticks = (tclk + 400000U) / 800000U;  /* số nhịp / bit, 90 ở 72 MHz */
    /* Chung được cho WS2812, WS2812B đời mới và WS2818 (T0H 0,22–0,38 µs, T1H 0,58–1,0 µs).
     * 21/12: bản 0,40 µs làm WS2818 đọc mọi bit 0 thành 1, mọi màu ra trắng. */
    s_t0 = (uint16_t)((ticks * 22U + 50U) / 100U);      /* 0,28 µs = 20 nhịp ở 72 MHz */
    s_t1 = (uint16_t)((ticks * 60U + 50U) / 100U);      /* 0,75 µs = 54 nhịp */

    TIM4->CR1   = 0U;
    TIM4->DIER  = 0U;
    TIM4->PSC   = 0U;
    TIM4->ARR   = (uint16_t)(ticks - 1U);
    s_ccr = &TIM4->CCR1 + (WS2812_TIM_CH - 1);   /* CCR1..CCR4 liền nhau, cách 4 byte */
    *s_ccr = 0U;
    /* PWM mode 1 (OCxM = 110) + đệm CCRx (OCxPE). Kênh 1/2 ở CCMR1, 3/4 ở CCMR2,
     * mỗi kênh 8 bit; kênh chẵn nằm ở byte cao. */
    const uint32_t oc  = TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1PE;
    const uint32_t sh  = ((WS2812_TIM_CH - 1U) & 1U) * 8U;
    if (WS2812_TIM_CH <= 2) {
        TIM4->CCMR1 = (TIM4->CCMR1 & ~(0xFFUL << sh)) | (oc << sh);
    } else {
        TIM4->CCMR2 = (TIM4->CCMR2 & ~(0xFFUL << sh)) | (oc << sh);
    }
    const uint32_t ccer = 4U * (WS2812_TIM_CH - 1U);           /* CCxE ở bit 0/4/8/12 */
    TIM4->CCER  = (TIM4->CCER & ~(0xFUL << ccer)) | (TIM_CCER_CC1E << ccer);
    TIM4->CR1   = TIM_CR1_ARPE;
    TIM4->EGR   = TIM_EGR_UG;                             /* nạp ARR/CCR1 vào thanh ghi bóng */
    TIM4->DIER  = TIM_DIER_UDE;                           /* tràn → yêu cầu DMA1 kênh 7 */
    TIM4->CR1  |= TIM_CR1_CEN;

    DMA1_Channel7->CCR  = 0U;
    DMA1_Channel7->CPAR = (uint32_t)s_ccr;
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
