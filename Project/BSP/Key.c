#include "Key.h"
#include "systick.h"


extern int8_t KeyNum;		//定义变量，默认键码值为0


void button_gpio_init(void)
{
    /* 使能 GPIOA 时钟 */
    rcu_periph_clock_enable(RCU_GPIOA);

    /* PA5（按钮1）上拉输入 */
    gpio_mode_set(BTN1_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, BTN1_PIN);
    /* PA7（按钮2）上拉输入 */
    gpio_mode_set(BTN2_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, BTN2_PIN);
}



uint8_t Key_GetNum(void)
{
	if (gpio_input_bit_get(BTN1_PORT, BTN1_PIN) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		delay_1ms(20);											//延时消抖
		while (gpio_input_bit_get(BTN1_PORT, BTN1_PIN) == 0);	//等待按键松手
		delay_1ms(20);											//延时消抖
		KeyNum --;												
	}
	
	if (gpio_input_bit_get(BTN2_PORT, BTN2_PIN) == 0)			//读PB11输入寄存器的状态，如果为0，则代表按键2按下
	{
		delay_1ms(20);											//延时消抖
		while (gpio_input_bit_get(BTN2_PORT, BTN2_PIN) == 0);	//等待按键松手
		delay_1ms(20);											//延时消抖
		KeyNum ++;												
	}
	
	if(KeyNum > 4)KeyNum = 0;
	if(KeyNum < 0)KeyNum = 4;
	
	return KeyNum;			//返回键码值，如果没有按键按下，所有if都不成立，则键码为默认值0
}


