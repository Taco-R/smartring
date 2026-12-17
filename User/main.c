/**
 *****************************************************************************
 * @file    main.c
 * @brief   Main entry (standard RTOS pattern, Fire Task09 style)
 *
 *  Board : Fire ZhinanZhe (STM32F103VET6)
 *  Tasks : 5 tasks managed by FreeRTOS
 *          1) KEY    - K1(PA0)/K2(PC13) EXTI interrupt + queue
 *          2) UART   - USART1 RXNE interrupt + queue (serial input)
 *          3) LED    - RGB seven-color cycling (TIM3 PWM)
 *          4) BEEP   - buzzer on/off (TIM1 PWM)
 *          5) DHT11  - temperature/humidity -> UART every 2s
 *
 *  Commands (USART1, 115200 8N1): 1=LED ON 2=LED OFF 3=BEEP ON 4=BEEP OFF 0=ALL STOP
 *  K1: cycles 1->2->3->4->0 ; K2: emergency all stop
 *
 *  Wiring: DHT11 DATA->PE6, RGB R=PB5/G=PB0/B=PB1, Buzzer=PA8,
 *          K1=PA0, K2=PC13, USART1 TX=PA9/RX=PA10 (CH340G)
 *****************************************************************************
 */

#include "stm32f10x.h"
#include "FreeRTOS.h"
#include "task.h"
#include "app.config.h"
#include "bsp_led.h"
#include "bsp_beep.h"
#include "bsp_usart.h"
#include "bsp_exti.h"
#include "bsp_delay.h"

/* BSP hardware initialization: every peripheral used by the five tasks */
static void BSP_Init(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);  /* 4 bits preemption priority */

    Delay_Init();       /* DWT counter for DHT11 us timing */
    USART1_Init();      /* USART1 115200 8N1 + RXNE interrupt */
    LED_Init();         /* RGB TIM3 PWM */
    BEEP_Init();        /* buzzer TIM1 PWM */
    EXTI_Key_Init();    /* K1/K2 EXTI interrupts */
}

/**
 * @brief  Main function: program entry (standard RTOS pattern)
 */
int main(void)
{
    BaseType_t xReturn = pdPASS;

    BSP_Init();

    /* create RTOS objects before the scheduler starts */
    q_uart_queue  = xQueueCreate(8, sizeof(uint8_t));
    q_key_queue   = xQueueCreate(4, sizeof(uint8_t));
    q_beep_queue  = xQueueCreate(4, sizeof(BeepMsg_t));
    q_led_queue   = xQueueCreate(4, sizeof(LedMsg_t));
    g_print_mutex = xSemaphoreCreateMutex();

    printf("\r\n=========================================\r\n");
    printf(" Task09 FreeRTOS multitask (DHT11 + RGB + BEEP)\r\n");
    printf(" 5 tasks: LED / Beep / Key / Uart / DHT11\r\n");
    printf(" KEY1 toggles LED, KEY2 toggles BEEP, type a char to control\r\n");
    printf(" CMD: 1=LED ON 2=LED OFF 3=BEEP ON 4=BEEP OFF 0=ALL STOP\r\n");
    printf("=========================================\r\n");

    /* startup task: creates the 5 tasks in a critical section, then self-deletes */
    xReturn = xTaskCreate((TaskFunction_t)AppTaskCreate,
                          (const char *)"AppTaskCreate",
                          (uint16_t)512,
                          (void *)NULL,
                          (UBaseType_t)1,
                          (TaskHandle_t *)&AppTaskCreate_Handle);

    if (pdPASS == xReturn)
    {
        vTaskStartScheduler();      /* start scheduler: never returns on success */
    }

    for (;;)
    {
    }
}
