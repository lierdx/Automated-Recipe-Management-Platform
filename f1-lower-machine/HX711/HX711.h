#ifndef __HX711_H
#define __HX711_H
#include "gpio.h"

/* Read_HX711() 超时返回值:正常数据只有 24 位(0..0xFFFFFF),
 * 该哨兵值不可能与有效读数冲突,用于向上层报告传感器未就绪/失联 */
#define HX711_READ_TIMEOUT  0xFFFFFFFFu

uint32_t Read_HX711(void);
void Get_Weight();
void fanl_Weight();
void Get_Tare(void);
/* 传感器连续超时达到阈值后返回 1,否则 0。
 * 依据《测试文档规范》WEIGHT-005:HX711 断线时显示传感器异常并停止配料 */
uint8_t HX711_FaultActive(void);
/* 皮重已成功获取返回 1,开机皮重未成功时返回 0。
 * 未就绪期间 Get_Weight 不更新重量,任务侧持续重试 Get_Tare,
 * 防止 pi_weight=0 时把偏移二进制中点误算成 ≈27000 的假净重 */
uint8_t HX711_TareReady(void);
#endif

