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
/* 标定系数(1e7 除数域):Get_Weight 与漂移换算共用 */
extern uint32_t hx711_xishu;
/* 不钳位的有符号原始偏差(ADC counts):中值 − pi_weight,可为负。
 * 零点追踪的唯一残差输入,全程 counts 域(1 count≈3.16mg,克域转换整除截断
 * 会使 ±316 counts 内的残差丢失精度);负漂移时 weight 被钳 0,追踪必须读此值;
 * weight/OLED/配料仍用钳位后的"物料重量",语义不变 */
extern volatile int32_t hx711_raw_dev;
/* 零点微调(ADC 域,counts):零点追踪每步直接移动 pi_weight。
 * 正=零点上移(秤偏重的补偿方向),负=下移;限幅 1..0xFFFFFF。
 * 仅 HX711weightTask 单任务写,无需临界区 */
void HX711_ZeroAdjust(int32_t counts);
/* 本次开机累计零点漂移,0.1g 为单位(四舍五入,带符号):
 * = (pi_weight − 开机基准) × xishu / 1e7 × 10。
 * 开机基准在 Get_Tare 首次成功时快照;PC14/n: 不动零点,漂移历史连续 */
int32_t HX711_DriftD10(void);
#endif

