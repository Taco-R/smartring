#include "app.config.h"
#include "bsp_led.h"

/* LED task: seven-color cycling, 500ms on / 500ms off per color.
 * Controlled by LedMsg_t from q_led_queue (event driven).
 * Pacing uses the FreeRTOS tick (vTaskDelay); no busy delay. */
void LED_Task(void *arg)
{
    LedMsg_t msg;
    uint8_t running = 0;
    uint8_t lit = 0;
    (void)arg;

    for (;;)
    {
        if (running == 0)
        {
            /* blocked: no CPU used while LED off */
            if (xQueueReceive(q_led_queue, &msg, portMAX_DELAY) == pdTRUE)
            {
                if (msg.led_on != 0)
                {
                    running = 1;
                    lit = 1;
                    g_led_idx = 0;
                    LED_SetRGB(g_rainbow[0][0], g_rainbow[0][1], g_rainbow[0][2]);
                }
            }
        }
        else
        {
            /* while running, still listen for a stop command with 500ms timeout */
            if (xQueueReceive(q_led_queue, &msg, pdMS_TO_TICKS(500)) == pdTRUE)
            {
                if (msg.led_on == 0)
                {
                    running = 0;
                    LED_AllOff();
                    continue;
                }
            }
            else
            {
                /* 500ms tick elapsed -> toggle on/off and advance color */
                if (lit != 0)
                {
                    LED_AllOff();
                    lit = 0;
                }
                else
                {
                    g_led_idx++;
                    if (g_led_idx >= 7) { g_led_idx = 0; }
                    LED_SetRGB(g_rainbow[g_led_idx][0],
                               g_rainbow[g_led_idx][1],
                               g_rainbow[g_led_idx][2]);
                    lit = 1;
                }
            }
        }
    }
}
