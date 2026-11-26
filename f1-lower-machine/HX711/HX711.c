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
  GPIO_InitStruct.Pull = GPIO_NOPULL;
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
	pi_weight=temp_aa/(MEDIAN_LEN - 2)+ZEROSTATE;
}

void Get_Weight()	  //获取被测物体重量
{
	uint32_t get,aa;
	for(uint8_t i=0;i<MEDIAN_LEN;i++){
		get=Read_HX711();
		if(get == HX711_READ_TIMEOUT)return;   /*超时:本次不更新重量,保持上次值*/
		if(get <= pi_weight)get = pi_weight;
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
	aa=(temp_aa/(MEDIAN_LEN - 2)-pi_weight);			     //测得的重量值减去皮重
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




