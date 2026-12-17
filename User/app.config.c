#include "app.config.h"
#include "bsp_usart.h"
#include "bsp_led.h"
#include "bsp_beep.h"

/* Shared RTOS objects */
QueueHandle_t q_uart_queue;
QueueHandle_t q_key_queue;
QueueHandle_t q_beep_queue;
QueueHandle_t q_led_queue;
SemaphoreHandle_t g_print_mutex;

/* Shared state */
volatile uint8_t g_led_idx = 0;

/* task handle */
TaskHandle_t AppTaskCreate_Handle = NULL;

/* seven-color table (R,G,B), common-anode (shared with LED_Task) */
const uint8_t g_rainbow[7][3] =
{
    { 255,   0,   0 },   /* Red */
    { 255, 128,   0 },   /* Orange */
    { 255, 255,   0 },   /* Yellow */
    {   0, 255,   0 },   /* Green */
    {   0, 255, 255 },   /* Cyan */
    {   0,   0, 255 },   /* Blue */
    { 128,   0, 255 }    /* Purple */
};

/* Command mapping (event driven -> queues, no global polling):
 * '1' LED on / '2' LED off / '3' buzzer on / '4' buzzer off / '0' all stop */
void App_ExecuteCmd(uint8_t c)
{
    BeepMsg_t beep_msg;
    LedMsg_t led_msg;

    xSemaphoreTake(g_print_mutex, portMAX_DELAY);

    switch (c)
    {
        case '1':
            led_msg.led_on = 1;
            xQueueSend(q_led_queue, &led_msg, 0);
            printf("CMD 1: RGB LED ON\r\n");
            break;
        case '2':
            led_msg.led_on = 0;
            xQueueSend(q_led_queue, &led_msg, 0);
            printf("CMD 2: RGB LED OFF\r\n");
            break;
        case '3':
            beep_msg.beep_on = 1;
            xQueueSend(q_beep_queue, &beep_msg, 0);
            printf("CMD 3: BEEP ON\r\n");
            break;
        case '4':
            beep_msg.beep_on = 0;
            xQueueSend(q_beep_queue, &beep_msg, 0);
            printf("CMD 4: BEEP OFF\r\n");
            break;
        case '0':
            led_msg.led_on = 0;
            xQueueSend(q_led_queue, &led_msg, 0);
            beep_msg.beep_on = 0;
            xQueueSend(q_beep_queue, &beep_msg, 0);
            printf("CMD 0: ALL STOP\r\n");
            break;
        default:
            printf("Unknown cmd. Use 1=LED ON 2=LED OFF 3=BEEP ON 4=BEEP OFF 0=ALL STOP\r\n");
            break;
    }

    xSemaphoreGive(g_print_mutex);
}

/* AppTaskCreate: create the five tasks in a critical section, then self-delete */
void AppTaskCreate(void *arg)
{
    (void)arg;

    taskENTER_CRITICAL();
    {
        xTaskCreate(UART_Task,  "UART",  128, NULL, 3, NULL);
        xTaskCreate(KEY_Task,   "KEY",   160, NULL, 3, NULL);
        xTaskCreate(LED_Task,   "LED",   128, NULL, 2, NULL);
        xTaskCreate(BEEP_Task,  "BEEP",  128, NULL, 2, NULL);
        xTaskCreate(DHT11_Task, "DHT11", 256, NULL, 2, NULL);
    }
    taskEXIT_CRITICAL();

    vTaskDelete(AppTaskCreate_Handle);
}
