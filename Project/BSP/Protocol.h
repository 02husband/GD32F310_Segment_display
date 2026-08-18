#ifndef __PROTOCOL_H__
#define __PROTOCOL_H__

#include "gd32f3x0.h"
#include <stdint.h>

/* 全局测量数据 */
extern float Pac_V;
extern float Pac_A;
extern float Pac_kW;
extern float Pac_Hz;
extern float Pac_pf;
extern uint16_t Pac_pf_raw;

extern float Ppv_V;
extern float Ppv_A;
extern float Ppv_kW;

extern uint32_t INFOR;
extern float INFOR_E;

extern uint8_t change_if;

/**
 * @brief  根据给定数值设置功率因数 Pac_pf
 * @param  value : 输入的数值（例如电压）
 * @retval 无
 */
void update_pf_by_value(float value);

/**
 * @brief  校验并解析串口数据包（Serial_RxPacket 22字节）
 * @retval 1 = 校验通过且解析成功，0 = 校验失败
 */
uint8_t protocol_parse_packet(void);

void protocol_init(void);

#endif /* __PROTOCOL_H__ */
