/*=============================================================================
 * ??      : main.c
 * ??      : ?? DHT11 ???, ?? USART1 ??????????
 * ???    : ?? ??? (STM32F103VET6, LQFP100)
 * ????  : DHT11 VCC -> 3V3,  DATA -> PE6,  GND -> GND
 *             USART1_TX = PA9, USART1_RX = PA10 (?? CH340G USB ???)
 * ????  : 115200???, 8???, 1???, ???, ???
 *
 * ??      : ??????????, ??? CMSIS ? stm32f10x.h,
 *             ??? SPL/HAL ?? .c ???, ???? Keil ???????
 *             ???????????? SystemInit() ??? 72MHz?
 *===========================================================================*/

#include "stm32f10x.h"
#include <stdio.h>

/*-----------------------------------------------------------------------------
 * ????: SystemInit() ?? SYSCLK/HCLK/PCLK2 ?? 72MHz
 *---------------------------------------------------------------------------*/
#define SYSCLK_HZ              72000000UL

/*-----------------------------------------------------------------------------
 * DHT11 ???? PE6
 * PE6 ?? CRL (Pin0~7), ????? 4 bit, PE6 -> bit[27:24]
 *   CNF=00 MODE=11 (0x3) : ???? 50MHz -> ??????
 *   CNF=01 MODE=00 (0x4) : ????       -> ????, ???????
 *---------------------------------------------------------------------------*/
#define DHT11_GPIO             GPIOE
#define DHT11_PIN              6U
#define DHT11_SHIFT            (DHT11_PIN * 4U)

#define DHT11_MODE_OUT()  do { DHT11_GPIO->CRL = (DHT11_GPIO->CRL & ~((uint32_t)0xF << DHT11_SHIFT)) | \
                                                  ((uint32_t)0x3 << DHT11_SHIFT); } while(0)
#define DHT11_MODE_IN()   do { DHT11_GPIO->CRL = (DHT11_GPIO->CRL & ~((uint32_t)0xF << DHT11_SHIFT)) | \
                                                  ((uint32_t)0x4 << DHT11_SHIFT); } while(0)
#define DHT11_LOW()       do { DHT11_GPIO->BRR  = (uint32_t)1 << DHT11_PIN; } while(0)
#define DHT11_HIGH()      do { DHT11_GPIO->BSRR = (uint32_t)1 << DHT11_PIN; } while(0)
#define DHT11_READ()      (((DHT11_GPIO->IDR) >> DHT11_PIN) & (uint32_t)1)

/*-----------------------------------------------------------------------------
 * ?? SysTick ????? (SysTick ???? HCLK = 72MHz, ????)
 *---------------------------------------------------------------------------*/
static void Delay_Init(void)
{
    SysTick->CTRL &= ~((uint32_t)1 << 2);   /* CLKSOURCE = 0 (???) */
    SysTick->CTRL |=  ((uint32_t)1 << 2);   /* CLKSOURCE = 1 -> HCLK 72MHz */
}

static void Delay_us(uint32_t us)
{
    uint32_t ticks = us * (SYSCLK_HZ / 1000000UL);   /* 1us = 72 ????? */

    if(ticks == 0U) return;

    SysTick->LOAD = ticks - 1U;
    SysTick->VAL  = 0U;                     /* ? VAL ??? COUNTFLAG */
    SysTick->CTRL |=  ((uint32_t)1 << 0);   /* ENABLE=1, TICKINT=0 */
    while((SysTick->CTRL & ((uint32_t)1 << 16)) == 0U) { /* ?? COUNTFLAG */ }
    SysTick->CTRL &= ~((uint32_t)1 << 0);   /* ?? SysTick */
}

static void Delay_ms(uint32_t ms)
{
    while(ms--) {
        Delay_us(1000U);
    }
}

/*-----------------------------------------------------------------------------
 * USART1 ???: PA9=TX(????), PA10=RX(????), 115200 8N1
 * BRR = 72000000 / 115200 = 625 = 0x271 (?? 0x27, ?? 0x1)
 *---------------------------------------------------------------------------*/
static void USART1_Init(void)
{
    /* ?? GPIOA / USART1 / AFIO ?? (?? APB2) */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_USART1EN | RCC_APB2ENR_AFIOEN;

    /* PA9 : CNF=10(????) MODE=11(50MHz) -> 0xB, ?? CRH bit[7:4]  */
    GPIOA->CRH = (GPIOA->CRH & ~((uint32_t)0xF << 4)) | ((uint32_t)0xB << 4);
    /* PA10: CNF=01(????) MODE=00         -> 0x4, ?? CRH bit[11:8] */
    GPIOA->CRH = (GPIOA->CRH & ~((uint32_t)0xF << 8)) | ((uint32_t)0x4 << 8);

    USART1->BRR = 0x271U;                                   /* 115200 @72MHz */
    USART1->CR1 = USART_CR1_UE | USART_CR1_TE;              /* ??USART+?? */
}

static void USART1_SendByte(uint8_t byte)
{
    while((USART1->SR & USART_SR_TXE) == 0U) { /* ???????? */ }
    USART1->DR = (uint32_t)byte;
}

static void USART1_SendStr(const char *str)
{
    while(*str != '\0') {
        USART1_SendByte((uint8_t)*str++);
    }
}

/*-----------------------------------------------------------------------------
 * DHT11 ?????
 *---------------------------------------------------------------------------*/
typedef struct {
    int16_t  temp;       /* ??????(??) */
    uint8_t  temp_dec;   /* ???? */
    uint8_t  humi;       /* ?????? */
    uint8_t  humi_dec;   /* ???? */
} DHT11_Data;

/* ??????????; ?? 0=??, 1=?? */
static uint8_t DHT11_WaitLevel(uint8_t level, uint32_t timeout_us)
{
    while(DHT11_READ() != level) {
        if(--timeout_us == 0U) return 1U;
        Delay_us(1U);
    }
    return 0U;
}

/* ??????(????)????: 54us? + 24us(0)/71us(1)? */
static uint8_t DHT11_ReadByte(void)
{
    uint8_t i;
    uint8_t byte = 0U;

    for(i = 0U; i < 8U; i++) {
        if(DHT11_WaitLevel(0U, 200U)) return 0U;   /* ???????? */
        if(DHT11_WaitLevel(1U, 200U)) return 0U;   /* ????           */

        Delay_us(40U);                             /* ????40us??   */
        byte <<= 1;
        if(DHT11_READ() != 0U) byte |= 1U;

        DHT11_WaitLevel(0U, 200U);                 /* ????????   */
    }
    return byte;
}

/**
 * ???? DHT11
 * ???: 0=??, 1=???, 2=????
 */
static uint8_t DHT11_Read(DHT11_Data *data)
{
    uint8_t buf[5];
    uint8_t i;
    uint8_t sum;

    RCC->APB2ENR |= RCC_APB2ENR_IOPEEN;            /* ?? GPIOE ?? */

    /* 1. ??????: ?? 20ms (???? 18~30ms) */
    DHT11_MODE_OUT();
    DHT11_LOW();
    Delay_ms(20U);

    /* 2. ????(??1????), ??????? */
    DHT11_HIGH();
    DHT11_MODE_IN();
    Delay_us(30U);

    /* 3. ???????: ?83us + ?87us */
    if(DHT11_WaitLevel(0U, 300U) != 0U) return 1U;
    if(DHT11_WaitLevel(1U, 300U) != 0U) return 1U;

    /* 4. ?? 40bit = 5??: ???/?, ???/?, ?? */
    for(i = 0U; i < 5U; i++) {
        buf[i] = DHT11_ReadByte();
    }

    /* 5. ??: ?????? = ???? */
    sum = (uint8_t)(buf[0] + buf[1] + buf[2] + buf[3]);
    if(sum != buf[4]) return 2U;

    data->humi     = buf[0];
    data->humi_dec = buf[1];
    data->temp_dec = (uint8_t)(buf[3] & 0x7FU);
    data->temp     = (int16_t)buf[2];
    if((buf[3] & 0x80U) != 0U) {                   /* bit7=1 ????? */
        data->temp = -data->temp;
    }

    return 0U;
}

/*-----------------------------------------------------------------------------
 * ???
 *---------------------------------------------------------------------------*/
int main(void)
{
    DHT11_Data dht;
    char       msg[80];
    uint8_t    err;
    uint16_t   count = 0U;

    Delay_Init();
    USART1_Init();

    USART1_SendStr("\r\n=========================================\r\n");
    USART1_SendStr(" DHT11 + USART1  OK  (115200 8N1)\r\n");
    USART1_SendStr(" Waiting 2s for sensor to stabilize...\r\n");
    USART1_SendStr("=========================================\r\n");

    /* DHT11 ??????? 2s ??? (????) */
    Delay_ms(2000U);

    while(1) {
        err = DHT11_Read(&dht);
        count++;

        if(err == 0U) {
            sprintf(msg, "NO.%d  Temperature: %d C   Humidity: %d %%RH\r\n",
                    (int)count, (int)dht.temp, (int)dht.humi);
        } else if(err == 1U) {
            sprintf(msg, "NO.%d  DHT11 no response! Check wiring / pull-up.\r\n", (int)count);
        } else {
            sprintf(msg, "NO.%d  DHT11 checksum error, data discarded.\r\n", (int)count);
        }

        USART1_SendStr(msg);

        /* ???????? 2s (????), ????????? */
        Delay_ms(2000U);
    }
}
