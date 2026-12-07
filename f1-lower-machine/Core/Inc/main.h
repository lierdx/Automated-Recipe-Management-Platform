/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */
/* 重量精度:以克为单位的小数位数。0=整数g,1=0.1g,2=0.01g。
 * 定义一处,自动同步:HX711 计数换算、OLED 显示位数、
 * RGB 阈值(maxweight/sloweight)与串口目标值的单位换算。 */
#define WEIGHT_DECIMALS   0

#if (WEIGHT_DECIMALS < 0) || (WEIGHT_DECIMALS > 2)
#error "WEIGHT_DECIMALS 仅支持 0(1g)/1(0.1g)/2(0.01g)"
#endif

/* 10^n 编译期查表(两级宏间接,保证 WEIGHT_DECIMALS 先展开再拼接) */
#define WEIGHT_POW10_0   1u
#define WEIGHT_POW10_1   10u
#define WEIGHT_POW10_2   100u
#define WEIGHT_POW10_CAT_(n)  WEIGHT_POW10_##n
#define WEIGHT_POW10(n)       WEIGHT_POW10_CAT_(n)

/* 内部计数单位:每 1 克对应 10^WEIGHT_DECIMALS 个内部计数 */
#define WEIGHT_SCALE     (WEIGHT_POW10(WEIGHT_DECIMALS))
/* HX711 原始值换算除数:内部计数 = 原始差值*xishu/WEIGHT_RAW_DIV
 * (等价于 grams=raw*xishu/1e7 再放大 10^WEIGHT_DECIMALS;标定系数不变) */
#define WEIGHT_RAW_DIV   (10000000u / WEIGHT_SCALE)

/* ---- F1/F4 链路与安全参数(测试规范 UART-101/106、DOCX 6.4) ---- */
#define F4_LINK_TIMEOUT_MS   2000u  /*链路超时:F4 心跳 500ms,连续 4 帧丢失判失联*/
#define ECHO_SUPPRESS_MS     2u     /*自发帧回声抑制窗口:回声在起始后≈0.6ms完成(帧0.52ms+IDLE判定),
                                     *2ms 已足够覆盖且尽量少误伤真实 F4 命令(窗口内到达的真实帧会被丢弃)*/
#define SETTLE_TIME_MS       1000u  /*配料完成静置确认(DOCX 6.4:静置 0.5~1s 后再确认)*/
#define TOPUP_MAX            3u     /*欠差自动补料最大次数,超过置欠差故障(f:3)*/

/* ---- v2.1 参数化控制:以下"DEF_"为默认值,F4 可用 p: 帧在线修改,
 *      修改值与学习值一并存入 Flash 参数块,掉电保持 ---- */
#define DEF_SWITCH_RATIO     85u    /*快慢切换点 = 目标×ratio%(DOCX 5.2: 85%~90% 可配置)*/
#define DEF_ZT_IDLE_S        10u    /*零点追踪:进入追踪前须连续空闲的秒数(p:2 可调)*/
#define DEF_ZT_WINDOW_S      5u     /*零点追踪:漂移观察窗口秒数(p:3 可调)*/
#define ZT_WINDOW_MAX        60u    /*观察窗口上限(秒),环形缓冲长度*/
#define ZT_DRIFT_LIMIT_G     2u     /*正方向残差门(克):超过视为非空秤(残留料/手扶),不追踪。
                                     *注意:2g 以内的残留料会被缓慢归零(0.5g/min 限速,OLED 可见)。
                                     *换算成 ADC counts 在 freertos.c 运行时做(1g≈1e7/xishu≈316counts)*/
#define ZT_STABLE_BAND_G     1u     /*观察窗口内 max-min 超过此值(克)视为不稳定(振动/触碰),重新计时*/
#define ZT_NEG_MAX_G         100u   /*空秤负方向追踪上限(克):载荷不可能为负,
                                      *空秤负偏差只可能是零点漂移,追踪门槛放宽到此值;
                                      *超过视为传感器异常,应人工处理而非静默追踪*/
#define ZT_RATE_GPM_X10      5u     /*追踪限速:0.5g/min(×0.1g/min 单位),防止误判时读数突跳*/
/* 落差补偿(DOCX 6.3 二次学习):EWMA α=3/10;est 可为负(关泵偏晚/落料回落),对称钳位 ±5g;
 * 连续学习 EST_MIN_SAMPLES 次后才参与预关断,避免初期样本噪声 */
#define EST_ALPHA_NUM        3
#define EST_ALPHA_DEN        10
#define EST_CLAMP_G          5      /*est 学习值钳位范围 ±5g(可为负)*/
#define EST_MIN_SAMPLES      3u     /*最少学习样本数,不足时预关断点=目标(原行为)*/
#define EST_SAVE_EVERY       10u    /*每累计 10 个成功样本落盘一次,减少 Flash 擦写*/
#define PARAMS_SAVE_DEBOUNCE_MS 2000u  /*参数修改后延迟落盘的防抖时间*/

/* Flash 参数块:STM32F103C8T6 主 Flash 64KB,页大小 1KB,占用最后一页 0x0800FC00。
 * 页擦除会暂停全部任务 20~40ms,仅在待机(kg=0/未静置/无急停/无故障)时执行 */
#define PARAMS_FLASH_ADDR    0x0800FC00u
#define PARAMS_FLASH_MAGIC   0x504D5241u  /*"ARMP"(小端)*/

/* F1→F4 状态帧 "f:<code>"/"e:<0/1>"(6 字节 NUL 填充,与 w:/o: 同格式) */
#define F1_FAULT_NONE      0u  /*正常(f:0 无需发送,变化检测跳过)*/
#define F1_FAULT_SENSOR    1u  /*f:1 HX711 传感器故障(连续读取超时)*/
#define F1_FAULT_LINK      2u  /*f:2 F4 链路失联(运行中 2s 无有效帧,已安全停机)*/
#define F1_FAULT_UNDERDOSE 3u  /*f:3 补料超限仍欠差(静置确认 3 次未达标)*/
#define F1_FAULT_OVERDOSE  4u  /*f:4 超差锁定:实际重量超过 目标+正允差,已停止出料,
                                *红灯闪烁直到 F4 发 n: 换料或 o:1 重新投料*/
/*v2 协议:急停不再占用故障码,以独立 e:<0/1> 帧回报状态(变化时发);
 *F1_FAULT_ESTOP 仅保留供扩展参考,当前发送逻辑不使用*/
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
