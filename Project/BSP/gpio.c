#include "gpio.h"

/*!
    \brief      初始化控制蓝色LED、红色LED和背光灯的GPIO引脚
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void gpio_init(void)
{
    /* 使能GPIOA时钟 */
    rcu_periph_clock_enable(RCU_GPIOA);

    /* 配置蓝色LED引脚(PA0)为推挽输出 */
    gpio_mode_set(BLUE_LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, BLUE_LED_PIN);
    gpio_output_options_set(BLUE_LED_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, BLUE_LED_PIN);

    /* 配置红色LED引脚(PA1)为推挽输出 */
    gpio_mode_set(RED_LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, RED_LED_PIN);
    gpio_output_options_set(RED_LED_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, RED_LED_PIN);

    /* 配置背光灯引脚(PA6)为推挽输出 */
    gpio_mode_set(BACKLIGHT_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, BACKLIGHT_PIN);
    gpio_output_options_set(BACKLIGHT_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, BACKLIGHT_PIN);

    /* 初始状态全部关闭 */
    gpio_bit_reset(BLUE_LED_PORT, BLUE_LED_PIN);
    gpio_bit_reset(RED_LED_PORT, RED_LED_PIN);
    gpio_bit_reset(BACKLIGHT_PORT, BACKLIGHT_PIN);
}

/*!
    \brief      点亮蓝色LED
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void blue_led_on(void)
{
    gpio_bit_set(BLUE_LED_PORT, BLUE_LED_PIN);
}

/*!
    \brief      熄灭蓝色LED
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void blue_led_off(void)
{
    gpio_bit_reset(BLUE_LED_PORT, BLUE_LED_PIN);
}

/*!
    \brief      点亮红色LED
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void red_led_on(void)
{
    gpio_bit_set(RED_LED_PORT, RED_LED_PIN);
}

/*!
    \brief      熄灭红色LED
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void red_led_off(void)
{
    gpio_bit_reset(RED_LED_PORT, RED_LED_PIN);
}

/*!
    \brief      打开背光灯（U4负载）
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void backlight_on(void)
{
    gpio_bit_set(BACKLIGHT_PORT, BACKLIGHT_PIN);
}

/*!
    \brief      关闭背光灯（U4负载）
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void backlight_off(void)
{
    gpio_bit_reset(BACKLIGHT_PORT, BACKLIGHT_PIN);
}
