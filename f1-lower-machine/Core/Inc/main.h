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
#define COMPLETE_TOL_G       2      /*完成容差 ±2g:欠差在容差内视为完成,超过才补料/报超差*/
#define TOPUP_MAX            3u     /*欠差自动补料最大次数,超过置欠差故障(f:3)*/

/* F1→F4 故障帧 "e:<code>"(6 字节 NUL 填充,与 w:/o: 同格式);e:0=故障恢复 */
#define F1_FAULT_NONE      0u  /*正常(f:0 无需发送,变化检测跳过)*/
#define F1_FAULT_SENSOR    1u  /*f:1 HX711 传感器故障(连续读取超时)*/
#define F1_FAULT_LINK      2u  /*f:2 F4 链路失联(运行中 2s 无有效帧,已安全停机)*/
#define F1_FAULT_UNDERDOSE 3u  /*f:3 补料超限仍欠差(静置确认 3 次未达标)*/
/*v2 协议:急停不再占用故障码,以独立 e:<0/1> 帧回报状态(变化时发);
 *F1_FAULT_ESTOP 仅保留供扩展参考,当前发送逻辑不使用*/
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
