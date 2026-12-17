#ifndef __BSP_LED_H
#define __BSP_LED_H

#include "stm32f10x.h"

/* RGB LED, common-anode (active low), TIM3 PWM
 * R = PB5 / TIM3_CH2, G = PB0 / TIM3_CH3, B = PB1 / TIM3_CH4
 * partial remap: CH2->PB5, CH3->PB0, CH4->PB1
 */
#define LED_R_PORT      GPIOB
#define LED_R_PIN       GPIO_Pin_5
#define LED_G_PORT      GPIOB
#define LED_G_PIN       GPIO_Pin_0
#define LED_B_PORT      GPIOB
#define LED_B_PIN       GPIO_Pin_1
#define LED_GPIO_CLK    RCC_APB2Periph_GPIOB
#define LED_TIM         TIM3
#define LED_TIM_CLK     RCC_APB1Periph_TIM3

void LED_Init(void);
void LED_SetRGB(uint8_t red, uint8_t green, uint8_t blue);
void LED_AllOff(void);

#endif /* __BSP_LED_H */
