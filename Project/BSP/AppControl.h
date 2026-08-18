#ifndef __APP_CONTROL_H__
#define __APP_CONTROL_H__

#include "gd32f3x0.h"
#include <stdint.h>

/* 按键与状态变量 */
extern int16_t KeyNum;
extern uint8_t screen_off;
extern uint16_t idle_timer;

/* 硬件初始化（LED + 按键） */
void app_hw_init(void);

/* LED 状态更新（根据 INFOR 故障等级和 Pac_kW 并网状态） */
void update_led_status(void);

/* 息屏超时检测 + 唤醒处理（阻塞式等待按键唤醒） */
void check_screen_timeout(void);

/**
 * @brief  按键模式识别 + 对应页面显示刷新
 *         包含：按键变化时复位轮播标志、Pac/Ppv 模式下的子项轮播切换、
 *               PF/故障信息/发电量等各页面的显示调用
 */
void app_process_key_and_display(void);

#endif /* __APP_CONTROL_H__ */
