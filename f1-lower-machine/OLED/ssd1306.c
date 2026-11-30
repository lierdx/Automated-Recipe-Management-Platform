#include "ssd1306.h"
#include "font.h"   /* ??3? */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

extern I2C_HandleTypeDef hi2c1;   /* ????? */

uint8_t oled_buf[SSD1306_PAGES][SSD1306_WIDTH];

/* 最近一次 I2C 传输状态:每次传输都会刷新,供上层判断总线异常并退避。
 * HAL_I2C_Master_Transmit 为阻塞忙等,超时时间取 20ms 即可覆盖 129 字节
 * @400kHz(约 3.5ms);原先 100ms 会在设备失联时拖住调用任务。 */
#define SSD1306_I2C_TIMEOUT_MS  20u
static uint8_t ssd1306_last_failed = 0;

uint8_t OLED_LastTransferFailed(void)
{
    return ssd1306_last_failed;
}

/* ---------- ??I2C ---------- */
static void ssd1306_write_cmd(uint8_t cmd)
{
    uint8_t buf[2] = {SSD1306_CTRL_CMD, cmd};
    ssd1306_last_failed =
        (HAL_I2C_Master_Transmit(&hi2c1, SSD1306_ADDR << 1, buf, 2,
                                 SSD1306_I2C_TIMEOUT_MS) == HAL_OK) ? 0u : 1u;
}

static void ssd1306_write_data(const uint8_t *data, uint16_t len)
{
    uint8_t buf[SSD1306_WIDTH + 1];
    buf[0] = SSD1306_CTRL_DATA;
    memcpy(buf + 1, data, len);
    ssd1306_last_failed =
        (HAL_I2C_Master_Transmit(&hi2c1, SSD1306_ADDR << 1, buf, len + 1,
                                 SSD1306_I2C_TIMEOUT_MS) == HAL_OK) ? 0u : 1u;
}

/* ---------- ????? ---------- */
void OLED_Init(void)
{
    HAL_Delay(100);

    ssd1306_write_cmd(0xAE); /* ??? */
    ssd1306_write_cmd(0xD5); ssd1306_write_cmd(0x80); /* ?????? */
    ssd1306_write_cmd(0xA8); ssd1306_write_cmd(0x3F); /* ??? 1/64 */
    ssd1306_write_cmd(0xD3); ssd1306_write_cmd(0x00); /* ???? */
    ssd1306_write_cmd(0x40); /* ??? */
    ssd1306_write_cmd(0x8D); ssd1306_write_cmd(0x14); /* ????? */
    ssd1306_write_cmd(0x20); ssd1306_write_cmd(0x00); /* ?????? */
    ssd1306_write_cmd(0xA1); /* ?0->127 */
    ssd1306_write_cmd(0xC8); /* ????: COM63->COM0(0xC0????) */
    ssd1306_write_cmd(0xDA); ssd1306_write_cmd(0x12); /* COM???? */
    ssd1306_write_cmd(0x81); ssd1306_write_cmd(0xCF); /* ??? */
    ssd1306_write_cmd(0xD9); ssd1306_write_cmd(0xF1); /* ????? */
    ssd1306_write_cmd(0xDB); ssd1306_write_cmd(0x40); /* VCOMH?? */
    ssd1306_write_cmd(0xA4); /* ????RAM */
    ssd1306_write_cmd(0xA6); /* ????(???) */

    OLED_Clear();
    OLED_Update();
    ssd1306_write_cmd(0xAF); /* ??? */
}

void OLED_SetInvert(uint8_t on) { ssd1306_write_cmd(on ? 0xA7 : 0xA6); }
void OLED_DisplayOn(void)      { ssd1306_write_cmd(0xAF); }
void OLED_DisplayOff(void)     { ssd1306_write_cmd(0xAE); }

/* ---------- ?? ---------- */
void OLED_Update(void)
{
    /* ????????????????,?????1024?? */
    ssd1306_write_cmd(0x21); ssd1306_write_cmd(0); ssd1306_write_cmd(127); /* ? */
    ssd1306_write_cmd(0x22); ssd1306_write_cmd(0); ssd1306_write_cmd(SSD1306_PAGES - 1); /* ? */

    for (uint8_t page = 0; page < SSD1306_PAGES; page++)
        ssd1306_write_data(oled_buf[page], SSD1306_WIDTH);
}

void OLED_Clear(void)
{
    memset(oled_buf, 0, sizeof(oled_buf));
}

/* ---------- ?? ---------- */
void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t on)
{
    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT) return;
    if (on) oled_buf[y / 8][x] |=  (1 << (y % 8));
    else    oled_buf[y / 8][x] &= ~(1 << (y % 8));
}

void OLED_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1)
{
    int dx = abs((int)x1 - (int)x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs((int)y1 - (int)y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    while (1) {
        OLED_DrawPixel(x0, y0, 1);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

/* ---------- ?? ---------- */
void OLED_ShowChar(uint8_t x, uint8_t y, char c)   /* 8x16?? */
{
    /*索引越界防护:c 以无符号处理,换算成字库索引后统一判界;
     *c<0x20 会回绕成大索引一并拦截。中文字符(经 OLED_ShowChinese
     *映射到高位区)必须落在字库条目数内,否则显示 '?'。*/
    static const uint16_t F8X16_LEN = sizeof(F8X16) / sizeof(F8X16[0]);
    uint8_t uc = (uint8_t)c;
    uint8_t idx = (uint8_t)(uc - 0x20);
    if (idx >= F8X16_LEN) { uc = '?'; idx = (uint8_t)('?' - 0x20); }
    const uint8_t *p = F8X16[idx];
    uint8_t cx = x % SSD1306_WIDTH;   /* ??:????buffer */
    uint8_t py = y / 8;
    for (uint8_t i = 0; i < 8; i++) {
        if (cx + i < SSD1306_WIDTH && py < SSD1306_PAGES)
            oled_buf[py][cx + i] = p[i];
        if (cx + i < SSD1306_WIDTH && py + 1 < SSD1306_PAGES)
            oled_buf[py + 1][cx + i] = p[i + 8];
    }
}

void OLED_ShowString(uint8_t x, uint8_t y, const char *str)
{
    while (*str && x < SSD1306_WIDTH - 8) {
        OLED_ShowChar(x, y, *str++);
        x += 8;
    }
}
void OLED_ShowChinese(uint8_t x, uint8_t y,char num){
	OLED_ShowChar(x,y, num + 95 + ' ');
	OLED_ShowChar(x + 8,y, num + 96 + ' ');
}

/* 重量显示:num 为内部计数单位(10^-WEIGHT_DECIMALS g,见 main.h),
 * 换算为克后按 WEIGHT_DECIMALS 位小数显示(0 位时直接显示整数克) */
void OLED_ShowWeightj(uint32_t num){
		OLED_ShowFloat(40,16,(float)((int32_t)num / (int32_t)WEIGHT_SCALE),WEIGHT_DECIMALS);
}
void OLED_ShowWeightm(uint32_t num){
		OLED_ShowFloat(40,32,(float)((int32_t)num / (int32_t)WEIGHT_SCALE),WEIGHT_DECIMALS);
}
void OLED_ShowWeightp(uint32_t num){
		OLED_ShowFloat(40,48,(float)((int32_t)num / (int32_t)WEIGHT_SCALE),WEIGHT_DECIMALS);
}
void OLED_ShowNum(uint8_t x, uint8_t y, int32_t num)
{
    char s[12];
    snprintf(s, sizeof(s), "%ld", (long)num);
    OLED_ShowString(x, y, s);
}

void OLED_ShowFloat(uint8_t x, uint8_t y, float f, uint8_t decimals)
{
   char fmt[8], s[16];
   snprintf(fmt, sizeof(fmt), "%%.%dfg", decimals);
   snprintf(s, sizeof(s), fmt, (double)f);
   OLED_ShowString(x, y, s);
}

void OLED_ShowUi(){
	OLED_ShowChinese(128-16-16-16-8-16-16,0,13);
	OLED_ShowChinese(128-16-16-16-8-16,0,15);
	OLED_ShowChar(128-16-16-16-8,0,':');

	
	OLED_ShowChinese(0,16,1);
	OLED_ShowChinese(16,16,3);
	OLED_ShowChar(32,16,':');
	
	OLED_ShowChinese(0,32,27);
	OLED_ShowChinese(16,32,29);
	OLED_ShowChar(32,32,':');
	
	OLED_ShowChinese(0,48,9);
	OLED_ShowChinese(16,48,11);
	OLED_ShowChar(32,48,':');

}

void OLED_ShowState(int a){
	if(a){
	OLED_ShowChinese(128-16-16-16,0,17);
	OLED_ShowChinese(128-16-16,0,19);
	OLED_ShowChinese(128-16,0,21);
	}else{
	OLED_ShowChinese(128-16-16-16,0,23);
	OLED_ShowChinese(128-16-16,0,25);
	}
}

/* ---------- 状态文本(与 F4 LCD 状态栏一致的措辞,右上角对齐) ----------
 *新字库编号 35..65 见 font.h 尾部注释;待机(23/25)与运行中(17/19/21)沿用原字库。
 *旧 OLED_ShowState 保留未删;新状态完整覆盖急停/故障/失联/超差等分支*/
static void status_glyph(uint8_t *px, char num)
{
    OLED_ShowChinese(*px, 0, num);
    *px = (uint8_t)(*px + 16);   /*每个字形 16px 宽*/
}

void OLED_ShowStatus(uint8_t st)
{
    uint8_t x;
    switch (st)
    {
    case OLED_ST_ESTOP:          /*已急停*/
        x = 128 - 48;
        status_glyph(&x, 35); status_glyph(&x, 37); status_glyph(&x, 39);
        break;
    case OLED_ST_SENSOR:         /*秤异常(字库 49/51"称重"保留未用)*/
        x = 128 - 48;
        status_glyph(&x, 67); status_glyph(&x, 53); status_glyph(&x, 55);
        break;
    case OLED_ST_OVERDOSE:       /*超差*/
        x = 128 - 32;
        status_glyph(&x, 61); status_glyph(&x, 63);
        break;
    case OLED_ST_UNDERDOSE:      /*欠差*/
        x = 128 - 32;
        status_glyph(&x, 65); status_glyph(&x, 63);
        break;
    case OLED_ST_PEERLOST:       /*F4 失联:F/4 为 ASCII 字形,失联用新字库*/
        x = 128 - 48;
        OLED_ShowChar(x, 0, 'F');
        OLED_ShowChar((uint8_t)(x + 8), 0, '4');
        x = (uint8_t)(x + 16);
        status_glyph(&x, 45); status_glyph(&x, 47);
        break;
    case OLED_ST_RUN:            /*运行中*/
        x = 128 - 48;
        status_glyph(&x, 17); status_glyph(&x, 19); status_glyph(&x, 21);
        break;
    case OLED_ST_DONE:           /*完成*/
        x = 128 - 32;
        status_glyph(&x, 57); status_glyph(&x, 59);
        break;
    default:                     /*待机*/
        x = 128 - 32;
        status_glyph(&x, 23); status_glyph(&x, 25);
        break;
    }
}
	