#ifndef __BSP_DHT11_H
#define __BSP_DHT11_H

#include "stm32f10x.h"

/* DHT11: VCC->3V3, DATA->PE6, GND->GND, 4.7k pull-up */
#define DHT11_PORT       GPIOE
#define DHT11_PIN        GPIO_Pin_6
#define DHT11_GPIO_CLK   RCC_APB2Periph_GPIOE
#define DHT11_SHIFT      (24UL)          /* GPIOE_CRL[27:24] for pin 6 */

/* returns 1 on success; buf[0]=humi int, buf[1]=humi frac,
 * buf[2]=temp int, buf[3]=temp frac/sign, buf[4]=checksum */
uint8_t DHT11_ReadByte(uint8_t *buf);

#endif /* __BSP_DHT11_H */
