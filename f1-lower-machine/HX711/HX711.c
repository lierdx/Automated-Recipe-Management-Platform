#include "HX711.h"
#include "delay.h"
#include "usart.h"
#include <stdio.h>
#include "tim.h"
#include "cmsis_os.h"
#define MEDIAN_LEN  4  			//中值滤波的滤波长度,一般取奇数
#define ZEROSTATE   0
/* DOUT 等待超时:10SPS 时一次转换最长 100ms,150ms 仍不就绪视为失联 */
#define HX711_READY_TIMEOUT_MS 150u
/* 连续超时次数达到该值判定传感器故障(一个完整滤波窗口) */
#define HX711_FAULT_THRESHOLD  4u
static volatile uint32_t hx711_fault_cnt = 0;
uint32_t   buffer[MEDIAN_LEN];   	//中值滤波的数据缓存
int   medleng = 0;          	//一组中值滤波数据中,进入滤波缓存的数据个数
uint32_t	weight = 0;		      			//重量值
uint32_t	pi_weight = 0;		        //皮重
uint32_t	hx711_xishu=31580;		//这是一个修正系数，例如1000g砝码称出来是934g，则HX711_xishu=原数据*1000/934;
/*不钳位的有符号原始偏差(ADC counts):中值 − pi_weight,零点追踪的唯一残差输入。
 *原 per-sample 钳位(get<=pi_weight 时钳成 pi_weight)会把负漂移完全藏住——
 *读数低于零点时全部被钳,追踪看到"完美空秤"(znet=0)而永不修正(实机验证:
 *一夜负漂 27g 只追到 6.5g)。故追踪改读此值,且全程保持 counts 域——
 *克域转换的整除截断会把 ±316 counts(±1g) 内的残差舍成 0,追踪静差退化到 ±1g。
 *weight 仍在结果处钳 0,"物料不为负"的显示/配料语义不变。
 *仅 HX711weightTask 单任务读写*/
volatile int32_t hx711_raw_dev = 0;
/*皮重有效性标志:开机后第一次成功的 Get_Tare 才置 1。烧录/复位瞬间 MCU 悬空
 *的 SCK 可能把 HX711 打入 power-down,首次读数未就绪导致 Get_Tare 超时返回、
 *pi_weight 保持 0;此时若继续用 pi_weight=0 计算重量,会把偏移二进制中点
 *0x800000(=8388608)当成重量,换算后恰好 ≈26495(用户观察到的"开机净重 27000")。
 *pi_weight=0 对有效偏移二进制读数不可能出现,以此作为"皮重未就绪"的可靠判据*/
static volatile uint8_t pi_ready = 0;
/*开机零点基准(ADC 域):Get_Tare 首次成功时的 pi_weight 快照。
 *零点追踪直接移动 pi_weight(秤的当前真实零点),漂移 = pi_weight − 本基准;
 *PC14/n: 只动克域皮重 showpiweight,不动零点,漂移历史保持连续(F1 复位除外)*/
static uint32_t pi_weight_ref = 0;

void HX711_Data_Out(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

void HX711_Data_In(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  /*DOUT 加内部上拉:断线/未接传感器时引脚稳定读高电平("未就绪"),
   *走超时判定路径;悬空(NOPULL)时电平漂浮,会被误判为数据就绪,
   *移入垃圾数据并清零故障计数,导致断线后十几秒才停机*/
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

uint32_t Read_HX711(void)
{
	uint8_t i;
	uint32_t value = 0;
	
	/**
	数据手册写到，当数据输出管脚 DOUT 为高电平时，表明A/D 转换器还未准备好输出数据，此时串口时
	钟输入信号 PD_SCK 应为低电平，所以下面设置引脚状态。
	**/
	HX711_Data_Out();
	//HX711_DATA=1; //初始状态DT引脚为高电平
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_SET);
	delay_us(1);
	//HX711_SCK=0; //初始状态SCK引脚为低电平
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,GPIO_PIN_RESET);
	HX711_Data_In();
	/**
	等待DT引脚变为低电平(数据就绪);加超时防止传感器断线/未上电时永久阻塞。
	正常数据只有 24 位,0xFFFFFFFF 不会与有效读数冲突。
	**/
	uint32_t t0 = HAL_GetTick();
	while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9))
	{
		if((HAL_GetTick() - t0) >= HX711_READY_TIMEOUT_MS)
		{
			hx711_fault_cnt++;
			return HX711_READ_TIMEOUT;
		}
		osDelay(1);
	}
	delay_us(1);
	
	/**  
	当 DOUT 从高电平变低电平后，PD_SCK 应输入 25 至 27 个不等的时钟脉冲
	25个时钟脉冲 ---> 通道A 增益128
	26个时钟脉冲 ---> 通道B 增益32
	27个时钟脉冲 ---> 通道A 增益64
	**/
	taskENTER_CRITICAL();
	for(i=0; i<24; i++) //24位输出数据从最高位至最低位逐位输出完成
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,GPIO_PIN_SET);//HX711_SCK=1;
		delay_us(1);
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,GPIO_PIN_RESET);//HX711_SCK=0;
		value = value << 1;
		if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9))
			value |= 0x01;
		delay_us(1);
	}
	
	//第 25至 27 个时钟脉冲用来选择下一次 A/D 转换的输入通道和增益
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,GPIO_PIN_SET);//HX711_SCK=1;; 
	delay_us(1); 
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,GPIO_PIN_RESET);//HX711_SCK=0; 
	delay_us(1);  
	taskEXIT_CRITICAL();
	/*数据合理性校验:24 位全 0/全 1(±满量程)在静置称重下不可能出现,
	 *是 DOUT 对地/对电源短路的特征,按无效样本计入故障,不计入滤波*/
	if((value == 0x00000000u) || (value == 0x00FFFFFFu))
	{
		hx711_fault_cnt++;
		return HX711_READ_TIMEOUT;
	}
	/*存在性校验(数据手册:25 个时钟后启动下一次转换,DOUT 应回高电平"未就绪"):
	 *真实芯片在第 25 个脉冲后 DOUT 立即回高;对地短路/DOUT 未接时保持低电平。
	 *等待窗口 5ms,真实芯片首查即命中,几乎不增加耗时*/
	{
		uint8_t dout_high = 0;
		for(uint8_t k = 0; k < 50u; k++){
			if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9)){ dout_high = 1; break; }
			delay_us(100);
		}
		if(!dout_high)
		{
			hx711_fault_cnt++;
			return HX711_READ_TIMEOUT;
		}
	}
	value = value^0x800000;
	hx711_fault_cnt = 0;    /*读到有效数据,清除故障计数*/
	return value;
}

uint8_t HX711_FaultActive(void)
{
	return (hx711_fault_cnt >= HX711_FAULT_THRESHOLD) ? 1u : 0u;
}

void Get_Tare(void)//获取皮重
{
	uint32_t get;
	for(uint8_t i=0;i<MEDIAN_LEN;i++){
		get=Read_HX711();
		if(get == HX711_READ_TIMEOUT)return;   /*超时:保持原皮重,不引入坏值*/
		for(uint8_t j=0;j<i;j++){
			if(get < buffer[j]){
				uint32_t max = buffer[j];buffer[j] = get;get = max;
			}
		}
		buffer[i] = get;
	}
	int32_t temp_aa = 0;
	for(int i = 1; i < MEDIAN_LEN - 1; i++) {
		temp_aa += buffer[i];
	}
	pi_weight = temp_aa/(MEDIAN_LEN - 2)+ZEROSTATE;
	pi_ready = 1;    /*皮重已成功获取,Get_Weight 才允许开始更新重量*/
	pi_weight_ref = pi_weight;   /*开机零点基准:漂移从此点起算*/
}

uint8_t HX711_TareReady(void)
{
	return pi_ready;
}

void HX711_ZeroAdjust(int32_t counts)
{
	int32_t nw = (int32_t)pi_weight + counts;
	if(nw < 1)          nw = 1;         /*零点不可能为 0/负(中点≈0x800000)*/
	if(nw > 0xFFFFFF)   nw = 0xFFFFFF;  /*不超过 24 位满量程*/
	pi_weight = (uint32_t)nw;
}

int32_t HX711_DriftD10(void)
{
	/*d10 = delta_counts × xishu / 1e6(=克×10);±5e6 做四舍五入(除数 1e7 的一半)。
	 *delta 用 int64 中间量:长期漂移下 counts 可观,避免 32 位溢出*/
	int64_t delta = (int64_t)pi_weight - (int64_t)pi_weight_ref;
	int32_t d10 = (int32_t)((delta * (int64_t)hx711_xishu * 10
	              + (delta >= 0 ? 5000000 : -5000000)) / 10000000);
	if(d10 > 999)   d10 = 999;    /*6 字节帧 "d:±999" 上限 ±99.9g*/
	if(d10 < -999)  d10 = -999;
	return d10;
}

void Get_Weight()	  //获取被测物体重量
{
	uint32_t get;
	/*皮重未就绪(开机皮重未成功获取/传感器尚在恢复):不更新重量,weight 保持 0,
	 *防止 pi_weight=0 时把 0x800000 偏置误算成 ≈27000 的假净重。
	 *皮重重试由 HX711weightTask 负责(HX711_TareReady() 为假时持续调用 Get_Tare)*/
	if(!pi_ready)return;
	for(uint8_t i=0;i<MEDIAN_LEN;i++){
		get=Read_HX711();
		if(get == HX711_READ_TIMEOUT)return;   /*超时:本次不更新重量,保持上次值*/
		/*原 per-sample 负读数钳位已删除:低于零点的读数被钳成 pi_weight,
		 *负漂移对追踪完全不可见。原始样本直接进中值缓冲,负偏差经
		 *hx711_raw_dev 暴露给零点追踪*/
		for(uint8_t j=0;j<i;j++){
			if(get < buffer[j]){
				uint32_t max = buffer[j];buffer[j] = get;get = max;
			}
		}
		buffer[i] = get;
	}
	int32_t temp_aa = 0;
	for(int i = 1; i < MEDIAN_LEN - 1; i++) {
		temp_aa += buffer[i];
	}
	/*有符号原始偏差(中值 − 零点):可为负。旧实现是无符号 uint32 减法,
	 *靠 per-sample 钳位保证恒非负;钳位上移后必须改用有符号,否则下溢成 ~43 亿*/
	int32_t aa_s = (int32_t)(temp_aa/(MEDIAN_LEN - 2)) - (int32_t)pi_weight;
	/*不钳位有符号偏差(counts):供零点追踪使用,负漂移时为负值。
	 *不做克域转换——转换放追踪/显示出口处,这里保持全精度*/
	hx711_raw_dev = aa_s;
	/*物料重量不能为负:weight 在最终结果处钳 0(钳位职责从采样点移到这里,
	 *净重 = weight − showpiweight 及配料/显示行为与旧版完全一致)*/
	uint32_t aa = (uint32_t)((aa_s < 0) ? 0 : aa_s);
	/*重量换算:grams = aa*hx711_xishu/1e7,再按 WEIGHT_DECIMALS 放大为内部
	 *计数单位(main.h)。64 位整数运算,标定系数 hx711_xishu 保持不变。*/
	uint32_t weight_real=(uint32_t)(((uint64_t)aa*(uint64_t)hx711_xishu)/WEIGHT_RAW_DIV);

	/*原代码 abs(weight - weight_real) 对无符号数相减:weight_real>weight 时下溢
	 *成极大值,导致减重时 alpha 恒为 1.0(滤波失效)。改用有符号差值取模。*/
	int32_t diff = (int32_t)weight_real - (int32_t)weight;
	if (diff < 0)diff = -diff;
	/*滤波阈值(40=0.4g,30=0.3g)统一换算回 0.01g 域比较,
	 *保证不同 WEIGHT_DECIMALS 档位下滤波特性一致*/
	int32_t diff_centi = (int32_t)diff * 100 / (int32_t)WEIGHT_SCALE;
  float alpha = 0.1f;
  if (diff_centi > 40)alpha = 1.0f;
	else if (diff_centi > 30)alpha = 0.5f;
	weight = (uint32_t)((1.0f - alpha) * (float)weight + alpha * (float)weight_real);
}




