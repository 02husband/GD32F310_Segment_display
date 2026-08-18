#include "Protocol.h"
#include "usart.h"
#include "Display.h"

float Pac_V = 0;
float Pac_A = 0;
float Pac_kW = 0;
float Pac_Hz = 0;
float Pac_pf = 0;
float Ppv_V = 0;
float Ppv_A = 0;
float Ppv_kW = 0;
uint32_t INFOR = 0;
float INFOR_E = 0;
uint16_t Pac_pf_raw = 0;
uint8_t change_if = 0;

void update_pf_by_value(float value)
{
    if (value < 10.0f)
    {
        Pac_pf = 0.0f;
    }
    else if (value < 20.0f)
    {
        Pac_pf = 0.625f;
    }
    else if (value < 30.0f)
    {
        Pac_pf = 0.719f;
    }
    else if (value < 40.0f)
    {
        Pac_pf = 0.759f;
    }
    else if (value < 50.0f)
    {
        Pac_pf = 0.815f;
    }
    else if (value < 60.0f)
    {
        Pac_pf = 0.855f;
    }
    else if (value < 70.0f)
    {
        Pac_pf = 0.874f;
    }
    else if (value < 80.0f)
    {
        Pac_pf = 0.912f;
    }
    else if (value < 90.0f)
    {
        Pac_pf = 0.928f;
    }
    else if (value < 100.0f)
    {
        Pac_pf = 0.931f;
    }
    else if (value < 150.0f)
    {
        Pac_pf = 0.961f;
    }
    else if (value < 200.0f)
    {
        Pac_pf = 0.983f;
    }
    else
    {
        Pac_pf = 0.993f;
    }
}

uint8_t protocol_parse_packet(void)
{
    uint16_t calc_sum = 0xA5 + 0x00;
    for (uint8_t i = 0; i < 20; i++)
    {
        calc_sum += Serial_RxPacket[i];
    }
    calc_sum %= 65535;

    uint16_t rx_crc = ((uint16_t)Serial_RxPacket[20] << 8) | Serial_RxPacket[21];
    if (calc_sum != rx_crc)
    {
        return 0;
    }

    data_received = 1;
    uint16_t raw;
    uint32_t raw32;

    /* 0-1: Pac_P (×10) */
    raw = (Serial_RxPacket[0] << 8) | Serial_RxPacket[1];
    Pac_kW = raw / 1000.0f;
    Pac_pf_raw = Pac_kW * 1000;

    /* 2-3: Pac_V */
    raw = (Serial_RxPacket[2] << 8) | Serial_RxPacket[3];
    Pac_V = (float)raw;

    /* 4-5: Pac_I */
    raw = (Serial_RxPacket[4] << 8) | Serial_RxPacket[5];
    Pac_A = (float)raw / 10;

    /* 6-7: Pac_HZ (×10) */
    raw = (Serial_RxPacket[6] << 8) | Serial_RxPacket[7];
    Pac_Hz = raw / 100.0f;

    /* 8-9: Ppv_P (×10) */
    raw = (Serial_RxPacket[8] << 8) | Serial_RxPacket[9];
    Ppv_kW = raw / 1000.0f;

    /* 10-11: Ppv_V */
    raw = (Serial_RxPacket[10] << 8) | Serial_RxPacket[11];
    Ppv_V = (float)raw / 10;

    /* 12-13: Ppv_I */
    raw = (Serial_RxPacket[12] << 8) | Serial_RxPacket[13];
    Ppv_A = (float)raw / 10;

    /* 14-15: Infor */
    raw = (Serial_RxPacket[14] << 8) | Serial_RxPacket[15];
    INFOR = raw;
    if (INFOR > 99) INFOR = 99;

    /* 16-19: Infor_Eday (×100)，4字节大端 */
    raw32 = ((uint32_t)Serial_RxPacket[16] << 24) |
            ((uint32_t)Serial_RxPacket[17] << 16) |
            ((uint32_t)Serial_RxPacket[18] << 8)  |
             (uint32_t)Serial_RxPacket[19];
    INFOR_E = raw32 / 100.0f;

    return 1;
}

void protocol_init(void)
{
}
