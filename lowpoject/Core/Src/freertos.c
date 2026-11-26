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
#include "tim.h"
#include <stdio.h>
#include <stdlib.h>
#include "ssd1306.h"
#include "usart.h"
#include "HX711.h"
//#define addata  50 //1~100
//#define rmix  600  //0~1000
//#define gmix	1000
//#define bmix  1000
//#define rmin  100
//#define gmin	100
//#define bmin  100
//#define sbd  100 //ms
//#define qjtimes 10
extern uint32_t	weight;		      			//����ֵ
extern uint32_t	pi_weight;		        //Ƥ��
uint32_t showpiweight = 0;
uint32_t maxweight = 5000;
uint32_t sloweight = 1000;
volatile uint8_t exit14 = 0;
volatile uint8_t qupi = 0;
volatile uint8_t kg = 0;
char f1cbdata[7] = {0};
char f4cbdata[7] = {0};
uint32_t waterpower = 0;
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
/* Definitions for RGBLEDTask */
osThreadId_t RGBLEDTaskHandle;
const osThreadAttr_t RGBLEDTask_attributes = {
  .name = "RGBLEDTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for OLEDTask */
osThreadId_t OLEDTaskHandle;
const osThreadAttr_t OLEDTask_attributes = {
  .name = "OLEDTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for connectF4 */
osThreadId_t connectF4Handle;
const osThreadAttr_t connectF4_attributes = {
  .name = "connectF4",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for HX711weightTask */
osThreadId_t HX711weightTaskHandle;
const osThreadAttr_t HX711weightTask_attributes = {
  .name = "HX711weightTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void RGBLEDStartTask(void *argument);
void OLEDStartTask(void *argument);
void connectF4Task0(void *argument);
void HX711weightStartTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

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
  /* creation of RGBLEDTask */
  RGBLEDTaskHandle = osThreadNew(RGBLEDStartTask, NULL, &RGBLEDTask_attributes);

  /* creation of OLEDTask */
  OLEDTaskHandle = osThreadNew(OLEDStartTask, NULL, &OLEDTask_attributes);

  /* creation of connectF4 */
  connectF4Handle = osThreadNew(connectF4Task0, NULL, &connectF4_attributes);

  /* creation of HX711weightTask */
  HX711weightTaskHandle = osThreadNew(HX711weightStartTask, NULL, &HX711weightTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_RGBLEDStartTask */
/**
  * @brief  Function implementing the RGBLEDTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_RGBLEDStartTask */
void RGBLEDStartTask(void *argument)
{
  /* USER CODE BEGIN RGBLEDStartTask */
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
//  int r = 0;
//  int g = 1000;
//  int b = 500;
//	int foler = 0;
//	uint8_t rr;
//	uint8_t gg;
//	uint8_t bb;
//	srand(HAL_GetTick());
  /* Infinite loop */

	uint32_t light = 1000;
  for(;;)
  {
		if(!kg)__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
		if(weight<showpiweight){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 1000);
			
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			kg = 0;
		}else if(weight-showpiweight > maxweight){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
			
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			kg = 0;
		}else if(weight-showpiweight < maxweight){
			if(maxweight - weight+showpiweight < sloweight){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 500);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
				
			if(kg)__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 900);
			}else{
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
				
			if(kg)__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 1000);
			}
		}else if(weight-showpiweight == maxweight){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			kg = 0;
			if(light>500){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
			}else{
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);				
			}
			if(light-- == 0)light = 1000;
		}
		
//		if(!foler){
//			rr = rand() & 1;
//			gg = rand() & 1;
//			bb = rand() & 1;
//			foler = qjtimes;
//		}
//		if(foler--){
//		if(rr && r < rmix)r+=addata;
//		if(!rr && r > rmin)r-=addata;
//		if(gg && g < gmix)g+=addata;
//		if(!gg && g > gmin)g-=addata;	
//		if(bb && b < bmix)b+=addata;
//		if(!bb &&b > bmin)b-=addata;
//		}
//    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, r);
//    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, g);
//    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, b);
//		printf("%dr=%d %dg=%d %db=%d foler=%d\r\n",rr,r,gg,g,bb,b,foler);
//    osDelay(sbd);
		osDelay(1);
  }
  /* USER CODE END RGBLEDStartTask */
}

/* USER CODE BEGIN Header_OLEDStartTask */
/**
* @brief Function implementing the OLEDTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_OLEDStartTask */
void OLEDStartTask(void *argument)
{
  /* USER CODE BEGIN OLEDStartTask */
	OLED_Init();
//	OLED_ShowString(0, 0,  "hel!!");
//	OLED_ShowNum   (0, 16, 2026);
//	OLED_ShowFloat (0, 32, 3.14159f, 2);
//	OLED_DrawLine  (0, 48, 127, 48);
//	OLED_ShowChar  (0, 48, 95 +' ');

  /* Infinite loop */
  for(;;)
  {	
		OLED_Clear();
		OLED_ShowUi();
		OLED_ShowState(kg);
		OLED_ShowWeightj(weight-showpiweight);
		OLED_ShowWeightm(maxweight);
		OLED_ShowWeightp(showpiweight);
		OLED_Update();
    osDelay(20);
  }
  /* USER CODE END OLEDStartTask */
}

/* USER CODE BEGIN Header_connectF4Task0 */
/**
* @brief Function implementing the connectF4 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_connectF4Task0 */
void connectF4Task0(void *argument)
{
  /* USER CODE BEGIN connectF4Task0 */
  /* Infinite loop */
	HAL_UARTEx_ReceiveToIdle_IT(&huart2, (uint8_t*)f4cbdata, 6);
  for(;;)
  {
		sprintf(f1cbdata,"w:%d",(weight-showpiweight)/100);
		HAL_UART_Transmit(&huart2,(uint8_t*)f1cbdata,6,0xFF);
    osDelay(100);
//		if(kg){
//			if(weight < maxweight)weight++;
//			else if(!HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0))
//				weight = 100;
//		}
  }
  /* USER CODE END connectF4Task0 */
}

/* USER CODE BEGIN Header_HX711weightStartTask */
/**
* @brief Function implementing the HX711weightTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_HX711weightStartTask */
void HX711weightStartTask(void *argument)
{
  /* USER CODE BEGIN HX711weightStartTask */
	Get_Tare();
  /* Infinite loop */
  for(;;)
  {
		Get_Weight();
	//	fanl_Weight();
		if(qupi){
			showpiweight = 0;
			Get_Tare();
			qupi = 0;
		}
		osDelay(1);
	}
  /* USER CODE END HX711weightStartTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size){
    if(huart->Instance == USART2) {
			if(f4cbdata[0] == 'w'){
				f4cbdata[6] = '\0';
				maxweight = atoi(f4cbdata+2)*100;
			}else if(f4cbdata[0] == 's'){
				f4cbdata[6] = '\0';
				sloweight = atoi(f4cbdata+2);
			}else if(f4cbdata[0] == 'o'){
				if(f4cbdata[2] == '0')kg = 0;
				else if(f4cbdata[2] == '1')kg = 1;
			}
			HAL_UARTEx_ReceiveToIdle_IT(&huart2, (uint8_t*)f4cbdata, 6);
    }
}
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin == GPIO_PIN_14){
		exit14++;
		if(exit14 == 1)qupi = 1;
		if(exit14 == 2){
			showpiweight = weight;
			exit14 = 0;
		}
	}
	if(GPIO_Pin == GPIO_PIN_0){
		kg = !kg;
		}
}

/* USER CODE END Application */

