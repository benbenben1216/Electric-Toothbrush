// oled.h  
#ifndef __OLED_H  
#define __OLED_H  

#include "py32f0xx_hal.h"  


// 定义OLED的I2C地址（默认0x78）  
#define OLED_ADDRESS 0x78  

// 函数声明  
void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowString(uint8_t x, uint8_t y, char* str);

#endif  