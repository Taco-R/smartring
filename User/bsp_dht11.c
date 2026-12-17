#include "bsp_dht11.h"
#include "bsp_delay.h"

#define DHT_TIMEOUT  (200UL * 72UL)     /* 200us in DWT cycles */
#define DHT_MASK     ((uint32_t)DHT11_PIN)

/* read PE6 level: 1 = high (idle), 0 = low */
static uint8_t DHT11_Level(void)
{
    return ((DHT11_PORT->IDR & DHT_MASK) != 0U) ? 1U : 0U;
}

/* switch PE6 to input pull-up (release bus) */
static void DHT11_Release(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin   = DHT11_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT11_PORT, &GPIO_InitStructure);
    GPIO_SetBits(DHT11_PORT, DHT11_PIN);
}

/* switch PE6 to push-pull output and drive low */
static void DHT11_Low(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin   = DHT11_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT11_PORT, &GPIO_InitStructure);
    GPIO_ResetBits(DHT11_PORT, DHT11_PIN);
}

static uint8_t DHT11_ReadBit(void)
{
    uint32_t t;

    /* every bit starts with ~50us LOW: wait while HIGH until line goes LOW */
    t = DWT_CYCCNT;
    while (DHT11_Level() != 0U)
    {
        if ((uint32_t)(DWT_CYCCNT - t) > DHT_TIMEOUT) { return 0xFF; }
    }
    /* wait for rising edge: wait while LOW until line goes HIGH */
    t = DWT_CYCCNT;
    while (DHT11_Level() == 0U)
    {
        if ((uint32_t)(DWT_CYCCNT - t) > DHT_TIMEOUT) { return 0xFF; }
    }
    /* sample 40us after rising: still HIGH = 1, already LOW = 0 */
    delay_us(40);
    return DHT11_Level();
}

/* returns 1 on success; buf[0]=humi int, buf[1]=humi frac,
 * buf[2]=temp int, buf[3]=temp frac/sign, buf[4]=checksum */
uint8_t DHT11_ReadByte(uint8_t *buf)
{
    uint32_t t;
    uint8_t i, j, b, sum;

    RCC_APB2PeriphClockCmd(DHT11_GPIO_CLK, ENABLE);

    DHT11_Low();
    delay_us(20000);                 /* start signal: low 20ms */
    DHT11_Release();
    delay_us(30);                    /* wait for sensor response */

    /* sensor response LOW ~83us: wait while HIGH until line goes LOW */
    t = DWT_CYCCNT;
    while (DHT11_Level() != 0U)
    {
        if ((uint32_t)(DWT_CYCCNT - t) > DHT_TIMEOUT) { return 0; }
    }
    /* sensor response HIGH ~87us: wait while LOW until line goes HIGH */
    t = DWT_CYCCNT;
    while (DHT11_Level() == 0U)
    {
        if ((uint32_t)(DWT_CYCCNT - t) > DHT_TIMEOUT) { return 0; }
    }

    /* 40 bits = 5 bytes, MSB first */
    for (j = 0; j < 5; j++)
    {
        b = 0;
        for (i = 0; i < 8; i++)
        {
            b <<= 1;
            b |= DHT11_ReadBit();
            if (b == 0xFF) { return 0; }
        }
        buf[j] = b;
    }

    sum = (uint8_t)(buf[0] + buf[1] + buf[2] + buf[3]);
    if (sum != buf[4]) { return 0; }
    return 1;
}
