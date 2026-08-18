#include "usart.h"


uint8_t Serial_RxFlag = 0;
uint8_t Serial_RxPacket[SERIAL_RX_PACKET_SIZE];

static volatile uint8_t serial_rx_data = 0;
static volatile uint8_t serial_rx_flag = 0;

void usart0_init(uint32_t baudrate)
{
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_USART0);

    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_9);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);
    gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_9);

    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_10);
    gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_10);

    usart_deinit(USART0);
    usart_baudrate_set(USART0, baudrate);
    usart_word_length_set(USART0, USART_WL_8BIT);
    usart_parity_config(USART0, USART_PM_NONE);
    usart_stop_bit_set(USART0, USART_STB_1BIT);
    usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
    usart_receive_config(USART0, USART_RECEIVE_ENABLE);
    usart_enable(USART0);

    usart_interrupt_enable(USART0, USART_INT_RBNE);
    nvic_irq_enable(USART0_IRQn, 2, 0);
}


void usart0_send_byte(uint8_t data)
{
    usart_data_transmit(USART0, data);
	while (usart_flag_get(USART0, USART_FLAG_TBE) == RESET);
}

void usart0_send_string(const char *str)
{
    while (*str) usart0_send_byte(*str++);
}


uint8_t Serial_GetRxFlag(void)
{
    if (Serial_RxFlag == 1) {
        Serial_RxFlag = 0;
        return 1;
    }
    return 0;
}
/**
 * @brief USART0 中断服务函数
 *        状态机接收固定格式数据包：帧头 A0 00 + 22字节数据
 */
void USART0_IRQHandler(void)
{
    static uint8_t rx_state = 0;       /* 状态机状态 */
    static uint8_t rx_index = 0;       /* 当前接收数据索引 */
    if (usart_interrupt_flag_get(USART0, USART_INT_FLAG_RBNE) != RESET) {
        uint8_t rx_data = (uint8_t)usart_data_receive(USART0);
        switch (rx_state) {
            case 0:                     /* 等待第一个帧头 0xA0 */
                if (rx_data == 0xA5) {
                    rx_state = 1;
                }
                break;
            case 1:                     /* 等待第二个帧头 0x00 */
                if (rx_data == 0x00) {
                    rx_state = 2;
                    rx_index = 0;
                } else {
                    rx_state = 0;       /* 错误，重新等待帧头 */
                }
                break;
            case 2:                     /* 接收 22 字节数据 */
                Serial_RxPacket[rx_index] = rx_data;
                rx_index++;
                if (rx_index >= SERIAL_RX_PACKET_SIZE) {
                    rx_state = 0;       /* 收满一帧，状态复位 */
                    Serial_RxFlag = 1;  /* 置接收完成标志 */
                }
                break;
            default:
                rx_state = 0;
                break;
        }
    }
}

