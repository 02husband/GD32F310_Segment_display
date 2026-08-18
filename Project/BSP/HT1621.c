#include "HT1621.h"
#include "systick.h"


/* 引脚定义 */
#define HT1621_CS_PORT      GPIOA
#define HT1621_CS_PIN       GPIO_PIN_2

#define HT1621_DATA_PORT    GPIOA
#define HT1621_DATA_PIN     GPIO_PIN_4

#define HT1621_WR_PORT      GPIOA
#define HT1621_WR_PIN       GPIO_PIN_3

/* 控制宏 */
#define LCD_CS_0()   gpio_bit_reset(HT1621_CS_PORT, HT1621_CS_PIN)
#define LCD_CS_1()   gpio_bit_set(HT1621_CS_PORT, HT1621_CS_PIN)
#define LCD_DATA_0() gpio_bit_reset(HT1621_DATA_PORT, HT1621_DATA_PIN)
#define LCD_DATA_1() gpio_bit_set(HT1621_DATA_PORT, HT1621_DATA_PIN)
#define LCD_WR_0()   gpio_bit_reset(HT1621_WR_PORT, HT1621_WR_PIN)
#define LCD_WR_1()   gpio_bit_set(HT1621_WR_PORT, HT1621_WR_PIN)

/* 命令宏 (已根据手册修正) */
#define COMMAND_CODE       0x80    // 100
#define WRITE_DATA_CODE    0xA0    // 101
#define SYS_EN             0x02    // 系统振荡器开启 (修正)
#define BIAS_COM           0x52    // 1/3偏压, 4COM (请根据实际屏修改)
#define LCD_ON             0x06    // 开启 LCD 偏压
#define TIMER_DIS          0x08    // 关闭时基输出
#define WDT_DIS            0x0A    // 关闭看门狗
#define LCD_OFF            0x04    // 关闭 LCD 偏压
#define RC_256             0x18

/* 约 4μs 延时 (8MHz 主频下) */
static void delay_4us(void) {
    uint32_t i;
    for (i = 0; i < 3; i++) {
        __NOP();
    }
}

/* GPIO 初始化 */
void ht1621_gpio_init(void) {
    rcu_periph_clock_enable(RCU_GPIOA);

    gpio_mode_set(HT1621_CS_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, HT1621_CS_PIN);
    gpio_output_options_set(HT1621_CS_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, HT1621_CS_PIN);

    gpio_mode_set(HT1621_DATA_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, HT1621_DATA_PIN);
    gpio_output_options_set(HT1621_DATA_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, HT1621_DATA_PIN);

    gpio_mode_set(HT1621_WR_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, HT1621_WR_PIN);
    gpio_output_options_set(HT1621_WR_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, HT1621_WR_PIN);

    LCD_CS_1();
    LCD_DATA_1();
    LCD_WR_1();
}

/* 发送多位数据 (高位在前) */
void write_bit_ht1621(uint8_t data, uint8_t num) {
    uint8_t i;
    for (i = 0; i < num; i++) {
        LCD_WR_0();
        if (data & 0x80)
            LCD_DATA_1();
        else
            LCD_DATA_0();
        delay_4us();
        LCD_WR_1();
        delay_4us();
        data <<= 1;
    }
    LCD_WR_1();
}

/* 发送命令 */
void write_cmd_ht1621(uint8_t cmd) {
    LCD_CS_0();
    delay_4us();
    write_bit_ht1621(COMMAND_CODE, 4);   // 3位命令 ID
    write_bit_ht1621(cmd, 8);
    delay_4us();
    LCD_CS_1();
}

/* 写数据到 RAM (修正数据移位) */
void write_ht1621(uint8_t addr, uint8_t data) {
    LCD_CS_0();
    delay_4us();
    write_bit_ht1621(WRITE_DATA_CODE, 3);    // 3位数据 ID
    write_bit_ht1621(addr << 2, 6);          // 6位地址
    write_bit_ht1621( data , 8);          // 4位数据 (左移到高4位)
	delay_4us();
    LCD_CS_1();
}

void write_ht1621_other(uint8_t addr, uint8_t data) {
    LCD_CS_0();
	delay_4us();
    write_bit_ht1621(WRITE_DATA_CODE, 3);
    write_bit_ht1621(addr << 2, 6);
    write_bit_ht1621((data << 4), 4);       // 实际有效数据 4 位，只发 4 位即可
	delay_4us();
    LCD_CS_1();
}

/* 关闭显示 */
void lcd_off(void) {
    write_cmd_ht1621(LCD_OFF);
}

/* 开启显示 */
void lcd_on(void) {
    write_cmd_ht1621(LCD_ON);
}

/* 全屏点亮 */
void ht1621_all_on(uint8_t num) {
    uint8_t i;
    uint8_t addr = 0x00;
    for (i = 0; i < num; i++) {
        write_ht1621(addr, 0xFF);   // 0x0F 低4位全1，点亮该SEG所有COM
        addr += 2;                  // 隔2个地址写一次(根据您的屏地址分布)
    }
//	if(addr)
}

/* 全屏熄灭 */
void ht1621_all_off(uint8_t num) {
    uint8_t i;
    uint8_t addr = 0;
    for (i = 0; i < num; i++) {
        write_ht1621(addr, 0x00);
        addr += 2;
    }
}

/* 初始化 HT1621 */
void ht1621_init(void) {
    ht1621_gpio_init();
	delay_1ms(1000);
    write_cmd_ht1621(SYS_EN);        // 系统振荡器使能
    write_cmd_ht1621(BIAS_COM);      // 偏压/COM 配置
	write_cmd_ht1621(LCD_ON);                        // 打开显示
    write_cmd_ht1621(TIMER_DIS);     // 关闭时基(可选)
    write_cmd_ht1621(WDT_DIS);       // 关闭看门狗(可选)
	write_cmd_ht1621(RC_256);
}
