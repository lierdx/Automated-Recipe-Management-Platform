/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "usart.h"
#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "ui.h"
#include "ui_app.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */

/* Definitions for connetF1 (UART framing / command task) */
osThreadId_t connetF1Handle;
const osThreadAttr_t connetF1_attributes = {
  .name = "connetF1",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Definitions for RefreshScreen (LVGL owner task) */
osThreadId_t RefreshScreenHandle;
const osThreadAttr_t RefreshScreen_attributes = {
  .name = "RefreshScreen",
  .stack_size = 1536 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void connetF1Task(void *argument);
void RefreshScreenTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* Hook prototypes */
void vApplicationIdleHook(void);

/* USER CODE BEGIN 2 */
void vApplicationIdleHook( void )
{
   /* vApplicationIdleHook() will only be called if configUSE_IDLE_HOOK is set
   to 1 in FreeRTOSConfig.h. It will be called on each iteration of the idle
   task. It is essential that code added to this hook function never attempts
   to block in any way (for example, call xQueueReceive() with a block time
   specified, or call vTaskDelay()). If the application makes use of the
   vTaskDelete() API function (as this demo application does) then it is also
   important that vApplicationIdleHook() is permitted to return to its calling
   function, because it is the responsibility of the idle task to clean up
   memory allocated by the kernel to any task that has since been deleted. */
}
/* USER CODE END 2 */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
  /* Create queues/mutex and start USART3 reception before the scheduler so no
   * initial frame is missed. */
  App_Init();
  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */

  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of connetF1 */
  connetF1Handle = osThreadNew(connetF1Task, NULL, &connetF1_attributes);

  /* creation of RefreshScreen */
  RefreshScreenHandle = osThreadNew(RefreshScreenTask, NULL, &RefreshScreen_attributes);

  /* USER CODE BEGIN RTOS_THREADS */

  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_connetF1Task */
/**
  * @brief  Function implementing the connetF1 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_connetF1Task */
void connetF1Task(void *argument)
{
  /* USER CODE BEGIN connetF1Task */
  (void)argument;

  /* Only protocol work here: drain the UART RX ring, parse frames, send
   * queued "w:" / "o:" frames. No LVGL calls from this task. */
  for(;;)
  {
    App_Process();
    osDelay(10);
  }
  /* USER CODE END connetF1Task */
}

/* USER CODE BEGIN Header_RefreshScreenTask */
/**
* @brief Function implementing the RefreshScreen thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_RefreshScreenTask */
void RefreshScreenTask(void *argument)
{
  /* USER CODE BEGIN RefreshScreenTask */
  TickType_t xLastWakeTime;
  uint32_t refresh_div = 0;

  (void)argument;

  xLastWakeTime = xTaskGetTickCount();
  for(;;)
  {
    /* Single LVGL owner: all object creation happens before the scheduler and
     * all updates/deletions happen here, so widget pointers stay valid. */
    lv_tick_inc(5);
    lv_timer_handler();

    if(++refresh_div >= 20U)          /* 20 x 5 ms = 100 ms UI refresh */
    {
      refresh_div = 0U;
      ui_Screen1_refresh();
    }

    vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(5));
  }
  /* USER CODE END RefreshScreenTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
