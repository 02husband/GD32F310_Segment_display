#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#include "gd32f3x0.h"
#include <stdint.h>

/* 七段码表 */
extern const char num[];       // 0~9 普通码表
extern const char spec_num[];  // 0~9 带小数点/特殊标记的码表

/* 数据接收标志位（显示函数判断用） */
extern uint8_t data_received;

/* 通用数码管显示 */
void show_COMMONdigi(uint16_t raw_data);
void show_NORMALdigi(float value);

/* 功率因数显示（左上带Pac(PF)） */
void show_PF_Pacdigi(float raw_data);

/* Pac 侧显示函数 */
void display_pac_v_auto(float value);    // Pac 电压（带V标志）
void display_pac_auto(float value);      // Pac 电流/频率（通用）
void display_pac_kW_auto(float value);   // Pac 功率 kW（两位小数）

/* Ppv 侧显示函数 */
void display_ppv_v_auto(float value);    // Ppv 电压（带V标志）
void display_ppv_auto(float value);      // Ppv 电流（通用）
void display_ppv_kW_auto(float value);   // Ppv 功率 kW（两位小数）

#endif /* __DISPLAY_H__ */
