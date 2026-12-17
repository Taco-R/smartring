/*=============================================================================
 * FreeRTOSConfig.h  -  STM32F103 (Cortex-M3, 72MHz) configuration
 * Board: Fire ZhinanZhe (STM32F103VET6 / ZE in Keil project)
 *===========================================================================*/
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include "stm32f10x.h"     /* for SystemCoreClock / uint32_t */

/* ---------- Hardware ---------- */
#define configCPU_CLOCK_HZ              ( 72000000UL )
#define configTICK_RATE_HZ              ( 1000UL )

/* ---------- Kernel behaviour ---------- */
#define configUSE_PREEMPTION            1
#define configUSE_IDLE_HOOK             0
#define configUSE_TICK_HOOK             0
#define configUSE_TIME_SLICING          1
#define configMAX_PRIORITIES            ( 5 )
#define configMINIMAL_STACK_SIZE        ( ( unsigned short ) 128 )
#define configMAX_TASK_NAME_LEN         ( 16 )
#define configUSE_16_BIT_TICKS          0
#define configIDLE_SHOULD_YIELD         1

/* ---------- Kernel features ---------- */
#define configUSE_MUTEXES               1
#define configUSE_RECURSIVE_MUTEXES     1
#define configUSE_COUNTING_SEMAPHORES   1
#define configUSE_ALTERNATIVE_API       0
#define configQUEUE_REGISTRY_SIZE       8
#define configUSE_QUEUE_SETS            0
#define configUSE_TASK_NOTIFICATIONS    1
#define configTASK_NOTIFICATION_ARRAY_ENTRIES 1
#define configUSE_TRACE_FACILITY        0
#define configUSE_STATS_FORMATTING_FUNCTIONS 0

/* ---------- Software timers (not used) ---------- */
#define configUSE_TIMERS                0
#define configTIMER_TASK_PRIORITY       ( configMAX_PRIORITIES - 1 )
#define configTIMER_QUEUE_LENGTH        5
#define configTIMER_TASK_STACK_DEPTH    configMINIMAL_STACK_SIZE

/* ---------- Memory ---------- */
#define configTOTAL_HEAP_SIZE           ( ( size_t ) ( 12 * 1024 ) )
#define configHEAP_CLEAR_DATA_ON_ZERO_INIT 0
#define configUSE_NEWLIB_REENTRANT      0

/* ---------- Co-routines (not used) ---------- */
#define configUSE_CO_ROUTINES           0
#define configMAX_CO_ROUTINE_PRIORITIES 2

/* ---------- Interrupt priorities (Cortex-M3: 4 bits, 0=highest) ---------- */
#define configPRIO_BITS                 4
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY      15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5
#define configKERNEL_INTERRUPT_PRIORITY  ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )
#define configMAX_SYSCALL_INTERRUPT_PRIORITY ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )

/* ---------- Assert ---------- */
#define configASSERT( x )    if ( ( x ) == 0 ) { taskDISABLE_INTERRUPTS(); for ( ;; ); }

/* ---------- Map FreeRTOS handlers to CMSIS vector names ---------- */
/* stm32f10x_it.c must NOT define these three handlers. */
#define vPortSVCHandler        SVC_Handler
#define xPortPendSVHandler     PendSV_Handler
#define xPortSysTickHandler    SysTick_Handler

/* ---------- Optional API includes ---------- */
#define INCLUDE_vTaskDelete              1
#define INCLUDE_vTaskDelay               1
#define INCLUDE_vTaskDelayUntil          1
#define INCLUDE_xTaskGetSchedulerState   1
#define INCLUDE_xTaskGetCurrentTaskHandle 1
#define INCLUDE_vTaskSuspend             1
#define INCLUDE_xQueueGenericSend        1

#endif /* FREERTOS_CONFIG_H */
