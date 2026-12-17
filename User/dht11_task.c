#include "app.config.h"
#include "bsp_dht11.h"
#include <stdio.h>

/* DHT11 task: reads temperature/humidity every 2s and prints via printf.
 * Pacing uses the FreeRTOS tick; only the 1-wire bus timing uses the DWT counter. */
void DHT11_Task(void *arg)
{
    uint8_t d[5];
    uint8_t ok;
    (void)arg;

    vTaskDelay(pdMS_TO_TICKS(2000));         /* power-on settle, tick based */

    for (;;)
    {
        /* protect the microsecond bit-banging from task preemption */
        taskENTER_CRITICAL();
        ok = DHT11_ReadByte(d);
        taskEXIT_CRITICAL();

        xSemaphoreTake(g_print_mutex, portMAX_DELAY);
        if (ok == 0)
        {
            printf("[CLASSROOM] DHT11 ERROR (check wiring / pull-up)\r\n");
        }
        else
        {
            printf("[CLASSROOM] TEMP: ");
            if ((d[3] & 0x80) != 0) { printf("-"); }   /* bit7 = negative */
            printf("%d.0 C   HUMI: %d.0 %%RH\r\n", (int)d[2], (int)d[0]);
        }
        xSemaphoreGive(g_print_mutex);

        vTaskDelay(pdMS_TO_TICKS(2000));      /* every 2s, tick based */
    }
}
