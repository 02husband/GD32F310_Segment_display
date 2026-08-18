#ifndef __HT1621_H__
#define __HT1621_H__

#include "gd32f3x0.h"



void ht1621_gpio_init(void);
void ht1621_init(void);
void write_bit_ht1621(uint8_t data, uint8_t num);
void write_cmd_ht1621(uint8_t cmd);
void write_ht1621(uint8_t addr, uint8_t data);
void write_ht1621_other(uint8_t addr, uint8_t data);
void lcd_off(void);
void lcd_on(void);
void ht1621_all_on(uint8_t num);
void ht1621_all_off(uint8_t num);

#endif
