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
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
