#include "Display.h"
#include "HT1621.h"

const char num[] = {0x5F, 0x06, 0x3D, 0x2F, 0x66, 0x6B, 0x7B, 0x0E, 0x7F, 0x6F};
const char spec_num[] = {0xDF, 0x86, 0xBD, 0xAF, 0xE6, 0xEB, 0xFB, 0x8E, 0xFF, 0xEF};

uint8_t data_received = 0;

void show_COMMONdigi(uint16_t raw_data)
{
    if (raw_data > 99) raw_data = 99;
    uint8_t gewei, xiaoshuwei;
    gewei = (raw_data / 10) % 10;
    xiaoshuwei = raw_data % 10;
    write_ht1621(0, 0x00);
    write_ht1621(2, 0x00);
    write_ht1621(4, num[gewei]);
    write_ht1621(6, num[xiaoshuwei]);
}

void show_NORMALdigi(float value)
{
    if (data_received == 0)
    {
        write_ht1621_other(9, 0x02);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x00);
        write_ht1621(4, 0x00);
        write_ht1621(6, num[0]);
        return;
    }

    if (value < 0.0f) value = 0.0f;
    if (value > 999.9f) value = 999.9f;

    uint16_t scaled = (uint16_t)(value * 10.0f + 0.5f);
    uint32_t int_part = scaled / 10;
    uint32_t dec_part = scaled % 10;

    if (int_part < 10)
    {
        write_ht1621_other(9, 0x06);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x00);
        write_ht1621(4, num[int_part]);
        write_ht1621(6, num[dec_part]);
    }
    else if (int_part < 100)
    {
        uint8_t tens = (int_part / 10) % 10;
        uint8_t ones = int_part % 10;
        write_ht1621_other(9, 0x06);
        write_ht1621(0, 0x00);
        write_ht1621(2, num[tens]);
        write_ht1621(4, num[ones]);
        write_ht1621(6, num[dec_part]);
    }
    else
    {
        uint8_t hundreds = (int_part / 100) % 10;
        uint8_t tens = (int_part / 10) % 10;
        uint8_t ones = int_part % 10;
        write_ht1621_other(9, 0x06);
        write_ht1621(0, num[hundreds]);
        write_ht1621(2, num[tens]);
        write_ht1621(4, num[ones]);
        write_ht1621(6, num[dec_part]);
    }
}

void show_PF_Pacdigi(float raw_data)
{
    if (raw_data < 0) raw_data = 0;
    if (raw_data > 1.0f) raw_data = 1.0f;
    uint8_t gewei, shiwei, xiaoshuwei;
    int temp = (int)(raw_data * 100 + 0.5f);
    shiwei = (temp / 100) % 10;
    gewei = (temp / 10) % 10;
    xiaoshuwei = temp % 10;
    write_ht1621(0, 0x80);
    write_ht1621(2, spec_num[shiwei]);
    write_ht1621(4, num[gewei]);
    write_ht1621(6, spec_num[xiaoshuwei]);
}

void display_pac_v_auto(float value)
{
    if (!data_received)
    {
        write_ht1621_other(9, 0x08);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x80);
        write_ht1621(4, 0x80);
        write_ht1621(6, num[0]);
        return;
    }

    if (value < 0.0f) value = 0.0f;
    if (value > 999.9f) value = 999.9f;

    uint16_t scaled = (uint16_t)(value * 10.0f + 0.5f);
    uint32_t int_part = scaled / 10;
    uint32_t dec_part = scaled % 10;

    if (int_part < 10)
    {
        write_ht1621_other(9, 0x0C);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x80);
        write_ht1621(4, spec_num[int_part]);
        write_ht1621(6, num[dec_part]);
    }
    else if (int_part < 100)
    {
        uint8_t tens = (int_part / 10) % 10;
        uint8_t ones = int_part % 10;
        write_ht1621_other(9, 0x0C);
        write_ht1621(0, 0x00);
        write_ht1621(2, spec_num[tens]);
        write_ht1621(4, spec_num[ones]);
        write_ht1621(6, num[dec_part]);
    }
    else
    {
        uint8_t hundreds = (int_part / 100) % 10;
        uint8_t tens = (int_part / 10) % 10;
        uint8_t ones = int_part % 10;
        write_ht1621_other(9, 0x0C);
        write_ht1621(0, num[hundreds]);
        write_ht1621(2, spec_num[tens]);
        write_ht1621(4, spec_num[ones]);
        write_ht1621(6, num[dec_part]);
    }
}

void display_pac_auto(float value)
{
    if (!data_received)
    {
        write_ht1621_other(9, 0x08);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x80);
        write_ht1621(4, 0x00);
        write_ht1621(6, num[0]);
        return;
    }

    if (value < 0.0f) value = 0.0f;
    if (value > 999.9f) value = 999.9f;

    uint16_t scaled = (uint16_t)(value * 10.0f + 0.5f);
    uint8_t int_part = scaled / 10;
    uint8_t dec_part = scaled % 10;

    if (int_part < 10)
    {
        write_ht1621_other(9, 0x0C);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x80);
        write_ht1621(4, num[int_part]);
        write_ht1621(6, num[dec_part]);
    }
    else if (int_part < 100)
    {
        uint8_t tens = (int_part / 10) % 10;
        uint8_t ones = int_part % 10;
        write_ht1621_other(9, 0x0C);
        write_ht1621(0, 0x00);
        write_ht1621(2, spec_num[tens]);
        write_ht1621(4, num[ones]);
        write_ht1621(6, num[dec_part]);
    }
    else
    {
        uint8_t hundreds = (int_part / 100) % 10;
        uint8_t tens = (int_part / 10) % 10;
        uint8_t ones = int_part % 10;
        write_ht1621_other(9, 0x0C);
        write_ht1621(0, num[hundreds]);
        write_ht1621(2, spec_num[tens]);
        write_ht1621(4, num[ones]);
        write_ht1621(6, num[dec_part]);
    }
}

void display_pac_kW_auto(float value)
{
    if (!data_received)
    {
        write_ht1621_other(9, 0x08);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x80);
        write_ht1621(4, 0x00);
        write_ht1621(6, num[0]);
        return;
    }

    if (value < 0.0f) value = 0.0f;
    if (value > 99.99f) value = 99.99f;

    uint16_t scaled = (uint16_t)(value * 100.0f + 0.5f);
    uint16_t raw_hz = scaled / 100;

    uint8_t tens = (scaled / 1000) % 10;
    uint8_t ones = (scaled / 100) % 10;
    uint8_t dec1 = (scaled / 10) % 10;
    uint8_t dec2 = scaled % 10;

    if (raw_hz < 10)
    {
        write_ht1621_other(9, 0x08);
        write_ht1621(0, 0x00);
        write_ht1621(2, spec_num[ones]);
        write_ht1621(4, num[dec1]);
        write_ht1621(6, spec_num[dec2]);
    }
    else if (raw_hz < 100)
    {
        write_ht1621_other(9, 0x08);
        write_ht1621(0, num[tens]);
        write_ht1621(2, spec_num[ones]);
        write_ht1621(4, num[dec1]);
        write_ht1621(6, spec_num[dec2]);
    }
}

void display_ppv_v_auto(float value)
{
    if (data_received == 0)
    {
        write_ht1621_other(9, 0x01);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x00);
        write_ht1621(4, 0x80);
        write_ht1621(6, num[0]);
        return;
    }

    if (value < 0.0f) value = 0.0f;
    if (value > 999.9f) value = 999.9f;

    uint16_t scaled = (uint16_t)(value * 10.0f + 0.5f);
    uint32_t int_part = scaled / 10;
    uint32_t dec_part = scaled % 10;

    if (int_part < 10)
    {
        write_ht1621_other(9, 0x05);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x00);
        write_ht1621(4, spec_num[int_part]);
        write_ht1621(6, num[dec_part]);
    }
    else if (int_part < 100)
    {
        uint8_t tens = (int_part / 10) % 10;
        uint8_t ones = int_part % 10;
        write_ht1621_other(9, 0x05);
        write_ht1621(0, 0x00);
        write_ht1621(2, num[tens]);
        write_ht1621(4, spec_num[ones]);
        write_ht1621(6, num[dec_part]);
    }
    else
    {
        uint8_t hundreds = (int_part / 100) % 10;
        uint8_t tens = (int_part / 10) % 10;
        uint8_t ones = int_part % 10;
        write_ht1621_other(9, 0x05);
        write_ht1621(0, num[hundreds]);
        write_ht1621(2, num[tens]);
        write_ht1621(4, spec_num[ones]);
        write_ht1621(6, num[dec_part]);
    }
}

void display_ppv_auto(float value)
{
    if (!data_received)
    {
        write_ht1621_other(9, 0x01);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x00);
        write_ht1621(4, 0x00);
        write_ht1621(6, num[0]);
        return;
    }

    if (value < 0.0f) value = 0.0f;
    if (value > 999.9f) value = 999.9f;

    uint16_t scaled = (uint16_t)(value * 10.0f + 0.5f);
    uint8_t int_part = scaled / 10;
    uint8_t dec_part = scaled % 10;

    if (int_part < 10)
    {
        write_ht1621_other(9, 0x05);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x00);
        write_ht1621(4, num[int_part]);
        write_ht1621(6, num[dec_part]);
    }
    else if (int_part < 100)
    {
        uint8_t tens = (int_part / 10) % 10;
        uint8_t ones = int_part % 10;
        write_ht1621_other(9, 0x05);
        write_ht1621(0, 0x00);
        write_ht1621(2, num[tens]);
        write_ht1621(4, num[ones]);
        write_ht1621(6, num[dec_part]);
    }
    else
    {
        uint8_t hundreds = (int_part / 100) % 10;
        uint8_t tens = (int_part / 10) % 10;
        uint8_t ones = int_part % 10;
        write_ht1621_other(9, 0x05);
        write_ht1621(0, num[hundreds]);
        write_ht1621(2, num[tens]);
        write_ht1621(4, num[ones]);
        write_ht1621(6, num[dec_part]);
    }
}

void display_ppv_kW_auto(float value)
{
    if (!data_received)
    {
        write_ht1621_other(9, 0x01);
        write_ht1621(0, 0x00);
        write_ht1621(2, 0x00);
        write_ht1621(4, 0x00);
        write_ht1621(6, num[0]);
        return;
    }

    if (value < 0.0f) value = 0.0f;
    if (value > 99.99f) value = 99.99f;

    uint16_t scaled = (uint16_t)(value * 100.0f + 0.5f);
    uint16_t raw_hz = scaled / 100;

    uint8_t tens = (scaled / 1000) % 10;
    uint8_t ones = (scaled / 100) % 10;
    uint8_t dec1 = (scaled / 10) % 10;
    uint8_t dec2 = scaled % 10;

    if (raw_hz < 10)
    {
        write_ht1621_other(9, 0x01);
        write_ht1621(0, 0x00);
        write_ht1621(2, num[ones]);
        write_ht1621(4, num[dec1]);
        write_ht1621(6, spec_num[dec2]);
    }
    else if (raw_hz < 100)
    {
        write_ht1621_other(9, 0x01);
        write_ht1621(0, num[tens]);
        write_ht1621(2, num[ones]);
        write_ht1621(4, num[dec1]);
        write_ht1621(6, spec_num[dec2]);
    }
}
