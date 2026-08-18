#include "AppControl.h"
#include "gpio.h"
#include "Key.h"
#include "HT1621.h"
#include "Timer.h"
#include "Display.h"
#include "Protocol.h"

int16_t KeyNum;
static int16_t last_KeyNum = -1;
uint8_t screen_off = 0;
uint16_t idle_timer = 0;

void app_hw_init(void)
{
    gpio_init();
    button_gpio_init();
    blue_led_on();
    red_led_on();
    backlight_on();
}

void update_led_status(void)
{
    /* ========== 红色LED控制 ========== */
    if (INFOR >= 50) {
        red_led_on();
    }
    else if (INFOR >= 1 && INFOR <= 49) {
        if (led_toggle) {
            red_led_on();
        } else {
            red_led_off();
        }
    }
    else {
        red_led_off();
    }
    /* ========== 蓝色LED控制 ========== */
    if (Pac_kW > 0) {
        blue_led_on();
    }
    else {
        if (led_toggle) {
            blue_led_on();
        } else {
            blue_led_off();
        }
    }
}

void check_screen_timeout(void)
{
    if (screen_off) {
        lcd_off();
        while (screen_off) {
            KeyNum = Key_GetNum();
            if (KeyNum != last_KeyNum) {
                last_KeyNum = KeyNum;
                idle_timer = 0;
                screen_off = 0;
                lcd_on();
            }
        }
    }
}

void app_process_key_and_display(void)
{
    KeyNum = Key_GetNum();

    if (KeyNum != last_KeyNum) {
        if (KeyNum == 0) {
            pac_tick_counter = 0;
            Pac_flag = 0;
        } else if (KeyNum == 2) {
            ppv_tick_counter = 0;
            Ppv_flag = 0;
        }
        last_KeyNum = KeyNum;
    }

    switch (KeyNum) {
    case 0:
        switch (Pac_flag) {
        case 0:
            write_ht1621_other(8, 0x00);
            write_ht1621_other(10, 0x01);
            display_pac_kW_auto(Pac_kW);
            break;
        case 1:
            write_ht1621_other(8, 0x00);
            write_ht1621_other(10, 0x00);
            display_pac_v_auto(Pac_V);
            break;
        case 2:
            write_ht1621_other(8, 0x00);
            write_ht1621_other(9, 0x0C);
            write_ht1621_other(10, 0x08);
            display_pac_auto(Pac_A);
            break;
        case 3:
            write_ht1621_other(8, 0x00);
            write_ht1621_other(9, 0x0C);
            write_ht1621_other(10, 0x02);
            display_pac_auto(Pac_Hz);
            break;
        }
        break;

    case 1:
        Pac_flag = 0;
        write_ht1621_other(8, 0x00);
        write_ht1621_other(10, 0x00);
        write_ht1621_other(9, 0x08);
        show_PF_Pacdigi(Pac_pf);
        break;

    case 2:
        switch (Ppv_flag) {
        case 0:
            write_ht1621_other(8, 0x01);
            write_ht1621_other(10, 0x01);
            display_ppv_kW_auto(Ppv_kW);
            break;
        case 1:
            write_ht1621_other(8, 0x01);
            write_ht1621_other(10, 0x00);
            display_ppv_v_auto(Ppv_V);
            break;
        case 2:
            write_ht1621_other(8, 0x01);
            write_ht1621_other(10, 0x08);
            display_ppv_auto(Ppv_A);
            break;
        }
        break;

    case 3:
        write_ht1621_other(8, 0x02);
        write_ht1621_other(9, 0x02);
        write_ht1621_other(10, 0x00);
        show_COMMONdigi((uint16_t)INFOR);
        break;

    case 4:
        write_ht1621_other(8, 0x06);
        write_ht1621_other(10, 0x05);
        show_NORMALdigi(INFOR_E);
        break;
    }
}
