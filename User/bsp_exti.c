#include "bsp_exti.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "app.config.h"

extern QueueHandle_t q_key_queue;   /* key id: 1=K1, 2=K2 */

static void EXTI_Key_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(KEY1_GPIO_CLK | KEY2_GPIO_CLK | RCC_APB2Periph_AFIO, ENABLE);

    /* K1 = PA0, internal pull-up, idle high */
    GPIO_InitStructure.GPIO_Pin   = KEY1_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPU;
    GPIO_Init(KEY1_PORT, &GPIO_InitStructure);

    /* K2 = PC13, internal pull-up */
    GPIO_InitStructure.GPIO_Pin   = KEY2_PIN;
    GPIO_Init(KEY2_PORT, &GPIO_InitStructure);
}

static void EXTI_Key_LINE_Init(void)
{
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    /* EXTI0 source = PA0 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0);
    EXTI_InitStructure.EXTI_Line    = KEY1_INT_EXTI_LINE;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* EXTI13 source = PC13 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource13);
    EXTI_InitStructure.EXTI_Line    = KEY2_INT_EXTI_LINE;
    EXTI_Init(&EXTI_InitStructure);

    /* both IRQs at priority 5 so FromISR calls are legal */
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

    NVIC_InitStructure.NVIC_IRQChannel = KEY1_INT_EXTI_IRQ;
    NVIC_Init(&NVIC_InitStructure);
    NVIC_InitStructure.NVIC_IRQChannel = KEY2_INT_EXTI_IRQ;
    NVIC_Init(&NVIC_InitStructure);
}

void EXTI_Key_Init(void)
{
    EXTI_Key_GPIO_Init();
    EXTI_Key_LINE_Init();
}

/* K1 = PA0 = EXTI0 */
void EXTI0_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    uint8_t key = 1U;

    if (EXTI_GetITStatus(KEY1_INT_EXTI_LINE) != RESET)
    {
        EXTI_ClearITPendingBit(KEY1_INT_EXTI_LINE);
        EXTI->IMR &= ~KEY1_INT_EXTI_LINE;     /* disable until KEY task debounces */
        xQueueSendFromISR(q_key_queue, &key, &xHigherPriorityTaskWoken);
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/* K2 = PC13 = EXTI13 (shares EXTI15_10 vector) */
void EXTI15_10_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    uint8_t key = 2U;

    if (EXTI_GetITStatus(KEY2_INT_EXTI_LINE) != RESET)
    {
        EXTI_ClearITPendingBit(KEY2_INT_EXTI_LINE);
        EXTI->IMR &= ~KEY2_INT_EXTI_LINE;
        xQueueSendFromISR(q_key_queue, &key, &xHigherPriorityTaskWoken);
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}
