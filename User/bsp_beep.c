#include "bsp_beep.h"

static void BEEP_TIM1_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef       TIM_OCInitStructure;

    RCC_APB2PeriphClockCmd(BEEP_TIM_CLK, ENABLE);

    TIM_TimeBaseStructure.TIM_Prescaler     = 0;
    TIM_TimeBaseStructure.TIM_CounterMode   = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_Period        = BEEP_ARR;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(BEEP_TIM, &TIM_TimeBaseStructure);

    TIM_OCInitStructure.TIM_OCMode      = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse       = 0;              /* off initially */
    TIM_OCInitStructure.TIM_OCPolarity  = TIM_OCPolarity_High;
    TIM_OC1Init(BEEP_TIM, &TIM_OCInitStructure);
    TIM_OC1PreloadConfig(BEEP_TIM, TIM_OCPreload_Enable);

    TIM_ARRPreloadConfig(BEEP_TIM, ENABLE);
    TIM_CtrlPWMOutputs(BEEP_TIM, ENABLE);                 /* MOE for TIM1 */
    TIM_Cmd(BEEP_TIM, ENABLE);
}

void BEEP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(BEEP_GPIO_CLK | RCC_APB2Periph_AFIO, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = BEEP_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BEEP_PORT, &GPIO_InitStructure);

    BEEP_TIM1_Init();
    BEEP_Off();
}

void BEEP_On(void)
{
    TIM_SetCompare1(BEEP_TIM, BEEP_CCR);
}

void BEEP_Off(void)
{
    TIM_SetCompare1(BEEP_TIM, 0);
}
