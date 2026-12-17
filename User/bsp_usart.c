#include "bsp_usart.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "app.config.h"

/* Queue declared in app.config.c, filled by the RXNE ISR, drained by uart_task */
extern QueueHandle_t q_uart_queue;

/* USART1: 115200 8N1. RXNE ISR pushes each byte into the FreeRTOS queue. */
void USART1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB2PeriphClockCmd(DEBUG_USART_GPIO_CLK | DEBUG_USART_CLK | RCC_APB2Periph_AFIO, ENABLE);

    /* PA9: USART1_TX, alternate-function push-pull */
    GPIO_InitStructure.GPIO_Pin = DEBUG_USART_TX_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DEBUG_USART_TX_PORT, &GPIO_InitStructure);

    /* PA10: USART1_RX, floating input */
    GPIO_InitStructure.GPIO_Pin = DEBUG_USART_RX_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(DEBUG_USART_RX_PORT, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate = DEBUG_USART_BAUDRATE;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(DEBUG_USART1, &USART_InitStructure);

    /* priority 5 = configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY,
       so xQueueSendFromISR() is legal in this ISR */
    NVIC_InitStructure.NVIC_IRQChannel = DEBUG_USART_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    USART_ITConfig(DEBUG_USART1, USART_IT_RXNE, ENABLE);
    USART_Cmd(DEBUG_USART1, ENABLE);
}

void USART1_SendByte(char ch)
{
    while (USART_GetFlagStatus(DEBUG_USART1, USART_FLAG_TXE) == RESET)
    {
    }
    USART_SendData(DEBUG_USART1, (uint16_t)(uint8_t)ch);
}

void USART1_SendString(const char *str)
{
    while (*str != '\0')
    {
        USART1_SendByte(*str++);
    }
}

/* printf() retarget: send every character to USART1 */
int fputc(int ch, FILE *f)
{
    (void)f;

    USART1_SendByte((char)ch);
    return ch;
}

/* USART1 RXNE interrupt: push byte to queue (no blocking in ISR) */
void USART1_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    uint8_t c;

    if (USART_GetITStatus(DEBUG_USART1, USART_IT_RXNE) != RESET)
    {
        c = (uint8_t)USART_ReceiveData(DEBUG_USART1);
        xQueueSendFromISR(q_uart_queue, &c, &xHigherPriorityTaskWoken);
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}
