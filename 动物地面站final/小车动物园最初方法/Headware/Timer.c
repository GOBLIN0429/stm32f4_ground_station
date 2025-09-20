#include "stm32f4xx.h"                  // Device header

void TIM6_Init(void)       
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);

    TIM_TimeBaseInitTypeDef t;
    t.TIM_Prescaler = 100;   
    t.TIM_Period    = 8400-1; 
    TIM_TimeBaseInit(TIM6, &t);

    NVIC_InitTypeDef n;
    n.NVIC_IRQChannel                   = TIM6_DAC_IRQn;
    n.NVIC_IRQChannelPreemptionPriority = 1;
    n.NVIC_IRQChannelSubPriority        = 0;
    n.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&n);

	// 在编码器初始化中
TIM3->CCMR1 = (0x6 << 4) | TIM_CCMR1_CC1S_0 |  // 中等滤波器
             (0x6 << 12) | TIM_CCMR1_CC2S_0;
    TIM_ClearFlag(TIM6, TIM_FLAG_Update);
    TIM_ITConfig(TIM6, TIM_IT_Update, ENABLE);
    TIM_Cmd(TIM6, ENABLE);
}

