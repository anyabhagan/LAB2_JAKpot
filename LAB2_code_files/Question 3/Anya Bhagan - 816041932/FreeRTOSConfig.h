#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#define configCPU_CLOCK_HZ                       8000000UL
#define configTICK_RATE_HZ                       1000U

#define configUSE_PREEMPTION                     0
#define configUSE_TIME_SLICING                   0
#define configUSE_PORT_OPTIMISED_TASK_SELECTION  0
#define configUSE_TICKLESS_IDLE                  0
#define configMAX_PRIORITIES                     4
#define configMINIMAL_STACK_SIZE                 128
#define configMAX_TASK_NAME_LEN                  16
#define configUSE_16_BIT_TICKS                   0

#define configUSE_MUTEXES                        1
#define configSUPPORT_STATIC_ALLOCATION          1
#define configKERNEL_PROVIDED_STATIC_MEMORY      1
#define configSUPPORT_DYNAMIC_ALLOCATION         1
#define configTOTAL_HEAP_SIZE                    (8U * 1024U)
#define configAPPLICATION_ALLOCATED_HEAP         0
#define configSTACK_ALLOCATION_FROM_SEPARATE_HEAP 0

#define configUSE_IDLE_HOOK                      0
#define configUSE_TICK_HOOK                      0
#define configUSE_TIMERS                         0
#define configUSE_CO_ROUTINES                    0
#define configENABLE_MPU                         0

#define INCLUDE_vTaskDelay                       1
#define INCLUDE_vTaskSuspend                     1

#define vPortSVCHandler                          SVC_Handler
#define xPortPendSVHandler                       PendSV_Handler
#define xPortSysTickHandler                      SysTick_Handler

#define configASSERT(condition)        \
    do {                               \
        if (!(condition)) {            \
            portDISABLE_INTERRUPTS();  \
            for (;;) {}               \
        }                              \
    } while (0)

#endif