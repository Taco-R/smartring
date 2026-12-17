#include "bsp_delay.h"

void Delay_Init(void)
{
    DEM_CR |= DEM_CR_TRCENA;
    DWT_CYCCNT = 0;
    DWT_CR |= DWT_CR_CYCCNTENA;
}

void delay_us(uint32_t us)
{
    uint32_t start = DWT_CYCCNT;
    uint32_t n = us * 72UL;              /* 72 cycles per us @ 72MHz */
    while ((uint32_t)(DWT_CYCCNT - start) < n)
    {
    }
}
