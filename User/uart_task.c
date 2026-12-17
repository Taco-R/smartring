#include "app.config.h"

/* UART task: drains bytes pushed by the USART1 RXNE ISR and dispatches commands.
 * Serial input: 1=LED ON 2=LED OFF 3=BEEP ON 4=BEEP OFF 0=ALL STOP */
void UART_Task(void *arg)
{
    uint8_t c;
    (void)arg;

    for (;;)
    {
        if (xQueueReceive(q_uart_queue, &c, portMAX_DELAY) == pdTRUE)
        {
            App_ExecuteCmd(c);
        }
    }
}
