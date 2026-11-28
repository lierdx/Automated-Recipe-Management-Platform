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
/*链路/安全状态:RX ISR 与任务之间共享,M3 上 32 位对齐访问原子,volatile 保证可见性。
 *last_tx_tick 由发送任务写、RX ISR 读(回声抑制);estop 由 EXTI0 ISR 写、任务读*/
volatile uint8_t  estop = 0;         /*急停输入有效(PA0 按下)*/
volatile uint32_t last_rx_tick = 0;  /*最近一次有效非回声帧的节拍*/
volatile uint32_t last_tx_tick = 0;  /*最近一次自发帧发送起始节拍*/
volatile uint8_t  link_up = 0;       /*F4 链路已建立(收到过有效帧且未超时)*/
volatile uint8_t  comm_lost = 0;     /*运行中链路失联(e:2),心跳恢复后自动清除*/
volatile uint8_t  topup_failed = 0;  /*补料超限仍欠差(f:3),收到 o: 命令后清除*/
/*—— v2 多料号协议状态(RX ISR 写、任务读,M3 上 32 位对齐访问原子)——*/
volatile uint8_t  cur_ing = 1;       /*当前料号 1~3,由 n: 帧选择;
                                      *换料时 RX 回调将当前重量记为皮重(showpiweight=weight),
                                      *净重/上报/投料判定天然从 0 起算,无需单独基准*/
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
	/*静置确认状态(任务内私有,ISR 不访问):
	 *到达目标先关泵静置 SETTLE_TIME_MS,稳定后按容差判定完成/补料(测试规范 DISP-004 注)*/
	uint8_t  settling = 0;
	uint32_t settle_t0 = 0;
	uint8_t  topup_cnt = 0;   /*本次配料已补料次数*/
	uint8_t  complete = 0;    /*配料完成,绿灯闪烁直到开始新投料或容器移走*/
  for(;;)
  {
		uint32_t now = HAL_GetTick();
		/*料号切换检测(n: 帧使 cur_ing 变化):新料开始,清零上一料的静置/完成/
		 *补料状态;prev_ing 初值 0 保证首次循环必执行一次状态归零*/
		static uint8_t prev_ing = 0;
		static uint8_t prev_led = 0xFFu;
		int32_t net = (int32_t)weight - (int32_t)showpiweight;
		/*本料累计重量 = 净重(n: 换料即去皮,净重已从本料 0 起算)*/
		int32_t ing = net;
		int32_t tol = (int32_t)(COMPLETE_TOL_G * WEIGHT_SCALE);

		if (cur_ing != prev_ing){
			prev_ing = cur_ing;
			settling = 0; complete = 0; topup_cnt = 0; topup_failed = 0;
		}
		/*料号 LED(PB12=料1,PB13=料2,PB14=料3):投料中对应料号点亮,无 PWM,
		 *仅在状态变化时写 GPIO*/
		{
			uint8_t led_key = ((kg == 1) && (cur_ing >= 1u) && (cur_ing <= 3u))
			                  ? (uint8_t)(1u << (cur_ing - 1u)) : 0u;
			if (led_key != prev_led){
				prev_led = led_key;
				HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14, GPIO_PIN_RESET);
				if (led_key & 1u) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
				if (led_key & 2u) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET);
				if (led_key & 4u) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);
			}
		}

		/*急停(PA0):最高优先级,任何状态立即关输出并保持红灯锁定;
		 *松开后 estop 清除,但 kg 保持 0,须 F4 重新 o:1 才能恢复投料*/
		if(estop){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			kg = 0; settling = 0; complete = 0; topup_cnt = 0;
			osDelay(1);
			continue;
		}
		/*HX711 故障:关输出,蓝灯;故障恢复后自动回到正常状态机*/
		if(HX711_FaultActive()){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			kg = 0; settling = 0; complete = 0;
			osDelay(1);
			continue;
		}
		/*链路超时:F4 心跳丢失→退出链路状态;运行中失联立即安全停机(comm_lost→e:2)*/
		if(link_up && ((now - last_rx_tick) >= F4_LINK_TIMEOUT_MS)){
			link_up = 0;
			if(kg){ kg = 0; comm_lost = 1; settling = 0; complete = 0; }
		}

		if(ing < 0){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 1000);

			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			kg = 0; settling = 0; complete = 0;
		}else if(ing > maxweight + tol){
			/*超差超重:红灯(容差内的过冲不算,由静置确认判定)*/
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);

			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			kg = 0; settling = 0; complete = 0;
		}else if(kg){
			/*投料中:到达目标立即关泵进入静置,不再依赖单个瞬时值判完成*/
			complete = 0;
			if(ing >= maxweight){
				__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
				kg = 0; settling = 1; settle_t0 = now;
			}else if(maxweight - ing < sloweight){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 500);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);

			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 900);
			}else{
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);

			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 1000);
			}
		}else if(settling){
			/*静置确认:输出保持关闭,SETTLE_TIME_MS 后按容差判定*/
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 500);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			if((now - settle_t0) >= SETTLE_TIME_MS){
				settling = 0;
				if(ing >= maxweight - tol){
					/*稳定后达标(含容差内欠差):完成*/
					complete = 1; topup_cnt = 0; light = 1000;
				}else if(++topup_cnt > TOPUP_MAX){
					/*多次补料仍欠差:置欠差故障,红灯锁定,等 F4 重新下发 o: 命令清除*/
					topup_failed = 1;
					__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 1000);
					__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
					__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
				}else{
					kg = 1; /*重新进入慢速补料*/
				}
			}
		}else if(topup_failed){
			/*欠差故障锁定:红灯,直到收到 F4 的 o: 命令(操作员确认)*/
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
		}else if(complete){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			if(ing < maxweight - tol){
				/*容器移走:退出完成显示回到待机*/
				complete = 0; topup_cnt = 0;
			}else{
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
		}else{
			/*待机(kg=0,未完成,无故障):保持原有显示——接近目标黄/否则白,不输出*/
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			if(maxweight - ing < sloweight){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 500);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
			}else{
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
			}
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
		/*—— w: 重量帧(每 100ms):v2 语义为本料累计重量(n: 换料即去皮,从 0 起算)——*/
		int32_t net = (int32_t)weight - (int32_t)showpiweight;
		if (net < 0) net = 0;             /*本料累计非负(卸料/扰动时钳 0,不伪装负值)*/
		int32_t grams = net / (int32_t)WEIGHT_SCALE;
		/*输出前先判断再钳位:6 字节定长帧最多容纳 "w:9999",
		 *超过 9999g 按 9999 发送,保证格式化后不超缓冲*/
		if (grams > 9999) grams = 9999;
		memset(f1cbdata, 0, sizeof(f1cbdata));
		snprintf(f1cbdata, sizeof(f1cbdata), "w:%d", (int)grams);
		/*记录发送起始时刻:RX 回调据此抑制窗口内到达的自发帧回声(未接 F4 时
		 *PA3 串扰耦合会使 F1 收到自己发的帧;e: 回声尤其危险——会误触发急停
		 *锁存,窗口 ECHO_SUPPRESS_MS 必须覆盖整个发送回波)*/
		last_tx_tick = HAL_GetTick();
		HAL_UART_Transmit(&huart2,(uint8_t*)f1cbdata,6,0xFF);

		/*—— v2 状态回报帧(变化时才发,每类一帧,6 字节 NUL 填充)——
		 * f:<n> 故障码:1=称重异常 2=主控失联 3=欠差锁定(急停走 e: 独立上报)
		 * e:<0/1> 急停状态回报(1=已触发锁存,0=已复位)
		 * k:<0/1> 运行状态回报(与 kg 一致)
		 * r:<i>   当前料号回报(1~3)
		 *初始值 0xFF:首次循环必发一轮,让 F4 上电即知 F1 全部状态*/
		static uint8_t prev_f = 0xFFu, prev_e = 0xFFu, prev_k = 0xFFu, prev_r = 0xFFu;
		uint8_t fault = 0;
		if(HX711_FaultActive()) fault = F1_FAULT_SENSOR;    /*1*/
		else if(comm_lost)      fault = F1_FAULT_LINK;      /*2*/
		else if(topup_failed)   fault = F1_FAULT_UNDERDOSE; /*3*/
		if(fault != prev_f){
			prev_f = fault;
			memset(f1cbdata, 0, sizeof(f1cbdata));
			snprintf(f1cbdata, sizeof(f1cbdata), "f:%u", (unsigned)fault);
			last_tx_tick = HAL_GetTick();
			HAL_UART_Transmit(&huart2,(uint8_t*)f1cbdata,6,0xFF);
		}
		if(estop != prev_e){
			prev_e = estop;
			memset(f1cbdata, 0, sizeof(f1cbdata));
			snprintf(f1cbdata, sizeof(f1cbdata), "e:%u", (unsigned)estop);
			last_tx_tick = HAL_GetTick();
			HAL_UART_Transmit(&huart2,(uint8_t*)f1cbdata,6,0xFF);
		}
		if(kg != prev_k){
			prev_k = kg;
			memset(f1cbdata, 0, sizeof(f1cbdata));
			snprintf(f1cbdata, sizeof(f1cbdata), "k:%u", (unsigned)kg);
			last_tx_tick = HAL_GetTick();
			HAL_UART_Transmit(&huart2,(uint8_t*)f1cbdata,6,0xFF);
		}
		if(cur_ing != prev_r){
			prev_r = cur_ing;
			memset(f1cbdata, 0, sizeof(f1cbdata));
			snprintf(f1cbdata, sizeof(f1cbdata), "r:%u", (unsigned)cur_ing);
			last_tx_tick = HAL_GetTick();
			HAL_UART_Transmit(&huart2,(uint8_t*)f1cbdata,6,0xFF);
		}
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
		/*皮重未就绪(开机皮重未成功获取/传感器尚在恢复):持续重试取皮重,
		 *成功前 Get_Weight 不更新重量(pi_ready 拦截),避免 pi_weight=0 把
		 *0x800000 偏置误算成 ≈27000 的假净重。芯片未就绪时 Read_HX711 的
		 *150ms 超时窗口天然提供等待,无需额外启动延时;
		 *传感器真故障时故障标志照常上报,接入后自动完成去皮并恢复*/
		if(!HX711_TareReady()){
			Get_Tare();
		}else{
			Get_Weight();
		}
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
        uint32_t now = HAL_GetTick();
        uint8_t valid = ((Size >= 3u) && (f4cbdata[1] == ':')) ? 1u : 0u;
        /*回声抑制:未接 F4 时 PA3 悬空,TX 串扰使 F1 收到自己发的"w:净重"帧,
         *导致目标重量跟随净重。自发帧起始 5ms 内到达的帧一律按回声丢弃,
         *不进入解析、不计入链路状态(6字节@115200≈0.52ms,窗口足够覆盖)*/
        if (valid && ((now - last_tx_tick) < ECHO_SUPPRESS_MS))
        {
            /*回声帧:丢弃*/
        }
        else if (valid && (f4cbdata[0] == 'h') && ui_digits_only(&f4cbdata[2]))
        {
            /*"h:"F4 心跳帧(500ms 一帧):仅刷新链路状态,不改变任何控制量*/
            last_rx_tick = now;
            link_up = 1;
            comm_lost = 0;   /*心跳恢复:自动解除链路失联故障(e:0 通知 F4)*/
        }
        else if (valid && link_up && (f4cbdata[0] == 'w') && ui_digits_only(&f4cbdata[2]))
        {
            /*"w:"目标帧单位为克,按 WEIGHT_SCALE 换算为内部计数。
             *链路未建立时一律忽略:无心跳即视为回声/噪声,防止假目标*/
            last_rx_tick = now;
            maxweight = (uint32_t)atoi(&f4cbdata[2]) * WEIGHT_SCALE;
        }
        else if (valid && link_up && (f4cbdata[0] == 's') && ui_digits_only(&f4cbdata[2]))
        {
            /*"s:"慢速阈值帧(F4 当前不发送,保留分支);单位与"w:"一致按克换算*/
            last_rx_tick = now;
            sloweight = (uint32_t)atoi(&f4cbdata[2]) * WEIGHT_SCALE;
        }
        else if (valid && link_up && (f4cbdata[0] == 'o') &&
                 ((f4cbdata[2] == '0') || (f4cbdata[2] == '1')))
        {
            last_rx_tick = now;
            /*急停按下期间 o:1 不生效;o:0 是安全方向总是接受。
             *o: 命令同时解除欠差故障锁定(操作员重新确认)*/
            if ((f4cbdata[2] == '0') || !estop)
            {
                kg = (f4cbdata[2] == '1') ? 1u : 0u;
                topup_failed = 0;
            }
        }
        else if (valid && link_up && (f4cbdata[0] == 'n') && ui_digits_only(&f4cbdata[2]))
        {
            /*"n:"料号选择帧(v2):i=1~3。收到后换料:当前重量记为皮重——
             *净重显示、w: 上报、投料判定全部从本料 0 起算(操作员要求);
             *正在投料则立即停止——选料即切换批次,旧料输出不应延续*/
            last_rx_tick = now;
            uint32_t ing_no = (uint32_t)atoi(&f4cbdata[2]);
            if ((ing_no >= 1u) && (ing_no <= 3u))
            {
                cur_ing = (uint8_t)ing_no;
                showpiweight = weight;   /*换料即去皮:上次料的累计并入皮重*/
                kg = 0;
                topup_failed = 0;
            }
        }
        else if (valid && link_up && (f4cbdata[0] == 'e') && ui_digits_only(&f4cbdata[2]))
        {
            /*"e:"F4 急停命令帧(v2):e:1=UI 急停→立即停机并锁存(estop=1,与 PA0
             *共用同一锁存位);e:0=解除锁存,解除后 kg 保持 0,须重新 o:1 恢复投料*/
            last_rx_tick = now;
            uint32_t cmd = (uint32_t)atoi(&f4cbdata[2]);
            if (cmd == 1u){ estop = 1; kg = 0; }
            else if (cmd == 0u){ estop = 0; }
        }
        /*无效帧/回声:不改变任何状态,直接丢弃*/
        memset(f4cbdata, 0, sizeof(f4cbdata));
        HAL_UARTEx_ReceiveToIdle_IT(&huart2, (uint8_t*)f4cbdata, 6);
    }
}
/*USART2 错误自恢复:HAL 收到 FE/NE/PE/ORE 等线路错误后会终止接收
 *(RxState=READY),若无此回调重新挂接收,一次线路毛刺(如急停按键引起的
 *电气噪声)就会让 F1 永久失聪,表现为"F4 发的所有数据无效"。
 *接收仍在进行时重挂返回 HAL_BUSY,无副作用;已被中止时则恢复接收*/
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART2)
    {
        __HAL_UART_CLEAR_PEFLAG(huart);
        __HAL_UART_CLEAR_FEFLAG(huart);
        __HAL_UART_CLEAR_NEFLAG(huart);
        __HAL_UART_CLEAR_OREFLAG(huart);
        memset(f4cbdata, 0, sizeof(f4cbdata));
        (void)HAL_UARTEx_ReceiveToIdle_IT(&huart2, (uint8_t*)f4cbdata, 6);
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
        /*PA0 锁存式急停(依测试规范 DISP-007):
         *按下(下降沿)→ 翻转急停锁存:锁存期间 estop=1,立即停机、红灯常亮、o:1 无效;
         *再按一次 → estop=0 解除锁定,kg 保持 0,须 F4 重新 o:1 才恢复投料。
         *双沿触发下仅在按下沿(读到低电平)翻转,松开沿忽略;50ms 软消抖*/
        uint32_t now = HAL_GetTick();
        if((now - last_tick_pa0) >= 50u){
            last_tick_pa0 = now;
            if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET){
                estop = !estop;
                if(estop) kg = 0;
            }
        }
    }
}

/* USER CODE END Application */

