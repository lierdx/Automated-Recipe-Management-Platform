/**
  ******************************************************************************
  * @file       bsp_touch.c
  * @author     MyStudy
  * @version    V1.0.0
  * @date       2026-06-02
  * @brief      XPT2046 触摸控制驱动（GPIO 模拟 SPI）
  ******************************************************************************
  * @attention  使用说明：
  *             1. XPT2046 SPI: CLK(PB0), MOSI(PF11), MISO(PB2), CS(PC13), PEN(PB1)
  *             2. 使用 DWT_Delay_us 替代原 delay_us
  *             3. 未使用 EEPROM 校准，默认 xfac=1.0 yfac=1.0
  ******************************************************************************
  */

/********************************  头文件包含  ********************************/
#include "bsp_touch.h"		// 驱动模块自己的接口
#include "bsp_lcd.h"        // LCD 颜色宏定义


/*********************************  全局变量  *********************************/
TouchDevStruct tp_dev = {
    BSP_Touch_Init,  // init 函数
    BSP_Touch_Scan,  // scan 函数
    {0},             // x[CT_MAX_TOUCH]
    {0},             // y[CT_MAX_TOUCH]
    0,               // sta
    1.0f,            // xfac 默认校准系数
    1.0f,            // yfac 默认校准系数
    0,               // xoff
    0,               // yoff
    0                // touchtype
};

// XPT2046 ADC 读取指令
// [原始版本] StdPeriph CMD_RDX=0XD0, CMD_RDY=0X90
static uint8_t CMD_RDX = 0xD0; // 读取 X 位置
static uint8_t CMD_RDY = 0x90; // 读取 Y 位置



/* Local microsecond delay using Cortex-M4 DWT.
 * This keeps the touch driver independent from the old bsp_dwt module. */
static void TP_DWT_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

static void DWT_Delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = (SystemCoreClock / 1000000U) * us;
    while ((uint32_t)(DWT->CYCCNT - start) < ticks) {
        __NOP();
    }
}

/*********************************  私有函数  *********************************/
static void BSP_Touch_GPIO_Init(void);
static void TP_Write_Byte(uint8_t num);
static uint16_t TP_Read_AD(uint8_t CMD);
static uint16_t TP_Read_XOY(uint8_t xy);
static uint8_t TP_Read_XY(uint16_t *x, uint16_t *y);
static uint8_t TP_Read_XY2(uint16_t *x, uint16_t *y);


/*****************************  GPIO初始化  *****************************/
/**
 * @brief  触摸屏 GPIO 初始化
 * @param  无
 * @retval 无
 * @note   [原始版本] StdPeriph GPIO_Init + 位带 PBin/PBout
 *         【修改】PB1/PB2 输入，PB0/PC13/PF11 输出
 */
static void BSP_Touch_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 1. 使能 GPIO 时钟
    // [原始版本] RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB|GPIOC|GPIOF, ENABLE)
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOF_CLK_ENABLE();

    // 2. PB1 (T_PEN), PB2 (T_MISO) → 输入上拉模式
    // [原始版本] GPIOB: Pin1|Pin2, Mode_IN, PuPd_UP
    GPIO_InitStruct.Pin   = GPIO_PIN_1 | GPIO_PIN_2;
    GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull  = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 3. PB0 (T_CLK) → 推挽输出
    GPIO_InitStruct.Pin   = GPIO_PIN_0;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 4. PC13 (T_CS) → 推挽输出
    GPIO_InitStruct.Pin   = GPIO_PIN_13;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // 5. PF11 (T_MOSI) → 推挽输出
    GPIO_InitStruct.Pin   = GPIO_PIN_11;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

    /* XPT2046 idle levels */
    HAL_GPIO_WritePin(TP_CS_Port, TP_CS_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(TP_SCK_Port, TP_SCK_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(TP_MOSI_Port, TP_MOSI_Pin, GPIO_PIN_SET);
}


/*****************************  SPI位脉冲操作  *****************************/
/**
 * @brief  向触摸IC写 1 byte
 * @param  num: 写入的数据
 * @retval 无
 * @note   [原始版本] TDIN=PBout(11), TCLK=PBout(0)
 *         【修改】HAL_GPIO_WritePin  + DWT_Delay_us 替代
 */
static void TP_Write_Byte(uint8_t num)
{
    uint8_t count;
    for (count = 0; count < 8; count++)
    {
        if (num & 0x80)
            HAL_GPIO_WritePin(TP_MOSI_Port, TP_MOSI_Pin, GPIO_PIN_SET);
        else
            HAL_GPIO_WritePin(TP_MOSI_Port, TP_MOSI_Pin, GPIO_PIN_RESET);
        num <<= 1;

        HAL_GPIO_WritePin(TP_SCK_Port, TP_SCK_Pin, GPIO_PIN_RESET);
        DWT_Delay_us(1);
        HAL_GPIO_WritePin(TP_SCK_Port, TP_SCK_Pin, GPIO_PIN_SET); // 上升沿有效
    }
}

/**
 * @brief  从触摸IC读取ADC值
 * @param  CMD: XPT2046指令
 * @retval 12位ADC值
 * @note   [原始版本] DOUT=PBin(2) 位带
 *         【修改】HAL_GPIO_ReadPin 替代
 */
static uint16_t TP_Read_AD(uint8_t CMD)
{
    uint8_t count;
    uint16_t Num = 0;

    HAL_GPIO_WritePin(TP_SCK_Port, TP_SCK_Pin, GPIO_PIN_RESET); // 先低时钟
    HAL_GPIO_WritePin(TP_MOSI_Port, TP_MOSI_Pin, GPIO_PIN_RESET); // 拉低数据输入
    HAL_GPIO_WritePin(TP_CS_Port, TP_CS_Pin, GPIO_PIN_RESET);  // 选中触摸IC

    TP_Write_Byte(CMD);       // 发送控制指令
    DWT_Delay_us(6);          // ADS7846 的转换时间最长为 6us

    HAL_GPIO_WritePin(TP_SCK_Port, TP_SCK_Pin, GPIO_PIN_RESET);
    DWT_Delay_us(1);
    HAL_GPIO_WritePin(TP_SCK_Port, TP_SCK_Pin, GPIO_PIN_SET); // 第1个时钟，清除BUSY
    DWT_Delay_us(1);
    HAL_GPIO_WritePin(TP_SCK_Port, TP_SCK_Pin, GPIO_PIN_RESET);

    for (count = 0; count < 16; count++) // 读出16位数据,只有高12位有效
    {
        Num <<= 1;
        HAL_GPIO_WritePin(TP_SCK_Port, TP_SCK_Pin, GPIO_PIN_RESET); // 下降沿有效
        DWT_Delay_us(1);
        HAL_GPIO_WritePin(TP_SCK_Port, TP_SCK_Pin, GPIO_PIN_SET);
        if (HAL_GPIO_ReadPin(TP_MISO_Port, TP_MISO_Pin))
            Num++;
    }
    Num >>= 4;       // 只有高12位有效
    HAL_GPIO_WritePin(TP_CS_Port, TP_CS_Pin, GPIO_PIN_SET); // 释放片选
    return Num;
}

/**
 * @brief  读取一个坐标值（x或y）+ 滤波
 * @param  xy: CMD_RDX(0xD0) 或 CMD_RDY(0x90)
 * @retval 滤波后的12位ADC值
 * @note   [原始版本] READ_TIMES=40, LOST_VAL=1 排序平均
 */
#define READ_TIMES  40  // 读取次数
#define LOST_VAL    1   // 丢弃次数
static uint16_t TP_Read_XOY(uint8_t xy)
{
    uint16_t i, j;
    uint16_t buf[READ_TIMES];
    uint32_t sum = 0;
    uint16_t temp;

    for (i = 0; i < READ_TIMES; i++)
        buf[i] = TP_Read_AD(xy);

    // 冒泡排序
    for (i = 0; i < READ_TIMES - 1; i++)
    {
        for (j = i + 1; j < READ_TIMES; j++)
        {
            if (buf[i] > buf[j])
            {
                temp = buf[i];
                buf[i] = buf[j];
                buf[j] = temp;
            }
        }
    }

    // 去掉最大和最小值后取平均
    sum = 0;
    for (i = LOST_VAL; i < READ_TIMES - LOST_VAL; i++)
        sum += buf[i];
    temp = sum / (READ_TIMES - 2 * LOST_VAL);
    return temp;
}

/**
 * @brief  双通道读取坐标（X+Y）
 * @param  x, y: 读取的坐标值
 * @retval 0-失败  1-成功
 */
static uint8_t TP_Read_XY(uint16_t *x, uint16_t *y)
{
    uint16_t xtemp, ytemp;

    xtemp = TP_Read_XOY(CMD_RDX);
    ytemp = TP_Read_XOY(CMD_RDY);

    *x = xtemp;
    *y = ytemp;
    return 1;
}

/**
 * @brief  增强滤波的双通道坐标读取
 * @param  x, y: 返回的坐标值
 * @retval 0-失败  1-成功
 * @note   两次读取偏差不能超过 ERR_RANGE=50
 */
#define ERR_RANGE  50  // 误差范围
static uint8_t TP_Read_XY2(uint16_t *x, uint16_t *y)
{
    uint16_t x1, y1;
    uint16_t x2, y2;
    uint8_t flag;

    flag = TP_Read_XY(&x1, &y1);
    if (flag == 0) return 0;
    flag = TP_Read_XY(&x2, &y2);
    if (flag == 0) return 0;

    if (((x2 <= x1 && x1 < x2 + ERR_RANGE) || (x1 <= x2 && x2 < x1 + ERR_RANGE))
     && ((y2 <= y1 && y1 < y2 + ERR_RANGE) || (y1 <= y2 && y2 < y1 + ERR_RANGE)))
    {
        *x = (x1 + x2) / 2;
        *y = (y1 + y2) / 2;
        return 1;
    }
    else
        return 0;
}


/*****************************  触摸屏扫描  *****************************/
/**
 * @brief  触摸屏扫描（在 LVGL vTaskGUI 中调用）
 * @param  tp: 0-屏幕扫描（校准变换）  1-物理扫描（原始ADC）
 * @retval 0-无触摸  1-有触摸
 * @note   [原始版本] TP_Scan StdPeriph 位带
 *         【修改】PEN 位判断换为 HAL_GPIO_ReadPin
 */
uint8_t BSP_Touch_Scan(uint8_t tp)
{
    // 判断触摸中断 (PEN) — 低电平有效
    if (HAL_GPIO_ReadPin(TP_PEN_Port, TP_PEN_Pin) == GPIO_PIN_RESET) // 有按键按下
    {
        if (tp)
        {
            TP_Read_XY2(&tp_dev.x[0], &tp_dev.y[0]); // 读取原始ADC
        }
        else if (TP_Read_XY2(&tp_dev.x[0], &tp_dev.y[0])) // 读取屏幕坐标
        {
            // 校准变换（ADC → LCD 坐标）
            tp_dev.x[0] = (uint16_t)(tp_dev.xfac * tp_dev.x[0] + tp_dev.xoff);
            tp_dev.y[0] = (uint16_t)(tp_dev.yfac * tp_dev.y[0] + tp_dev.yoff);
        }

        if ((tp_dev.sta & TP_PRES_DOWN) == 0) // 之前没有被按下
        {
            tp_dev.sta = TP_PRES_DOWN | TP_CATH_PRES; // 标记按下
            tp_dev.x[4] = tp_dev.x[0]; // 记录第一次按下时的坐标
            tp_dev.y[4] = tp_dev.y[0];
        }
    }
    else // 没有按下
    {
        if (tp_dev.sta & TP_PRES_DOWN) // 之前是被按下的
        {
            tp_dev.sta &= ~(1 << 7); // 标记当前松开
        }
        else
        {
            tp_dev.x[4] = 0;
            tp_dev.y[4] = 0;
            tp_dev.x[0] = 0xFFFF;
            tp_dev.y[0] = 0xFFFF;
        }
    }

    return tp_dev.sta & TP_PRES_DOWN; // 返回当前触摸状态
}


/*****************************  触摸屏初始化  *****************************/
/**
 * @brief  触摸屏初始化
 * @param  无
 * @retval 0-未校准  1-已校准
 * @note   当前版本使用默认校准值，不依赖EEPROM
 *         [原始版本] TP_Init StdPeriph + AT24CXX EEPROM 校准
 *         【修改】去掉EEPROM，使用默认校准值
 */
uint8_t BSP_Touch_Init(void)
{
    TP_DWT_Init();
    BSP_Touch_GPIO_Init();

    // 初次读取预热
    TP_Read_XY(&tp_dev.x[0], &tp_dev.y[0]);

    // 默认校准值（待后续调优）
    tp_dev.xfac = 1.0f;
    tp_dev.yfac = 1.0f;
    tp_dev.xoff = 0;
    tp_dev.yoff = 0;
    tp_dev.touchtype = 0; // 竖屏

    // [注] 若需精确校准，请按 ADC 值映射到 LCD 240x320
    // 若校准偏差较大，可参考原 TP_Adjust 函数进行四点校准

    return 0; // 未触发校准
}


/*******************************  源文件结束  *******************************/
