#include "bsp_led.h"

/* TIM3 PWM ARR = 255, so duty 0..255 maps directly to RGB level.
 * Common-anode: OC active-low (CCxP=1), larger CCR = brighter.
 */
static void LED_TIM3_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef       TIM_OCInitStructure;

    RCC_APB1PeriphClockCmd(LED_TIM_CLK, ENABLE);

    /* partial remap: CH2->PB5, CH3->PB0, CH4->PB1 */
    GPIO_PinRemapConfig(GPIO_PartialRemap_TIM3, ENABLE);

    TIM_TimeBaseStructure.TIM_Prescaler     = 0;
    TIM_TimeBaseStructure.TIM_CounterMode   = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_Period        = 255;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(LED_TIM, &TIM_TimeBaseStructure);

    TIM_OCInitStructure.TIM_OCMode      = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse       = 0;
    /* common-anode active low */
    TIM_OCInitStructure.TIM_OCPolarity  = TIM_OCPolarity_Low;

    TIM_OC2Init(LED_TIM, &TIM_OCInitStructure);   /* PB5 / CH2 */
    TIM_OC3Init(LED_TIM, &TIM_OCInitStructure);   /* PB0 / CH3 */
    TIM_OC4Init(LED_TIM, &TIM_OCInitStructure);   /* PB1 / CH4 */

    TIM_OC2PreloadConfig(LED_TIM, TIM_OCPreload_Enable);
    TIM_OC3PreloadConfig(LED_TIM, TIM_OCPreload_Enable);
    TIM_OC4PreloadConfig(LED_TIM, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(LED_TIM, ENABLE);

    TIM_Cmd(LED_TIM, ENABLE);
}

void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(LED_GPIO_CLK | RCC_APB2Periph_AFIO, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = LED_R_PIN | LED_G_PIN | LED_B_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_R_PORT, &GPIO_InitStructure);

    LED_TIM3_Init();
    LED_AllOff();
}

void LED_SetRGB(uint8_t red, uint8_t green, uint8_t blue)
{
    TIM_SetCompare2(LED_TIM, (uint16_t)red);
    TIM_SetCompare3(LED_TIM, (uint16_t)green);
    TIM_SetCompare4(LED_TIM, (uint16_t)blue);
}

void LED_AllOff(void)
{
    LED_SetRGB(0, 0, 0);
}
