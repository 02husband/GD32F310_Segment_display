#ifndef __TIMER_H__
#define __TIMER_H__

#include "gd32f3x0.h"
#include <stdint.h>

/* LED 闪烁状态（每500ms翻转一次） */
extern volatile uint8_t led_toggle;
extern uint8_t timer2_flag;

/* 轮播计数器与标志（外部 AppControl 使用并管理） */
extern uint8_t pac_tick_counter;
extern uint8_t ppv_tick_counter;
extern uint8_t Pac_flag;
extern uint8_t Ppv_flag;

/* 初始化 TIMER2 为 20ms 周期中断 */
void timer2_init(void);

#endif /* __TIMER_H__ */
