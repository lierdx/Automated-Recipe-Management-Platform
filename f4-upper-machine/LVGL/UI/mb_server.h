/**
 * @file mb_server.h
 * @brief Modbus TCP server (port 502) — exposes the batching state to LAN clients.
 *
 * 寄存器映射（Holding Registers，16bit）：
 *   只读：0x0001 状态字(0待机/1运行/2完成/3超差/4欠差/5急停/6称重异常/7主控失联/8F1失联)
 *         0x0002 当前料号(1~3)  0x0003 故障码  0x0004 皮重g  0x0005 漂移0.1g
 *         0x0010~12 各料累计g   0x0013 总累计g
 *   读写：0x0020~22 各料目标g(1~9999)   0x0030~38 参数p:1~9   0x0100 命令(1启动/2停止/3急停)
 *
 * 线程契约：独立任务内运行，只调用 App_* API（快照 + 命令队列），
 *          不触碰 LVGL 与 USART3；命令写入经队列由 connetF1Task 发送。
 */

#ifndef MB_SERVER_H
#define MB_SERVER_H

#ifdef __cplusplus
extern "C" {
#endif

/* FreeRTOS 任务入口（freertos.c 中 osThreadNew） */
void MBServer_Task(void *argument);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /* MB_SERVER_H */
