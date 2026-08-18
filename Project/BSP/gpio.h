#ifndef __GPIO_H__
#define __GPIO_H__

#include "gd32f3x0.h"

/* 引脚定义 */
#define BLUE_LED_PORT   GPIOA          /* 蓝色LED控制端口 */
#define BLUE_LED_PIN    GPIO_PIN_0     /* 蓝色LED控制引脚 */

#define RED_LED_PORT    GPIOA          /* 红色LED控制端口 */
#define RED_LED_PIN     GPIO_PIN_1     /* 红色LED控制引脚 */

#define BACKLIGHT_PORT  GPIOA          /* 背光灯控制端口 */
#define BACKLIGHT_PIN   GPIO_PIN_6     /* 背光灯控制引脚 */

/* 函数声明 */
void gpio_init(void);
void blue_led_on(void);
void blue_led_off(void);
void red_led_on(void);
void red_led_off(void);
void backlight_on(void);
void backlight_off(void);

#endif 
