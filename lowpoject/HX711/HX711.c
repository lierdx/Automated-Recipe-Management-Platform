#include "HX711.h"
#include "delay.h"
#include "usart.h"
#include <stdio.h>
#include "tim.h"
#include "cmsis_os.h"
#define MEDIAN_LEN  4  			//中值滤波的滤波长度,一般取奇数
#define ZEROSTATE   0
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
	等待DT引脚变为高电平
	**/
	while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9))
		osDelay(1);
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
	return value;
}

void Get_Tare(void)//获取皮重
{
	uint32_t get,aa;
	for(uint8_t i=0;i<MEDIAN_LEN;i++){
		get=Read_HX711();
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
	uint32_t weight_real=(float)aa*0.00001*hx711_xishu;//重量转换函数，传感器型号不同此函数要适当修改（修改HX711_xishu的大小）
	
	uint32_t diff =abs(weight - weight_real);
  float alpha = 0.1f;
  if (diff > 40)alpha = 1.0f;
	else if (diff > 30)alpha = 0.5f;
	weight = (1.0f - alpha) * weight + alpha * weight_real; 
}




