#include "app.config.h"
#include "bsp_beep.h"

/**
 * @brief  蜂鸣器任务：阻塞等待队列，收到消息才动作（事件驱动）
 * @note   【队列教学点】任务不轮询标志，而是 xQueueReceive 阻塞等待；
 *         没消息时任务在阻塞态、不占 CPU，这是 RTOS 与裸机轮询的本质差别。
 */
void BEEP_Task(void *arg)
{
    BeepMsg_t msg;
    (void)arg;

    BEEP_Init();
    BEEP_Off();

    for (;;)
    {
        /* 阻塞等待消息：无消息时本任务不运行，CPU 完全让给其它任务 */
        if (xQueueReceive(q_beep_queue, &msg, portMAX_DELAY) == pdTRUE)
        {
            if (msg.beep_on != 0)
            {
                BEEP_On();
            }
            else
            {
                BEEP_Off();
            }
        }
    }
}
