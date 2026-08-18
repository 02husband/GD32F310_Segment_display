#ifndef __Key_H__
#define __Key_H__

#include "gd32f3x0.h"

/* 按键引脚定义 */
#define BTN1_PORT    GPIOA        /* PA5 按钮 */
#define BTN1_PIN     GPIO_PIN_5

#define BTN2_PORT    GPIOA        /* PA7 按钮 */
#define BTN2_PIN     GPIO_PIN_7


/* 函数声明 */
void button_gpio_init(void);   /* 初始化两个按键的 GPIO */
uint8_t Key_GetNum(void);

#endif /* __BUTTON_H__ */
