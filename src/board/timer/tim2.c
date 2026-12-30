#include "board/timer/tim2.h"

void TIM2_Init(void)
{
    __HAL_RCC_TIM2_CLK_ENABLE();

    TIM2->CR1 = 0u;
    TIM2->SMCR = 0u;
    TIM2->PSC = 0u;
    TIM2->CCMR1 = TIM_OCMODE_PWM2;
    TIM2->CCR1 = 850u;
    TIM2->CR2 = TIM_TRGO_OC1REF;
    TIM2->ARR = 9999u;
    TIM2->CNT = 0u;
    TIM2->EGR = TIM_EGR_UG;
    TIM2->SR = 0u;
    TIM2->CR1 = TIM_CR1_CEN;
}
