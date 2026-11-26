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
#include <string.h>
#include "ssd1306.h"
#include "usart.h"
#include "i2c.h"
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
extern uint32_t	weight;		      			//重量值(仅 HX711 任务写入,其余任务读取)
extern uint32_t	pi_weight;		        //皮重
/* 阈值/目标值均使用内部计数单位(10^-WEIGHT_DECIMALS g):
 * 默认目标 50g、慢速阈值 10g(与原 5000/1000 * 0.01g 一致)。
 * 以下变量会被 UART 接收回调/EXTI 中断写入、任务读取,
 * M3 上 32 位对齐访问本身原子,volatile 用于保证跨中断可见性 */
volatile uint32_t showpiweight = 0;
volatile uint32_t maxweight = 50u * WEIGHT_SCALE;
volatile uint32_t sloweight = 10u * WEIGHT_SCALE;
volatile uint8_t exit14 = 0;
volatile uint8_t qupi = 0;
volatile uint8_t kg = 0;
char f1cbdata[7] = {0};   /*6 字节定长帧"w:9999"/"w:-999"最长 6 字符+NUL=7;
                           *grams 输出前钳位到 [-999,9999],格式化不会越界*/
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
  /* 任务创建失败(如 FreeRTOS 堆不足)时显式失败,避免部分功能静默缺失 */
  if ((RGBLEDTaskHandle == NULL) || (OLEDTaskHandle == NULL) ||
      (connectF4Handle == NULL) || (HX711weightTaskHandle == NULL))
  {
    Error_Handler();
  }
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
		/*I2C 异常(如 OLED 未接/总线故障)时退避重试,避免长时间占用 I2C 总线
		 *和 CPU(阻塞式 HAL 发送是忙等,会饿死同优先级的称重任务)。
		 *显示内容与布局不变,仅降低无显示设备时的无效刷新频率。*/
		if (OLED_LastTransferFailed())
			osDelay(500);
    osDelay(100);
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
		/*净重必须先做有符号差再除:原 (weight-showpiweight)/100 为无符号运算,
		 *去皮后卸载(weight<showpiweight)时下溢成极大值,既污染 F4 显示又使
		 *"w:%d"超出 f1cbdata 缓冲区导致内存越界。帧格式(6 字节"w:"帧)不变,
		 *内部计数按 WEIGHT_SCALE 换算为整数克(协议单位=g)。*/
		int32_t net = (int32_t)weight - (int32_t)showpiweight;
		int32_t grams = net / (int32_t)WEIGHT_SCALE;
		/*输出前先判断再钳位:6 字节定长帧最多容纳 "w:9999"/"w:-999",
		 *超过 9999g 按 9999 发送,负数最多 -999,保证格式化后不超缓冲*/
		if (grams > 9999) grams = 9999;
		else if (grams < -999) grams = -999;
		snprintf(f1cbdata, sizeof(f1cbdata), "w:%d", (int)grams);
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
		/*HX711 失联(连续超时)时立即停止给料输出,防止无称重反馈下持续出料。
		 *依据《测试文档规范》WEIGHT-005/异常恢复测试条目;故障期间重量保持
		 *最后一次有效值,不伪装成新数据。*/
		if(HX711_FaultActive() && kg)
			kg = 0;
		osDelay(1);
	}
  /* USER CODE END HX711weightStartTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
/*校验帧净荷是否全为数字且至少一位:F4 端按 6 字节 NUL 填充发送
 *"w:<grams>"/"o:x",截断帧/非法字符帧不得改变设备状态(测试规范 UART-103/104)*/
static uint8_t ui_digits_only(const char *s)
{
    uint8_t n = 0;
    while (*s != '\0')
    {
        if ((*s < '0') || (*s > '9')) return 0;
        n++;
        s++;
    }
    return (n > 0) ? 1u : 0u;
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size){
    if(huart->Instance == USART2) {
        /*Receive-to-idle:Size 为本次实际收到的字节数(最多 6)。
         *只在有效长度内解析并补 NUL,清除残留字节后重新挂接收。*/
        if (Size > 6u) Size = 6u;
        f4cbdata[Size] = '\0';
        uint8_t valid = ((Size >= 3u) && (f4cbdata[1] == ':')) ? 1u : 0u;
        if (valid && (f4cbdata[0] == 'w') && ui_digits_only(&f4cbdata[2]))
        {
            /*"w:"目标帧单位为克,按 WEIGHT_SCALE 换算为内部计数*/
            maxweight = (uint32_t)atoi(&f4cbdata[2]) * WEIGHT_SCALE;
        }
        else if (valid && (f4cbdata[0] == 's') && ui_digits_only(&f4cbdata[2]))
        {
            /*"s:"慢速阈值帧(F4 当前不发送,保留分支);单位与"w:"一致按克换算*/
            sloweight = (uint32_t)atoi(&f4cbdata[2]) * WEIGHT_SCALE;
        }
        else if (valid && (f4cbdata[0] == 'o') &&
                 ((f4cbdata[2] == '0') || (f4cbdata[2] == '1')))
        {
            kg = (f4cbdata[2] == '1') ? 1u : 0u;
        }
        /*无效帧:不改变任何状态,直接丢弃*/
        memset(f4cbdata, 0, sizeof(f4cbdata));
        HAL_UARTEx_ReceiveToIdle_IT(&huart2, (uint8_t*)f4cbdata, 6);
    }
}
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    /*机械按键无硬件消抖:用系统节拍做 50ms 软消抖(中断内仅做时间比较,
     *无阻塞调用)。消抖不影响正常单次按压,只滤除 <50ms 的抖动沿。*/
    static uint32_t last_tick_pa0 = 0;
    static uint32_t last_tick_pc14 = 0;
    if(GPIO_Pin == GPIO_PIN_14){
        uint32_t now = HAL_GetTick();
        if((now - last_tick_pc14) >= 50u){
            last_tick_pc14 = now;
            exit14++;
            if(exit14 == 1)qupi = 1;
            if(exit14 == 2){
                showpiweight = weight;
                exit14 = 0;
            }
        }
    }
    if(GPIO_Pin == GPIO_PIN_0){
        uint32_t now = HAL_GetTick();
        if((now - last_tick_pa0) >= 50u){
            last_tick_pa0 = now;
            kg = !kg;
        }
    }
}

/* USER CODE END Application */

