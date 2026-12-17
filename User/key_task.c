#include "app.config.h"
#include "bsp_exti.h"

/* KEY task: handles K1/K2 events sent from EXTI ISRs.
 * K1: short press cycles commands 1->2->3->4->0
 * K2: emergency all stop (command 0)
 * Debounce uses the FreeRTOS tick (vTaskDelay), no busy delay. */
void KEY_Task(void *arg)
{
    uint8_t key;
    uint8_t seq = 0;
    const uint8_t cmds[5] = { '1', '2', '3', '4', '0' };
    (void)arg;

    for (;;)
    {
        if (xQueueReceive(q_key_queue, &key, portMAX_DELAY) == pdTRUE)
        {
            vTaskDelay(pdMS_TO_TICKS(20));          /* debounce via tick */

            if (key == 1U)
            {
                if (GPIO_ReadInputDataBit(KEY1_PORT, KEY1_PIN) == Bit_RESET)  /* still pressed */
                {
                    App_ExecuteCmd(cmds[seq]);
                    seq++;
                    if (seq >= 5) { seq = 0; }
                    while (GPIO_ReadInputDataBit(KEY1_PORT, KEY1_PIN) == Bit_RESET)
                    {
                        vTaskDelay(pdMS_TO_TICKS(10));   /* wait release, tick based */
                    }
                }
                EXTI->IMR |= KEY1_INT_EXTI_LINE;       /* re-enable EXTI0 */
            }
            else
            {
                if (GPIO_ReadInputDataBit(KEY2_PORT, KEY2_PIN) == Bit_RESET)
                {
                    App_ExecuteCmd('0');               /* K2: all stop */
                }
                EXTI->IMR |= KEY2_INT_EXTI_LINE;       /* re-enable EXTI13 */
            }
        }
    }
}
