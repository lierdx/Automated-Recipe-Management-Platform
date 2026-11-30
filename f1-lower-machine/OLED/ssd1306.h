#ifndef __SSD1306_H
#define __SSD1306_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#define SSD1306_WIDTH   128
#define SSD1306_HEIGHT  64
#define SSD1306_PAGES   (SSD1306_HEIGHT / 8)   /* 8?,??8? */

/* SSD1306 I2C ??: 0x3C ? 0x3D */
#define SSD1306_ADDR    0x3C

/* ???? */
#define SSD1306_CTRL_CMD  0x00
#define SSD1306_CTRL_DATA 0x40

extern uint8_t oled_buf[SSD1306_PAGES][SSD1306_WIDTH];

/* ??? */
void OLED_Init(void);
/* ?? */
void OLED_SetInvert(uint8_t on);
/* ???? */
void OLED_DisplayOn(void);
void OLED_DisplayOff(void);
/* ??? buffer ?? OLED */
void OLED_Update(void);
void OLED_Clear(void);
/* 最近一次 I2C 传输是否失败(1=失败):每次传输自动刷新,用于异常退避 */
uint8_t OLED_LastTransferFailed(void);
/* ???? */
void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t on);
void OLED_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);
/* ??(8x16 ???,6x8 ???????) */
void OLED_ShowUi();
void OLED_ShowChar(uint8_t x, uint8_t y, char c);
void OLED_ShowString(uint8_t x, uint8_t y, const char *str);
void OLED_ShowNum(uint8_t x, uint8_t y, int32_t num);
void OLED_ShowFloat(uint8_t x, uint8_t y, float f, uint8_t decimals);
void OLED_ShowChinese(uint8_t x, uint8_t y,char num);
void OLED_ShowState(int a);
/* ---- 状态文本(OLED_ShowStatus):与 F4 LCD 状态栏一致的措辞,右上角对齐 ----
 *宽度限制:最多 3 个汉字(48px)或 6 个 ASCII 字符。
 *优先级由调用方决定,建议顺序:急停>秤异常>超差>欠差>F4失联>运行中>完成>待机 */
#define OLED_ST_ESTOP      0u  /*已急停*/
#define OLED_ST_SENSOR     1u  /*秤异常(HX711 故障)*/
#define OLED_ST_OVERDOSE   2u  /*超差(超过 目标+正允差,已锁存停机)*/
#define OLED_ST_UNDERDOSE  3u  /*欠差(补料超限仍欠差,已锁存)*/
#define OLED_ST_PEERLOST   4u  /*F4 失联(链路未建立/运行中断链;F4 屏对应文本为"F1 失联")*/
#define OLED_ST_RUN        5u  /*运行中*/
#define OLED_ST_DONE       6u  /*完成(本料配料结束)*/
#define OLED_ST_IDLE       7u  /*待机*/
void OLED_ShowStatus(uint8_t st);
void OLED_ShowWeightj(uint32_t num);
void OLED_ShowWeightm(uint32_t num);
void OLED_ShowWeightp(uint32_t num);
#ifdef __cplusplus
}
#endif
#endif