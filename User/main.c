/*=============================================================================
 * File      : main.c
 * Function  : DHT11 temp/humidity + RGB LED + buzzer, UART command control
 * Board     : Fire ZhinanZhe (STM32F103VET6)
 *
 * Wiring:
 *   - DHT11 : VCC->3V3, DATA->PE6, GND->GND (1-wire, 4.7k pull-up needed)
 *   - RGB   : R=PB5(TIM3_CH2), G=PB0(TIM3_CH3), B=PB1(TIM3_CH4), common-anode active-low
 *   - Buzzer: PA8 (TIM1_CH1, 2kHz PWM)
 *   - UART  : USART1_TX=PA9, USART1_RX=PA10 -> on-board CH340G, 115200 8N1
 *
 * UART commands (send one character, no Enter needed):
 *   '1' = RGB LED on (7-color cycle, 500ms on / 500ms off per color)
 *   '2' = LED off
 *   '3' = buzzer on (2kHz)
 *   '4' = buzzer off
 *   '0' = all stop (LED off + buzzer off)
 *
 * Temp/humidity printed every 2s, e.g.:
 *   [CLASSROOM] TEMP: 26.0 C   HUMI: 58.0 %RH
 *
 * Note: System clock is set to 72MHz by SystemInit() in project system_stm32f10x.c.
 *       This file uses register-level code, no standard library functions.
 *===========================================================================*/

#include "stm32f10x.h"
#include <stdint.h>

/*---------------- DWT cycle counter (72MHz, 1us = 72 cycles) -------------*/
#define DEMCR        (*((volatile uint32_t *)0xE000EDFCUL))
#define DWT_CTRL     (*((volatile uint32_t *)0xE0001000UL))
#define DWT_CYCCNT   (*((volatile uint32_t *)0xE0001004UL))
#define CYCLES_PER_US  (72UL)

#define DHT_TIMEOUT  (200UL  * CYCLES_PER_US)

/*---------------- RGB LED cycling params ----------------*/
#define RAINBOW_COLORS   (7UL)
#define LED_STEP_MS      (500UL)   /* 500ms on/off per color */

/*---------------- Buzzer PWM: 72MHz/36000 = 2kHz, 50% duty ---------------*/
#define BEEP_ARR   (35999UL)
#define BEEP_CCR   (18000UL)

/*---------------- Pins ----------------*/
#define LED_R_PIN  ((uint32_t)(1UL << 5))   /* PB5 / TIM3_CH2 */
#define LED_G_PIN  ((uint32_t)(1UL << 0))   /* PB0 / TIM3_CH3 */
#define LED_B_PIN  ((uint32_t)(1UL << 1))   /* PB1 / TIM3_CH4 */
#define BEEP_PIN   ((uint32_t)(1UL << 8))   /* PA8 / TIM1_CH1 */
#define DHT_PIN    ((uint32_t)(1UL << 6))   /* PE6 */
#define DHT_SHIFT  (24UL)                   /* GPIOE_CRL[27:24] */

/* RGB color table (R,G,B), common-anode: larger value = brighter */
static const uint8_t rainbow[RAINBOW_COLORS][3] =
{
    { 255u,   0u,   0u },   /* Red */
    { 255u, 128u,   0u },   /* Orange */
    { 255u, 255u,   0u },   /* Yellow */
    {   0u, 255u,   0u },   /* Green */
    {   0u, 255u, 255u },   /* Cyan */
    {   0u,   0u, 255u },   /* Blue */
    { 128u,   0u, 255u }    /* Purple */
};

/*---------------- Global state ----------------*/
static volatile uint32_t g_ms;              /* ms counter (SysTick) */
static volatile uint32_t g_last_step;       /* last color-change time */
static volatile uint8_t  g_led_run;         /* RGB LED running flag */
static volatile uint8_t  g_led_lit;         /* current ON/OFF state */
static volatile uint32_t g_led_idx;         /* current color index */
static volatile uint8_t  g_cmd;             /* UART command char received */

/*==================== Precise delay (DWT) ====================*/
static void dwt_init(void)
{
    DEMCR      |= ((uint32_t)1UL << 24);    /* TRCENA */
    DWT_CYCCNT  = 0UL;
    DWT_CTRL   |= 1UL;                      /* enable cycle counter */
}

static void delay_us(uint32_t us)
{
    uint32_t start = DWT_CYCCNT;
    uint32_t n = us * CYCLES_PER_US;
    while ((uint32_t)(DWT_CYCCNT - start) < n) { }
}

/*==================== UART USART1 ====================*/
static void uart_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN | RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;

    /* PA9 = TX(AF push-pull 50MHz=0xB, CRH[7:4]); PA10 = RX(floating input=0x4, CRH[11:8]) */
    GPIOA->CRH = (GPIOA->CRH & ~((uint32_t)0xF << 4)) | ((uint32_t)0xB << 4);
    GPIOA->CRH = (GPIOA->CRH & ~((uint32_t)0xF << 8)) | ((uint32_t)0x4 << 8);

    USART1->BRR = 0x271UL;                  /* 115200 @ PCLK2=72MHz */
    USART1->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;
    NVIC_EnableIRQ(USART1_IRQn);
}

static void uart_putc(char c)
{
    while ((USART1->SR & USART_SR_TXE) == 0U) { }
    USART1->DR = (uint32_t)c;
}

static void uart_puts(const char *s)
{
    while (*s != '\0') { uart_putc(*s++); }
}

static void uart_put_u8(uint8_t v)           /* print 0-255 decimal */
{
    uint32_t x = v;
    if (x >= 100UL) { uart_putc((char)('0' + x / 100UL)); x %= 100UL; }
    if (x >= 10UL)  { uart_putc((char)('0' + x / 10UL));  x %= 10UL;  }
    uart_putc((char)('0' + x));
}

void USART1_IRQHandler(void)
{
    if ((USART1->SR & USART_SR_RXNE) != 0U)
    {
        g_cmd = (uint8_t)(USART1->DR & 0xFFUL);   /* save command, handled in main loop */
    }
}

/*==================== RGB LED / buzzer low-level ====================*/
static void set_rgb(uint8_t red, uint8_t green, uint8_t blue)
{
    TIM3->CCR2 = (uint32_t)red;              /* PB5 / CH2 */
    TIM3->CCR3 = (uint32_t)green;            /* PB0 / CH3 */
    TIM3->CCR4 = (uint32_t)blue;             /* PB1 / CH4 */
}

static void beep_set(uint8_t on)
{
    if (on != 0U)
    {
        TIM1->CCR1 = BEEP_CCR;               /* 50% duty -> on */
    }
    else
    {
        TIM1->CCR1 = 0UL;                    /* no PWM -> off */
    }
    TIM1->EGR = 1UL;                         /* update CCR */
}

/*==================== GPIO / timer init ====================*/
static void gpio_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN | RCC_APB2ENR_IOPAEN |
                    RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPEEN;

    /* PA8 = AF push-pull 50MHz (0xB, CRH[3:0]) -> TIM1_CH1 drives buzzer */
    GPIOA->CRH = (GPIOA->CRH & ~((uint32_t)0xF << 0)) | ((uint32_t)0xB << 0);

    /* PB5 / PB0 / PB1 = AF push-pull 50MHz (0xB) -> TIM3_CH2/3/4 drives RGB */
    GPIOB->CRL = (GPIOB->CRL & ~((uint32_t)0xF << 0))  | ((uint32_t)0xB << 0);
    GPIOB->CRL = (GPIOB->CRL & ~((uint32_t)0xF << 4))  | ((uint32_t)0xB << 4);
    GPIOB->CRL = (GPIOB->CRL & ~((uint32_t)0xF << 20)) | ((uint32_t)0xB << 20);

    /* PE6 = input pull-up (CNF=10,MODE=00=0x8) idle, DHT11 1-wire */
    GPIOE->CRL = (GPIOE->CRL & ~((uint32_t)0xF << DHT_SHIFT)) | ((uint32_t)0x8 << DHT_SHIFT);
    GPIOE->BSRR = DHT_PIN;
}

static void tim3_pwm_init(void)              /* RGB LED */
{
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    /* TIM3 partial remap: CH2->PB5, CH3->PB0, CH4->PB1 */
    AFIO->MAPR &= ~((uint32_t)0x3 << 10);
    AFIO->MAPR |=  ((uint32_t)0x2 << 10);

    TIM3->PSC = 0UL;
    TIM3->ARR = 255UL;
    TIM3->CCR2 = 0UL;
    TIM3->CCR3 = 0UL;
    TIM3->CCR4 = 0UL;

    /* CH2:OC2M=110,OC2PE=1; CH3/CH4 same (CCMR2) */
    TIM3->CCMR1 = ((uint32_t)6UL << 12) | ((uint32_t)1UL << 11);
    TIM3->CCMR2 = ((uint32_t)6UL << 12) | ((uint32_t)1UL << 11) |
                  ((uint32_t)6UL << 4)  | ((uint32_t)1UL << 3);
    /* active low (common-anode): CCxP=1, CCxE=1 */
    TIM3->CCER = ((uint32_t)1UL << 4) | ((uint32_t)1UL << 5) |
                 ((uint32_t)1UL << 8) | ((uint32_t)1UL << 9) |
                 ((uint32_t)1UL << 12)| ((uint32_t)1UL << 13);

    TIM3->EGR = 1UL;
    TIM3->CR1 = ((uint32_t)1UL << 7) | ((uint32_t)1UL << 0);   /* ARPE | CEN */
}

static void tim1_beep_init(void)             /* buzzer */
{
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;

    TIM1->CR1   = 0UL;
    TIM1->PSC   = 0UL;
    TIM1->ARR   = BEEP_ARR;                  /* 72MHz/36000 = 2kHz */
    TIM1->CCR1  = 0UL;                       /* initially off */

    TIM1->CCMR1 = ((uint32_t)6UL << 4) | ((uint32_t)1UL << 3);  /* CH1 PWM1 + preload */
    TIM1->CCER  = ((uint32_t)1UL << 0);                          /* CC1E=1 */
    TIM1->BDTR  = ((uint32_t)1UL << 15);                         /* MOE=1 */
    TIM1->EGR   = 1UL;
    TIM1->CR1   = ((uint32_t)1UL << 7) | ((uint32_t)1UL << 0);   /* ARPE | CEN */
}

/*==================== SysTick 1ms: RGB LED cycling ====================*/
void SysTick_Handler(void)
{
    g_ms++;
    if (g_led_run != 0U)
    {
        if ((uint32_t)(g_ms - g_last_step) >= LED_STEP_MS)
        {
            g_last_step = g_ms;
            if (g_led_lit != 0U)
            {
                g_led_lit = 0U;
                set_rgb(0U, 0U, 0U);        /* off 500ms */
            }
            else
            {
                g_led_idx++;
                if (g_led_idx >= RAINBOW_COLORS) { g_led_idx = 0UL; }
                g_led_lit = 1U;
                set_rgb(rainbow[g_led_idx][0],
                        rainbow[g_led_idx][1],
                        rainbow[g_led_idx][2]);   /* on 500ms */
            }
        }
    }
}

/*==================== DHT11 1-wire (PE6) ====================*/
static void dht_release(void)                /* switch to input pull-up, release bus */
{
    GPIOE->BSRR = DHT_PIN;
    GPIOE->CRL = (GPIOE->CRL & ~((uint32_t)0xF << DHT_SHIFT)) | ((uint32_t)0x8 << DHT_SHIFT);
}

static void dht_low(void)                    /* switch to push-pull output and pull low */
{
    GPIOE->BRR = DHT_PIN;
    GPIOE->CRL = (GPIOE->CRL & ~((uint32_t)0xF << DHT_SHIFT)) | ((uint32_t)0x3 << DHT_SHIFT);
}

static uint8_t dht_read_bit(void)
{
    uint32_t t;
    /* wait for low (each bit starts 50-58us) */
    t = DWT_CYCCNT;
    while ((GPIOE->IDR & DHT_PIN) != 0U) { if ((uint32_t)(DWT_CYCCNT - t) > DHT_TIMEOUT) return 0xFFu; }
    /* wait for rising edge */
    t = DWT_CYCCNT;
    while ((GPIOE->IDR & DHT_PIN) == 0U) { if ((uint32_t)(DWT_CYCCNT - t) > DHT_TIMEOUT) return 0xFFu; }
    /* sample 40us after rising edge: still high=1, gone low=0 */
    delay_us(40U);
    return ((GPIOE->IDR & DHT_PIN) != 0U) ? 1U : 0U;
}

/* returns 1 on success; buf[0..4]=humid int/frac, temp int/sign+frac, checksum */
static uint8_t dht11_read(uint8_t *buf)
{
    uint32_t t;
    uint8_t i, j, b, sum;

    dht_low();
    delay_us(20000U);                        /* start low 20ms */
    dht_release();
    delay_us(30U);                           /* wait for response after release */

    /* response: low ~83us */
    t = DWT_CYCCNT;
    while ((GPIOE->IDR & DHT_PIN) != 0U) { if ((uint32_t)(DWT_CYCCNT - t) > DHT_TIMEOUT) return 0U; }
    /* response: high ~87us */
    t = DWT_CYCCNT;
    while ((GPIOE->IDR & DHT_PIN) == 0U) { if ((uint32_t)(DWT_CYCCNT - t) > DHT_TIMEOUT) return 0U; }

    /* 40bit = 5 bytes, MSB first */
    for (j = 0U; j < 5U; j++)
    {
        b = 0U;
        for (i = 0U; i < 8U; i++)
        {
            b <<= 1;
            b |= dht_read_bit();
            if (b == 0xFFu) { return 0U; }
        }
        buf[j] = b;
    }

    sum = (uint8_t)(buf[0] + buf[1] + buf[2] + buf[3]);
    if (sum != buf[4]) { return 0U; }
    return 1U;
}

static void dht_task(void)
{
    uint8_t d[5];
    uint8_t humi, temp;

    if (dht11_read(d) == 0U)
    {
        uart_puts("[CLASSROOM] DHT11 ERROR (check wiring / pull-up)\r\n");
        return;
    }
    humi = d[0];
    temp = d[2];
    uart_puts("[CLASSROOM] TEMP: ");
    if ((d[3] & 0x80U) != 0U) { uart_putc('-'); }   /* bit7=1 negative temp */
    uart_put_u8(temp);
    uart_puts(".0 C   HUMI: ");
    uart_put_u8(humi);
    uart_puts(".0 %RH\r\n");
}

/*==================== Command handling ====================*/
static void rgb_on(void)
{
    g_led_run = 1U;
    g_led_lit = 1U;
    g_led_idx = 0UL;
    g_last_step = g_ms;
    set_rgb(rainbow[0][0], rainbow[0][1], rainbow[0][2]);  /* immediately red */
}

static void rgb_off(void)
{
    g_led_run = 0U;
    g_led_lit = 0U;
    set_rgb(0U, 0U, 0U);
}

static void all_stop(void)
{
    rgb_off();
    beep_set(0U);
}

static void cmd_task(void)
{
    uint8_t c = g_cmd;
    if (c == 0U) { return; }
    g_cmd = 0U;

    if (c == (uint8_t)'1')
    {
        rgb_on();                            /* 1 = LED on (color cycle) */
        uart_puts("CMD 1: RGB LED ON\r\n");
    }
    else if (c == (uint8_t)'2')
    {
        rgb_off();                           /* 2 = LED off */
        uart_puts("CMD 2: RGB LED OFF\r\n");
    }
    else if (c == (uint8_t)'3')
    {
        beep_set(1U);                        /* 3 = buzzer on */
        uart_puts("CMD 3: BEEP ON\r\n");
    }
    else if (c == (uint8_t)'4')
    {
        beep_set(0U);                        /* 4 = buzzer off */
        uart_puts("CMD 4: BEEP OFF\r\n");
    }
    else if (c == (uint8_t)'0')
    {
        all_stop();                          /* 0 = all stop (LED off + buzzer off) */
        uart_puts("CMD 0: ALL STOP\r\n");
    }
    else
    {
        uart_puts("Unknown cmd. Use 1=LED ON 2=LED OFF 3=BEEP ON 4=BEEP OFF 0=ALL STOP\r\n");
    }
}

/*==================== Main ====================*/
int main(void)
{
    uint32_t dht_tick;

    /* SysTick = HCLK(72MHz)/1000 -> 1ms tick */
    SysTick_Config(SystemCoreClock / 1000UL);

    dwt_init();
    gpio_init();
    tim3_pwm_init();
    tim1_beep_init();
    uart_init();

    set_rgb(0U, 0U, 0U);
    beep_set(0U);
    g_led_run = 0U;
    g_cmd = 0U;
    g_ms = 0UL;
    g_last_step = 0UL;

    uart_puts("\r\n=========================================\r\n");
    uart_puts(" DHT11 + RGB LED + BEEP  (115200 8N1)\r\n");
    uart_puts(" CMD: 1=LED ON  2=LED OFF  3=BEEP ON  4=BEEP OFF  0=ALL STOP\r\n");
    uart_puts(" Temp/Humi printed every 2s\r\n");
    uart_puts("=========================================\r\n");

    dht_tick = g_ms;
    delay_us(2000000UL);                     /* power-on wait 2s for DHT11 to settle */

    while (1)
    {
        cmd_task();                          /* handle UART commands 0/1/2/3/4 */
        if ((uint32_t)(g_ms - dht_tick) >= 2000UL)
        {
            dht_tick = g_ms;
            dht_task();                      /* print temp/humidity every 2s */
        }
    }
}
