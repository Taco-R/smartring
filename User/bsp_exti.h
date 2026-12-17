#ifndef __BSP_EXTI_H
#define __BSP_EXTI_H

#include "stm32f10x.h"

/* Keys: K1 = PA0 / EXTI0, K2 = PC13 / EXTI13, falling edge, internal pull-up */
#define KEY1_PORT       GPIOA
#define KEY1_PIN        GPIO_Pin_0
#define KEY1_GPIO_CLK   RCC_APB2Periph_GPIOA
#define KEY1_INT_EXTI_LINE   EXTI_Line0
#define KEY1_INT_EXTI_IRQ    EXTI0_IRQn

#define KEY2_PORT       GPIOC
#define KEY2_PIN        GPIO_Pin_13
#define KEY2_GPIO_CLK   RCC_APB2Periph_GPIOC
#define KEY2_INT_EXTI_LINE   EXTI_Line13
#define KEY2_INT_EXTI_IRQ    EXTI15_10_IRQn

void EXTI_Key_Init(void);

#endif /* __BSP_EXTI_H */
