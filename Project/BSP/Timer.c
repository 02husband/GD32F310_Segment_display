#include "Timer.h"

volatile uint8_t led_toggle = 0;
static uint16_t led_tick = 0;
uint8_t pac_tick_counter = 0;
uint8_t ppv_tick_counter = 0;
uint8_t timer2_flag = 0;
uint8_t Pac_flag = 0;
uint8_t Ppv_flag = 0;

/* 由 AppControl 模块管理的业务变量 */
extern int16_t KeyNum;
extern uint8_t screen_off;
extern uint16_t idle_timer;

/**
 * @brief  使用 TIMER2 产生 20ms 定时中断
 *         系统主频必须为 72MHz。
 *         预分频值 = 7199 -> 72MHz / 7200 = 10kHz
 *         自动重载 = 199  -> 10kHz / 200 = 50Hz (20ms)
 */
void timer2_init(void)
{
    rcu_periph_clock_enable(RCU_TIMER2);
    timer_deinit(TIMER2);

    timer_parameter_struct timer_initpara;
    timer_initpara.prescaler         = 7199;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 199;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER2, &timer_initpara);

    timer_interrupt_enable(TIMER2, TIMER_INT_UP);
    timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);

    nvic_irq_enable(TIMER2_IRQn, 1, 0);

    timer_enable(TIMER2);
}

/**
 * @brief  TIMER2 中断服务函数 (每 20ms 触发一次)
 */
void TIMER2_IRQHandler(void)
{
    if (timer_interrupt_flag_get(TIMER2, TIMER_INT_FLAG_UP) != RESET) {
        timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
        timer2_flag = 1;

        /* 根据当前模式，只让对应的轮播计时器累加 */
        if (KeyNum == 0) {
            pac_tick_counter++;
            if (pac_tick_counter >= 100) {
                pac_tick_counter = 0;
                Pac_flag++;
                if (Pac_flag > 3) Pac_flag = 0;
            }
        } else if (KeyNum == 2) {
            ppv_tick_counter++;
            if (ppv_tick_counter >= 100) {
                ppv_tick_counter = 0;
                Ppv_flag++;
                if (Ppv_flag > 2) Ppv_flag = 0;
            }
        }
    }

    led_tick++;
    if (led_tick >= 25) {
        led_tick = 0;
        led_toggle = !led_toggle;
    }

    if (screen_off == 0) {
        idle_timer++;
        if (idle_timer >= 6000) {
            idle_timer = 0;
            screen_off = 1;
        }
    }
}
