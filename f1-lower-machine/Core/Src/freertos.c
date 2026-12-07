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
/*净重公式(全工程唯一):net = weight − showpiweight。
 *weight 已含零点追踪修正——追踪直接移动 pi_weight(ADC 域真实零点),
 *漂移经 HX711_DriftD10() 以 d: 帧上报 F4;皮重 showpiweight 只由
 *PC14/n: 改变,与零点彻底分离,不受追踪影响*/
volatile uint32_t maxweight = 50u * WEIGHT_SCALE;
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
volatile uint8_t  tare_tx_req = 1;   /*皮重 t: 立即上报请求(上电首帧/手动去皮/换料/链路恢复置位)*/
volatile uint8_t  drift_tx_req = 0;  /*漂移 d: 上报请求(零点追踪观察窗口结束置位)*/
volatile uint8_t  overshot_latch = 0;/*超差锁存(f:4):实际重量超过 目标+正允差,已停止
                                      *出料,红灯闪烁;仅 n: 换料或 o:1 重新投料清除*/
volatile uint8_t  complete = 0;      /*配料完成标志(RGB 任务写,OLED 任务读):
                                      *静置确认达标后置 1,容器移走/新投料/急停等清 0*/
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
/* ================= v2.1 参数块(Flash 掉电保持) =================
 * F4 通过 p: 帧在线修改控制参数;落差补偿学习值随成功批次更新(参照 DOCX 6.3
 * 二次学习算法)。RAM 副本为唯一生效值;变更后防抖 2s / 每累计 10 个学习样本,
 * 在待机窗口写入 Flash 最后一页。上电校验 magic+版本+CRC,无效回退编译期默认。
 * 页擦除会暂停全部任务约 20~40ms(代码自 Flash 执行),因此只允许在
 * kg=0/未静置/无急停/无故障时落盘——此时泵已停,不会因停顿多出料。*/
typedef struct {
  uint32_t magic;         /*PARAMS_FLASH_MAGIC*/
  uint16_t ver;           /*结构版本*/
  uint16_t size;          /*sizeof(params_blk_t)*/
  uint8_t  ratio;         /*快慢切换点百分比(p:1,DOCX 5.2: 85%~90% 可配置)*/
  uint16_t zt_idle_s;     /*零点追踪空闲门槛秒(p:2)*/
  uint16_t zt_window_s;   /*零点追踪观察窗口秒(p:3)*/
  uint16_t pos_tol[3];    /*每料正允差 g(p:4/5/6)——超过 目标+正允差 = 超差(f:4)*/
  uint16_t neg_tol[3];    /*每料负允差 g(p:7/8/9)——低于 目标-负允差 = 欠差补料*/
  int16_t  est[3];        /*每料落差补偿学习值 g(可为负,钳位 ±EST_CLAMP_G)*/
  uint16_t est_cnt[3];    /*每料已学习样本数*/
  uint32_t crc;           /*CRC32(本结构其余字节)*/
} params_blk_t;

static params_blk_t par;                    /*生效副本(ISR p: 帧写、任务读;8/16 位对齐访问原子)*/
static volatile uint8_t params_dirty = 0;   /*RAM 与 Flash 不一致,待落盘*/
static uint32_t params_dirty_t0 = 0;        /*脏标记置位时刻(防抖基准)*/
static uint16_t est_since_save = 0;         /*距上次落盘新增的学习样本数*/

static void Params_Defaults(void)
{
  memset(&par, 0, sizeof(par));
  par.magic = PARAMS_FLASH_MAGIC;
  par.ver   = 1u;
  par.size  = (uint16_t)sizeof(params_blk_t);
  par.ratio = DEF_SWITCH_RATIO;
  par.zt_idle_s   = DEF_ZT_IDLE_S;
  par.zt_window_s = DEF_ZT_WINDOW_S;
  for (uint32_t i = 0u; i < 3u; i++){
    par.pos_tol[i] = 2u;    /*默认 ±2g,与 v2.0 固定容差行为一致*/
    par.neg_tol[i] = 2u;
  }
}

static uint32_t crc32_calc(const uint8_t *d, uint32_t n)
{
  uint32_t c = 0xFFFFFFFFu;
  while (n-- != 0u){
    c ^= *d++;
    for (uint8_t i = 0u; i < 8u; i++){
      c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
    }
  }
  return c;
}

/*上电加载:Flash 内容 magic/版本/CRC 全部合法才采用,且逐字段钳位防呆,
 *坏值只影响对应字段(回退默认),不会让整个参数块失效*/
static void Params_Load(void)
{
  Params_Defaults();
  const params_blk_t *p = (const params_blk_t *)PARAMS_FLASH_ADDR;
  params_blk_t tmp = *p;
  if ((tmp.magic != PARAMS_FLASH_MAGIC) || (tmp.ver != 1u) || (tmp.size != (uint16_t)sizeof(params_blk_t))){
    return;
  }
  uint32_t crc = tmp.crc;
  tmp.crc = 0u;
  if (crc32_calc((const uint8_t *)&tmp, (uint32_t)sizeof(tmp)) != crc){
    return;
  }
  if ((tmp.ratio >= 50u) && (tmp.ratio <= 95u)) par.ratio = tmp.ratio;
  if ((tmp.zt_idle_s >= 1u) && (tmp.zt_idle_s <= 3600u)) par.zt_idle_s = tmp.zt_idle_s;
  if ((tmp.zt_window_s >= 1u) && (tmp.zt_window_s <= ZT_WINDOW_MAX)) par.zt_window_s = tmp.zt_window_s;
  for (uint32_t i = 0u; i < 3u; i++){
    if (tmp.pos_tol[i] <= 999u) par.pos_tol[i] = tmp.pos_tol[i];
    if (tmp.neg_tol[i] <= 999u) par.neg_tol[i] = tmp.neg_tol[i];
    if ((tmp.est[i] >= -EST_CLAMP_G) && (tmp.est[i] <= EST_CLAMP_G)) par.est[i] = tmp.est[i];
    if (tmp.est_cnt[i] <= 999u) par.est_cnt[i] = tmp.est_cnt[i];
  }
}

/*落盘:擦最后一页并整块回写。返回 1 成功;失败时调用方保留脏标记重试(≤3 次)。
 *中途掉电只会留下 CRC 不完整的页,下次上电自动回退默认值,不会损坏固件区*/
static uint8_t Params_Store(void)
{
  par.crc = 0u;
  par.crc = crc32_calc((const uint8_t *)&par, (uint32_t)sizeof(par));
  uint8_t ok = 1u;
  if (HAL_FLASH_Unlock() != HAL_OK){
    return 0u;
  }
  FLASH_EraseInitTypeDef eb;
  uint32_t erase_err = 0u;
  eb.TypeErase  = FLASH_TYPEERASE_PAGES;
  eb.PageAddress = PARAMS_FLASH_ADDR;
  eb.NbPages    = 1u;
  if (HAL_FLASHEx_Erase(&eb, &erase_err) != HAL_OK){
    ok = 0u;
  } else {
    const uint16_t *src = (const uint16_t *)&par;
    uint32_t hw = ((uint32_t)sizeof(par) + 1u) / 2u;   /*半字编程,向上取整*/
    for (uint32_t i = 0u; (i < hw) && (ok != 0u); i++){
      if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD,
                            PARAMS_FLASH_ADDR + (i * 2u), src[i]) != HAL_OK){
        ok = 0u;
      }
    }
  }
  (void)HAL_FLASH_Lock();
  return ok;
}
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
  Params_Load();   /*上电加载参数块(无效则用编译期默认值)*/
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
	 *到达预关断点先关泵静置 SETTLE_TIME_MS,稳定后按每料允差判定完成/补料/超差*/
	uint8_t  settling = 0;
	uint32_t settle_t0 = 0;
	uint8_t  topup_cnt = 0;   /*本次配料已补料次数*/
	/*complete:配料完成标志已提升为文件级全局(见文件头),OLED 状态文本需要读取*/
	int32_t  close_ing = 0;   /*关泵时刻的本料累计——落差补偿学习基准(DOCX 6.3)*/
	uint8_t  save_fail = 0;   /*参数落盘连续失败计数*/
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
		/*当前料的允差与切换/预关断点(每料独立,F4 可用 p: 帧修改):
		 *切换点 sp      = 目标 × ratio%        (p:1,DOCX 5.2: 85%~90%)
		 *预关断 pre_off = 目标 - est            (落差补偿,est 可为负=延后关泵)
		 *正允差 pos_tol = p:4/5/6(克);负允差 neg_tol = p:7/8/9(克)
		 *est 仅在学满 EST_MIN_SAMPLES 个样本后启用,pre_off 不低于 sp
		 *(est 正值过大时不允许在快速段就关泵,小目标下学习会自动把 est 拉回)*/
		uint8_t mi = ((cur_ing >= 1u) && (cur_ing <= 3u)) ? (uint8_t)(cur_ing - 1u) : 0u;
		int32_t pos_tol = (int32_t)par.pos_tol[mi] * (int32_t)WEIGHT_SCALE;
		int32_t neg_tol = (int32_t)par.neg_tol[mi] * (int32_t)WEIGHT_SCALE;
		int32_t sp      = (int32_t)((uint32_t)maxweight * par.ratio / 100u);
		int32_t est_cnt = 0;
		if (par.est_cnt[mi] >= EST_MIN_SAMPLES){
			est_cnt = (int32_t)par.est[mi] * (int32_t)WEIGHT_SCALE;
		}
		int32_t pre_off = maxweight - est_cnt;
		if (pre_off < sp) pre_off = sp;

		if (cur_ing != prev_ing){
			prev_ing = cur_ing;
			settling = 0; complete = 0; topup_cnt = 0; topup_failed = 0;
		}
		/*参数/学习值落盘:仅在完全待机窗口执行(页擦除会停所有任务 20~40ms,
		 *投料中执行会让泵多出料),且带 2s 防抖;连续失败 3 次放弃本轮*/
		if (params_dirty && (kg == 0) && !settling && !estop && !HX711_FaultActive()
		    && ((now - params_dirty_t0) >= PARAMS_SAVE_DEBOUNCE_MS)){
			if (Params_Store() == 1u){
				params_dirty = 0; save_fail = 0;
			} else if (++save_fail >= 3u){
				save_fail = 0; params_dirty = 0;
			}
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
		}else if(overshot_latch || (ing > maxweight + pos_tol)){
			/*超差:实际重量超过 目标+正允差。立即停止出料并锁存,红灯闪烁
			 *(与完成绿灯闪烁同一写法),直到 F4 发 n: 换料或 o:1 重新投料;
			 *同时以 f:4 上报。允差内的过冲不触发,由静置确认判定*/
			if(!overshot_latch){
				overshot_latch = 1;
			}
			kg = 0; settling = 0; complete = 0; topup_cnt = 0;
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			if(light > 500){
				__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 1000);
				__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
				__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
			}else{
				__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
				__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
				__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
			}
			if(light-- == 0)light = 1000;
		}else if(kg){
			/*投料中:预关断点(目标-est)到达即关泵进入静置,不再依赖单个瞬时值判完成*/
			complete = 0;
			if(ing >= pre_off){
				/*预关断(落差补偿):est 有效时提前(est>0)/延后(est<0)关泵;
				 *记录关泵时刻累计,静置终值-关泵值 = 本次实际落差,完成时学习*/
				__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
				kg = 0; settling = 1; settle_t0 = now; close_ing = ing;
			}else if((topup_cnt > 0) || (ing >= sp)){
				/*慢速段:到达切换点(目标×ratio%)或补料重投(补料恒为慢速)→黄+中速泵*/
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
			/*静置确认:输出保持关闭,SETTLE_TIME_MS 后按每料允差判定*/
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 500);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1000);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			if((now - settle_t0) >= SETTLE_TIME_MS){
				settling = 0;
				if(ing > maxweight + pos_tol){
					/*静置后超差(落差晚到越过正允差):锁存超差,f:4,红灯闪*/
					overshot_latch = 1;
				}else if(ing >= maxweight - neg_tol){
					/*稳定后在允差带内[目标-负允差, 目标+正允差]:完成。
					 *落差学习:over = 终值-关泵值,可为负(关泵偏晚/落料回落);
					 *EWMA α=3/10,离群值(|over|>EST_CLAMP_G)丢弃;
					 *每 EST_SAVE_EVERY 个样本请求一次 Flash 落盘*/
					complete = 1; topup_cnt = 0; light = 1000;
					int32_t over_g = (ing - close_ing) / (int32_t)WEIGHT_SCALE;
					if((over_g <= EST_CLAMP_G) && (over_g >= -EST_CLAMP_G)){
						if(par.est_cnt[mi] < 999u) par.est_cnt[mi]++;
						if(par.est_cnt[mi] == 1u){
							par.est[mi] = (int16_t)over_g;
						}else{
							par.est[mi] = (int16_t)(par.est[mi] +
								((over_g - par.est[mi]) * EST_ALPHA_NUM) / EST_ALPHA_DEN);
						}
						est_since_save++;
						if(est_since_save >= EST_SAVE_EVERY){
							est_since_save = 0;
							params_dirty = 1; params_dirty_t0 = now;
						}
					}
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
			if(ing < maxweight - neg_tol){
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
			/*待机(kg=0,未完成,无故障):接近切换点黄/否则白,不输出*/
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
			if(ing >= sp){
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
		/*状态文本:与 F4 LCD 状态栏一致的措辞(≤3 汉字),优先级对齐
		 *(急停>秤异常>超差>欠差>F4 失联>运行中>完成>待机)。
		 *断链(运行中失联与链路未建立)统一显示"F4失联"*/
		{
			uint8_t ost;
			if (estop)                    ost = OLED_ST_ESTOP;
			else if (HX711_FaultActive()) ost = OLED_ST_SENSOR;
			else if (overshot_latch)      ost = OLED_ST_OVERDOSE;
			else if (topup_failed)        ost = OLED_ST_UNDERDOSE;
			else if (!link_up)            ost = OLED_ST_PEERLOST;
			else if (kg)                  ost = OLED_ST_RUN;
			else if (complete)            ost = OLED_ST_DONE;
			else                          ost = OLED_ST_IDLE;
			OLED_ShowStatus(ost);
		}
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
		 * f:<n> 故障码:1=称重异常 2=主控失联 3=欠差锁定 4=超差锁定(急停走 e: 独立上报)
		 * e:<0/1> 急停状态回报(1=已触发锁存,0=已复位)
		 * k:<0/1> 运行状态回报(与 kg 一致)
		 * r:<i>   当前料号回报(1~3)
		 * y:1     换料就绪握手(complete 且秤面稳定,详见下方 y: 块注释)
		 *初始值 0xFF:首次循环必发一轮,让 F4 上电即知 F1 全部状态*/
		static uint8_t prev_f = 0xFFu, prev_e = 0xFFu, prev_k = 0xFFu, prev_r = 0xFFu;
		uint8_t fault = 0;
		if(HX711_FaultActive()) fault = F1_FAULT_SENSOR;     /*1*/
		else if(comm_lost)      fault = F1_FAULT_LINK;       /*2*/
		else if(overshot_latch) fault = F1_FAULT_OVERDOSE;   /*4*/
		else if(topup_failed)   fault = F1_FAULT_UNDERDOSE;  /*3*/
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

		/*—— v2.1 皮重/漂移回报 t:/d: ——
		 * t:<±g> 皮重(整数克):去皮/换料/链路恢复事件置位 tare_tx_req 立即发;
		 *   皮重只由 PC14/n: 改变,零点追踪不触碰,平时不会变化
		 * d:<±0.1g> 本次开机零点累计移动量(pi_weight − 开机基准):仅每个追踪
		 *   观察窗口判定完成后发一帧(drift_tx_req);追踪未运行时 d: 不变化,
		 *   不随秤面振动或残留料波动;F1 复位后从 0 重新起算
		 * 6 字节帧限制:t 最大 ±9999 克,d 最大 ±999(=±99.9g)*/
		{
			static int32_t  prev_t_g  = 0x7FFFFFFF;   /*哨兵:上电必发一帧*/
			static uint32_t t_last = 0;
			uint32_t now = HAL_GetTick();
			int32_t t_g, d10;

			taskENTER_CRITICAL();   /*weight/showpiweight 跨任务读:成对取快照*/
			t_g = (int32_t)showpiweight / (int32_t)WEIGHT_SCALE;
			d10 = HX711_DriftD10();
			taskEXIT_CRITICAL();
			if(t_g > 9999)  t_g = 9999;
			if(d10 > 999)   d10 = 999;
			if(d10 < -999)  d10 = -999;

			if(tare_tx_req ||
			   ((t_g != prev_t_g) && ((now - t_last) >= 1000u))){
				tare_tx_req = 0;
				prev_t_g = t_g;
				t_last = now;
				memset(f1cbdata, 0, sizeof(f1cbdata));
				snprintf(f1cbdata, sizeof(f1cbdata), "t:%d", (int)t_g);
				last_tx_tick = HAL_GetTick();
				HAL_UART_Transmit(&huart2,(uint8_t*)f1cbdata,6,0xFF);
			}
			/*漂移只在追踪观察窗口判定完成时上报(drift_tx_req 由追踪块置位),
			 *不做净重变化触发——秤面振动/残留料/手碰秤不再产生 d: 帧*/
			if(drift_tx_req){
				drift_tx_req = 0;
				memset(f1cbdata, 0, sizeof(f1cbdata));
				snprintf(f1cbdata, sizeof(f1cbdata), "d:%d", (int)d10);
				last_tx_tick = HAL_GetTick();
				HAL_UART_Transmit(&huart2,(uint8_t*)f1cbdata,6,0xFF);
			}
		}

		/*—— v2.2 换料就绪握手帧 y:1 ——
		 *动机:旧流程 F4 按轮询 w: 重量下发下一料,会在秤面回弹/旧容器未换时
		 *发 n:,皮重抓取时机错误,换料后净重异常(可为负)触发 F1 ing<0 守卫停泵。
		 *改为:F1 在 complete 且秤面稳定(净重波动 ≤1g 持续 ≥1s)时发 y:1,
		 *F4 收到后才下发 n:/o:。complete 后最多等 5s,超时也发(尽力而为);
		 *首帧后每 1s 重发直至新料开始(complete 清零)或 30s 超时,抗丢帧;
		 *F4 端按状态沿去重。旧 F1 固件无此帧,F4 需保留按重量轮询的回退路径*/
		{
			static uint8_t  prev_complete = 0;
			static uint32_t y_t0 = 0;        /*complete 置位时刻*/
			static uint32_t y_last = 0;      /*最近一次 y: 发送时刻(0=未发过)*/
			static int32_t  y_ref = 0;       /*稳定判参考净重*/
			static uint32_t y_ref_t0 = 0;    /*参考净重确立时刻*/
			uint32_t now = HAL_GetTick();
			int32_t ynet = (int32_t)weight - (int32_t)showpiweight;

			if(complete && !prev_complete){          /*上升沿:重置握手状态*/
				y_t0 = now; y_ref = ynet; y_ref_t0 = now; y_last = 0;
			}
			if(((ynet - y_ref) > (int32_t)WEIGHT_SCALE) ||
			   ((y_ref - ynet) > (int32_t)WEIGHT_SCALE)){
				y_ref = ynet; y_ref_t0 = now;        /*波动超 1g:换参考重新计时*/
			}
			prev_complete = complete ? 1u : 0u;

			if(complete && ((now - y_t0) < 30000u)){  /*30s 后放弃,不再重发*/
				uint8_t stable  = ((now - y_ref_t0) >= 1000u);  /*≥1s 波动≤1g*/
				uint8_t timeout = ((now - y_t0)    >= 5000u);   /*最多等 5s*/
				if((stable || timeout) &&
				   ((y_last == 0u) || ((now - y_last) >= 1000u))){
					y_last = now;
					memset(f1cbdata, 0, sizeof(f1cbdata));
					snprintf(f1cbdata, sizeof(f1cbdata), "y:1");
					last_tx_tick = HAL_GetTick();
					HAL_UART_Transmit(&huart2,(uint8_t*)f1cbdata,6,0xFF);
				}
			}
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
		uint32_t now = HAL_GetTick();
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
		/*零点追踪(蠕变/温漂慢补偿,DOCX 5.2):仅在空秤待机时把 ADC 域真实零点
		 *pi_weight 朝消除净残差的方向限速靠拢(每窗口步进 = 0.5g/min × 窗口秒),
		 *weight/净重自动跟随,PC14 后净重立刻干净归 0。防误判四重门:
		 * 1) 未投料(kg=0)且传感器/皮重正常;
		 * 2) 残差门分方向:正方向残差 < ZT_DRIFT_LIMIT_G(2g)——残留料/
		 *    手扶秤永不追踪;负方向空秤(showpiweight=0)放宽到 ZT_NEG_MAX_G——
		 *    载荷不可能为负,负偏差只可能是零点漂移(残差取自不钳位的
		 *    hx711_raw_dev,负漂移不再被钳位藏住);门槛/残差全程 ADC counts,
		 *    1g≈1e7/xishu≈316 counts,收敛精度 1 count≈3.16mg;
		 * 3) 连续空闲 par.zt_idle_s 秒(p:2)后才启动;
		 * 4) 观察窗口 par.zt_window_s 秒(p:3)内波动 ≤ ZT_STABLE_BAND_G——
		 *    振动/触碰期重新计时。
		 *限速保证误判时读数每分钟最多变化 0.5g,操作员可发现并手动去皮(PC14,
		 *去皮只动 showpiweight,零点与漂移历史不动,F1 复位才重新起算)。
		 *漂移量 = pi_weight − 开机基准(HX711_DriftD10 换算 0.1g),经 d: 帧上报*/
		{
			static uint32_t zt_last_s = 0;    /*窗口采样节拍(1s 一拍)*/
			static uint32_t zt_idle_t0 = 0;   /*连续空闲起始时刻*/
			static uint16_t zt_win[ZT_WINDOW_MAX];   /*窗口内 |残差| 样本(ADC counts)*/
			static uint8_t  zt_win_len = 0, zt_win_idx = 0;
			if(!HX711_TareReady()){
				zt_idle_t0 = now; zt_win_len = 0; zt_win_idx = 0;
			}else if((kg == 0) && !HX711_FaultActive()){
				/*ADC counts 换算:1g = 1e7/xishu ≈ 316.65 counts。运行时用
				 *xishu 变量换算,标定系数调整后门槛自动跟随*/
				uint32_t cnt_per_g = 10000000u / hx711_xishu;
				/*皮重换算成 counts:showpiweight(克域) × 1e7 ÷ xishu,
				 *整除误差 ≤1 count(≈3mg),可忽略*/
				uint32_t tare_cnt = ((uint64_t)showpiweight * 10000000u) / hx711_xishu;
				/*残差(ADC counts,有符号)= 原始偏差 − 去皮。残差全程 counts 域,
				 *收敛精度 1 count≈3.16mg;克域转换整除截断会使静差退化到 ±1g*/
				int32_t znet = hx711_raw_dev - (int32_t)tare_cnt;
				uint32_t zabs = (znet >= 0) ? (uint32_t)znet : (uint32_t)(-znet);
				/*门 2 分方向:正偏差超 2g=残留料/载荷,绝不追踪;负偏差在空秤
				 *(showpiweight=0)时只可能是零点漂移(载荷不能为负),放宽到
				 *ZT_NEG_MAX_G,否则夜间漂移超过 2g 后追踪永久卡死。
				 *showpiweight>0 时的负偏差(拿走已去皮载荷)仍按 2g 处理,不误吞*/
				uint32_t zlim = ((znet < 0) && (showpiweight == 0u))
				              ? (ZT_NEG_MAX_G * cnt_per_g)
				              : (ZT_DRIFT_LIMIT_G * cnt_per_g);
				if(zabs > zlim){
					/*非空秤(残留料/载荷):重置空闲计时与观察窗,绝不追踪*/
					zt_idle_t0 = now; zt_win_len = 0; zt_win_idx = 0;
				}else if((now - zt_idle_t0) < ((uint32_t)par.zt_idle_s * 1000u)){
					/*空闲门槛未满:仅等待*/
				}else if((now - zt_last_s) >= 1000u){
					zt_last_s = now;
					zt_win[zt_win_idx] = (uint16_t)zabs;
					zt_win_idx = (uint8_t)((zt_win_idx + 1u) % ZT_WINDOW_MAX);
					if(zt_win_len < ZT_WINDOW_MAX) zt_win_len++;
					uint8_t need = (par.zt_window_s <= ZT_WINDOW_MAX)
					             ? (uint8_t)par.zt_window_s : (uint8_t)ZT_WINDOW_MAX;
					if(zt_win_len >= need){
						uint16_t zmx = 0u, zmn = 0xFFFFu;
						/*读最近 need 个样本(环形:基准=下一写位前移 need 个槽)。
						 *不能读固定槽 0..need-1——缓冲长 60,固定槽 60 秒才轮换
						 *一次,会读到陈旧样本导致误判"稳定"*/
						uint8_t zbase = (uint8_t)((zt_win_idx + ZT_WINDOW_MAX - need)
						              % ZT_WINDOW_MAX);
						for(uint8_t zi = 0; zi < need; zi++){
							uint16_t sv = zt_win[(uint8_t)((zbase + zi) % ZT_WINDOW_MAX)];
							if(sv > zmx) zmx = sv;
							if(sv < zmn) zmn = sv;
						}
						if((uint32_t)(zmx - zmn) <= (ZT_STABLE_BAND_G * cnt_per_g)){
							/*空秤且稳定:零点步进 0.5g/min×窗口秒(ADC 计数),
							 *方向朝消除残差;1 count≈3.16mg,步进平滑无跳变*/
							int32_t step = (int32_t)((uint64_t)par.zt_window_s
							             * 10000000u * ZT_RATE_GPM_X10
							             / (600u * (uint64_t)hx711_xishu));
							if(step < 1) step = 1;
							if(znet > 0){
								HX711_ZeroAdjust(step);
							}else if(znet < 0){
								HX711_ZeroAdjust(-step);
							}
							/*窗口计数清零:重新采满下一个完整窗口再判——每窗口
							 *只步进一次,严格 0.5g/min(否则填满后每 1s 判一次,
							 *实际速率 = 设计值 × 窗口秒数倍)*/
							zt_win_len = 0;
							/*稳定的观察窗口判定完成:上报一帧当前累计漂移 d:(F4 Screen5 显示);
							 *不稳定/非空秤判定不发帧,F4 保持上次值*/
							drift_tx_req = 1;
						}else{
							/*窗口内不稳定(振动/触碰):重新计时,不发 d: 帧*/
							zt_idle_t0 = now; zt_win_len = 0; zt_win_idx = 0;
						}
					}
				}
			}else{
				/*投料中/传感器故障:复位空闲状态*/
				zt_idle_t0 = now; zt_win_len = 0; zt_win_idx = 0;
			}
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
            tare_tx_req = 1; /*恢复即补发一帧皮重,F4 重连后立即有值*/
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
            /*"s:"慢速阈值帧:已被 p:1 参数化切换点取代,分支保留仅刷新链路,
             *不再改变控制量(F4 从无发送方,行为无影响)*/
            last_rx_tick = now;
        }
        else if (valid && link_up && (f4cbdata[0] == 'o') &&
                 ((f4cbdata[2] == '0') || (f4cbdata[2] == '1')))
        {
            last_rx_tick = now;
            /*急停按下期间 o:1 不生效;o:0 是安全方向总是接受。
             *o: 命令同时解除欠差故障锁定;o:1 重新投料同时解除超差锁存
             *(操作员确认——如需先移走超出部分,由操作流程保证)*/
            if ((f4cbdata[2] == '0') || !estop)
            {
                kg = (f4cbdata[2] == '1') ? 1u : 0u;
                topup_failed = 0;
                if (f4cbdata[2] == '1'){ overshot_latch = 0; }
            }
        }
        else if (valid && link_up && (f4cbdata[0] == 'n') && ui_digits_only(&f4cbdata[2]))
        {
            /*"n:"料号选择帧(v2):i=1~3。收到后换料:当前重量记为皮重——
             *净重显示、w: 上报、投料判定全部从本料 0 起算(操作员要求);
             *正在投料则立即停止——选料即切换批次,旧料输出不应延续;
             *同时清除上一料的超差/欠差锁存(新批次从干净状态开始)*/
            last_rx_tick = now;
            uint32_t ing_no = (uint32_t)atoi(&f4cbdata[2]);
            if ((ing_no >= 1u) && (ing_no <= 3u))
            {
                cur_ing = (uint8_t)ing_no;
                showpiweight = weight;   /*换料即去皮:上次料的累计并入皮重*/
                tare_tx_req = 1;         /*换料即去皮:皮重变化,立即上报 t:*/
                /*零点 pi_weight 不动:漂移是秤的属性,与料无关(见追踪块)*/
                kg = 0;
                topup_failed = 0;
                overshot_latch = 0;
            }
        }
        else if (valid && link_up && (f4cbdata[0] == 'p') && (f4cbdata[3] != '\0') &&
                 ui_digits_only(&f4cbdata[2]))
        {
            /*"p:"参数帧(v2.1):p:<参数号 1 位><数值 1~3 位>,6 字节定长。
             *参数号:1=快慢切换点百分比(50~95,DOCX 5.2: 85%~90%)
             *        2=零点追踪空闲门槛秒(1~3600)
             *        3=零点追踪观察窗口秒(1~60)
             *        4/5/6=料1/2/3 正允差 g(0~999)
             *        7/8/9=料1/2/3 负允差 g(0~999)
             *超范围/未知参数号整帧丢弃不生效;合法值立即生效并防抖落盘 Flash。
             *原 s: 慢速阈值帧已被 p:1 取代(F4 从无发送方,删除无行为影响)*/
            last_rx_tick = now;
            const char *ps = &f4cbdata[2];
            uint32_t pidx = (uint32_t)(ps[0] - '0');
            uint32_t pval = (uint32_t)atoi(&ps[1]);
            uint8_t pok = 1u;
            switch (pidx)
            {
            case 1u:
                if ((pval >= 50u) && (pval <= 95u)) par.ratio = (uint8_t)pval; else pok = 0u;
                break;
            case 2u:
                if ((pval >= 1u) && (pval <= 3600u)) par.zt_idle_s = (uint16_t)pval; else pok = 0u;
                break;
            case 3u:
                if ((pval >= 1u) && (pval <= ZT_WINDOW_MAX)) par.zt_window_s = (uint16_t)pval; else pok = 0u;
                break;
            case 4u: case 5u: case 6u:
                if (pval <= 999u) par.pos_tol[pidx - 4u] = (uint16_t)pval; else pok = 0u;
                break;
            case 7u: case 8u: case 9u:
                if (pval <= 999u) par.neg_tol[pidx - 7u] = (uint16_t)pval; else pok = 0u;
                break;
            default:
                pok = 0u;
                break;
            }
            if (pok != 0u){ params_dirty = 1; params_dirty_t0 = now; }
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
        /*PC14 手动去皮(单次按下即生效):当前总重量记为皮重——
         *净重(OLED/串口/投料判定)立刻归零,与 n: 换料即去皮同一语义。
         *保留 50ms 软消抖;weight 为 32 位对齐读取,ISR 中直接赋值原子安全。
         *零点 pi_weight 不动:皮重以按下瞬间为准,漂移历史保持连续*/
        uint32_t now = HAL_GetTick();
        if((now - last_tick_pc14) >= 50u){
            last_tick_pc14 = now;
            showpiweight = weight;
            tare_tx_req = 1;         /*手动去皮:皮重变化,立即上报 t:*/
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

