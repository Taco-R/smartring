#ifndef __BSP_DELAY_H
#define __BSP_DELAY_H

#include "stm32f10x.h"

/* DWT cycle counter: 72MHz -> 1us = 72 cycles.
 * Only for DHT11 single-wire timing (FreeRTOS tick of 1ms is too coarse).
 * Task pacing uses vTaskDelay(), never this busy loop. */
#define DWT_CR       (*(volatile uint32_t *)0xE0001000)
#define DWT_CYCCNT   (*(volatile uint32_t *)0xE0001004)
#define DEM_CR       (*(volatile uint32_t *)0xE000EDFC)
#define DEM_CR_TRCENA     (1UL << 24)
#define DWT_CR_CYCCNTENA  (1UL << 0)

void Delay_Init(void);
void delay_us(uint32_t us);

#endif /* __BSP_DELAY_H */
