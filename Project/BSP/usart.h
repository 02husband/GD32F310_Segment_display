#ifndef __USART_H__
#define __USART_H__


#include "gd32f3x0.h"
#include <stdio.h>

#define SERIAL_RX_PACKET_SIZE   22   /* 数据区字节数，不含2字节帧头 */
extern uint8_t Serial_TxPacket[4];
extern uint8_t Serial_RxPacket[SERIAL_RX_PACKET_SIZE];
#define UART_RX_BUF_SIZE  128

void usart0_init(uint32_t baudrate);
void usart0_send_byte(uint8_t data);
void usart0_send_string(const char *str);
uint8_t Serial_GetRxFlag(void);

#endif
