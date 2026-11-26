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
void OLED_ShowWeightj(uint32_t num);
void OLED_ShowWeightm(uint32_t num);
void OLED_ShowWeightp(uint32_t num);
#ifdef __cplusplus
}
#endif
#endif