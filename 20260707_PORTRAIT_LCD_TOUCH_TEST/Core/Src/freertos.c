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
#include <stdio.h>
#include <stdlib.h>
char f1cbdata[7] = {0};
char senddata[7] = {0};
char showdata[10] = {0};
extern char kg;
extern char numkg;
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
/* Definitions for connetF1 */
osThreadId_t connetF1Handle;
const osThreadAttr_t connetF1_attributes = {
  .name = "connetF1",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for RefreshScreen */
osThreadId_t RefreshScreenHandle;
const osThreadAttr_t RefreshScreen_attributes = {
  .name = "RefreshScreen",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
static lv_obj_t *g_touch_label;
static lv_obj_t *g_status_label;

static void test_touch_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_indev_t *indev = lv_indev_get_act();
    lv_point_t p;
    char text[48];

    if (indev == NULL) return;

    lv_indev_get_point(indev, &p);
    snprintf(text, sizeof(text), "Touch X:%d Y:%d", (int)p.x, (int)p.y);
    lv_label_set_text(g_touch_label, text);

    if (code == LV_EVENT_PRESSED) {
        lv_label_set_text(g_status_label, "PRESS");
    }
    else if (code == LV_EVENT_RELEASED) {
        lv_label_set_text(g_status_label, "RELEASE");
    }
}

//static void LVGL_Create_PortTestUI(void)
//{
//    lv_obj_t *scr = lv_scr_act();
//    lv_obj_t *title;
//    lv_obj_t *touch_area;
//    lv_obj_t *hint;

//    lv_obj_set_style_bg_color(scr, lv_color_hex(0x102030), 0);
//    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);

//    title = lv_label_create(scr);
//    lv_label_set_text(title, "ILI9341 240x320\nLVGL DISPLAY TEST");
//    lv_obj_set_style_text_color(title, lv_color_white(), 0);
//    lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, 0);
//    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);

//    g_status_label = lv_label_create(scr);
//    lv_label_set_text(g_status_label, "Touch: waiting");
//    lv_obj_set_style_text_color(g_status_label, lv_palette_main(LV_PALETTE_GREEN), 0);
//    lv_obj_align(g_status_label, LV_ALIGN_TOP_MID, 0, 80);

//    g_touch_label = lv_label_create(scr);
//    lv_label_set_text(g_touch_label, "Touch X:--- Y:---");
//    lv_obj_set_style_text_color(g_touch_label, lv_color_white(), 0);
//    lv_obj_align(g_touch_label, LV_ALIGN_TOP_MID, 0, 110);

//    touch_area = lv_obj_create(scr);
//    lv_obj_set_size(touch_area, 200, 120);
//    lv_obj_align(touch_area, LV_ALIGN_CENTER, 0, 35);
//    lv_obj_set_style_bg_color(touch_area, lv_palette_main(LV_PALETTE_BLUE), 0);
//    lv_obj_set_style_bg_opa(touch_area, LV_OPA_60, 0);
//    lv_obj_add_event_cb(touch_area, test_touch_event_cb, LV_EVENT_PRESSED, NULL);
//    lv_obj_add_event_cb(touch_area, test_touch_event_cb, LV_EVENT_PRESSING, NULL);
//    lv_obj_add_event_cb(touch_area, test_touch_event_cb, LV_EVENT_RELEASED, NULL);

//    hint = lv_label_create(touch_area);
//    lv_label_set_text(hint, "TOUCH HERE");
//    lv_obj_center(hint);

//    hint = lv_label_create(scr);
//    lv_label_set_text(hint, "Portrait mode: 240 x 320");
//    lv_obj_set_style_text_color(hint, lv_color_hex(0xB0B0B0), 0);
//    lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -20);
//}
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

  /* Infinite loop */
	
	HAL_UART_Receive_IT(&huart3, (uint8_t*)f1cbdata, 6);
	char kgsub = 0;
  for(;;)
  {
		if(numkg){
			uint32_t data = atoi(lv_textarea_get_text(uic_weightmnum));
			if(data <= 9999){
				memset(senddata,0,7);
				sprintf(senddata,"w:%d",data);
				HAL_UART_Transmit(&huart3, (const uint8_t *)senddata, 6, 100);
			}
			numkg = 0;
		}				
		if(kgsub != kg){
			memset(senddata,0,7);
			sprintf(senddata,"o:%d",kg);
			HAL_UART_Transmit(&huart3, (const uint8_t *)senddata, 6, 100);	
			kgsub = kg;
		}
		osDelay(1);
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

  uint32_t print_count = 0;
	
  xLastWakeTime = xTaskGetTickCount();
  for(;;)
  {
    lv_tick_inc(5);
    lv_timer_handler();
    print_count++;
        if(print_count >= 50)
        {
            print_count = 0;
            printf(
                "[TASK TOUCH] pressed=%u X=%u Y=%u\r\n",
                (unsigned)g_touch_pressed,
                (unsigned)g_touch_x,
                (unsigned)g_touch_y
            );
        }
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(5));
  }
  /* USER CODE END RefreshScreenTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if(huart->Instance == USART3) {
			if(f1cbdata[0] == 'w'){
				sprintf(showdata,"%sg",(char*)f1cbdata+2);
				lv_label_set_text(uic_weightrnum, showdata);
			}
			printf("%s\n",f1cbdata);
			HAL_UART_Receive_IT(&huart3, (uint8_t*)f1cbdata, 6);
    }
}

/* USER CODE END Application */

