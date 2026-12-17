#ifndef __APP_CONFIG_H
#define __APP_CONFIG_H

#include "stm32f10x.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

/* ---- Message types (event driven, see Fire Task09 style) ---- */
typedef struct
{
    uint8_t beep_on;        /* 1 = buzzer on, 0 = off */
} BeepMsg_t;

typedef struct
{
    uint8_t led_on;         /* 1 = start/stop cycling, 0 = all off */
} LedMsg_t;

/* ---- Shared RTOS objects (defined in app.config.c) ---- */
extern QueueHandle_t q_uart_queue;      /* bytes from USART1 ISR */
extern QueueHandle_t q_key_queue;       /* key id: 1=K1, 2=K2 */
extern QueueHandle_t q_beep_queue;      /* BeepMsg_t, from command dispatch */
extern QueueHandle_t q_led_queue;       /* LedMsg_t,  from command dispatch */
extern SemaphoreHandle_t g_print_mutex; /* serializes printf() */

/* ---- Shared state ---- */
extern volatile uint8_t g_led_idx;      /* current color index */

/* seven-color table (R,G,B), common-anode */
extern const uint8_t g_rainbow[7][3];

/* task handles */
extern TaskHandle_t AppTaskCreate_Handle;

/* command dispatch: USART1/KEY tasks -> device queues */
void App_ExecuteCmd(uint8_t c);

/* startup task: creates all tasks in a critical section then deletes itself */
void AppTaskCreate(void *arg);

/* individual task entry points */
void LED_Task(void *arg);
void BEEP_Task(void *arg);
void KEY_Task(void *arg);
void UART_Task(void *arg);
void DHT11_Task(void *arg);

#endif /* __APP_CONFIG_H */
