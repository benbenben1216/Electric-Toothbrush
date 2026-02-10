// oled.c  
#include "oled.h"  
#include "py32f0xx_hal_i2c.h"  

// I2C 句柄（需与主程序中初始化一致）  
extern I2C_HandleTypeDef hi2c;

// 向OLED发送命令或数据  
void OLED_WriteCmd(uint8_t cmd) {
    uint8_t buf[2] = { 0x00, cmd };  // 0x00 表示命令  
    HAL_I2C_Master_Transmit(&hi2c, OLED_ADDRESS, buf, 2, 100);
}

void OLED_WriteData(uint8_t data) {
    uint8_t buf[2] = { 0x40, data }; // 0x40 表示数据  
    HAL_I2C_Master_Transmit(&hi2c, OLED_ADDRESS, buf, 2, 100);
}

// OLED初始化（简化版）  
void OLED_Init(void) {
    // 初始化序列（参考SSD1306手册）  
    OLED_WriteCmd(0xAE); // 关闭显示  
    OLED_WriteCmd(0xD5); // 设置显示时钟分频  
    OLED_WriteCmd(0x80);
    OLED_WriteCmd(0xA8); // 设置多路复用率  
    OLED_WriteCmd(0x3F);
    OLED_WriteCmd(0x20); // 设置内存地址模式  
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0x8D); // 电荷泵设置  
    OLED_WriteCmd(0x14);
    OLED_WriteCmd(0xAF); // 开启显示  
}

// 显示字符串（需实现字库，此处为示例）  
void OLED_ShowString(uint8_t x, uint8_t y, char* str) {
    // 实现字符显示逻辑（可参考开源代码填充）  
}