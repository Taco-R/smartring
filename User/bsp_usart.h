#ifndef __BSP_USART_H
#define __BSP_USART_H

#include "stm32f10x.h"

/* Fire "Zhizhe" board: USART1 <-> CH340G USB-serial
 * PA9 = USART1_TX, PA10 = USART1_RX (see schematic page 3)
 */
#define DEBUG_USART1            USART1
#define DEBUG_USART_CLK         RCC_APB2Periph_USART1
#define DEBUG_USART_GPIO_CLK    RCC_APB2Periph_GPIOA
#define DEBUG_USART_TX_PORT     GPIOA
#define DEBUG_USART_TX_PIN      GPIO_Pin_9
#define DEBUG_USART_RX_PORT     GPIOA
#define DEBUG_USART_RX_PIN      GPIO_Pin_10
#define DEBUG_USART_IRQn        USART1_IRQn
#define DEBUG_USART_BAUDRATE    115200

void USART1_Init(void);
void USART1_SendByte(char ch);
void USART1_SendString(const char *str);

#endif /* __BSP_USART_H */
