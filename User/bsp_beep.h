#ifndef __BSP_BEEP_H
#define __BSP_BEEP_H

#include "stm32f10x.h"

/* Buzzer: PA8 / TIM1_CH1, 2kHz PWM, 50% duty when on */
#define BEEP_PORT       GPIOA
#define BEEP_PIN        GPIO_Pin_8
#define BEEP_GPIO_CLK   RCC_APB2Periph_GPIOA
#define BEEP_TIM        TIM1
#define BEEP_TIM_CLK    RCC_APB2Periph_TIM1
#define BEEP_ARR        (35999UL)       /* 72MHz / 36000 = 2kHz */
#define BEEP_CCR        (18000UL)       /* 50% duty */

void BEEP_Init(void);
void BEEP_On(void);
void BEEP_Off(void);

#endif /* __BSP_BEEP_H */
