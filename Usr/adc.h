// adc.h  
#ifndef __ADC_H  
#define __ADC_H  

#include "py32f0xx_ll_rcc.h"    // 确保包含PY32F030的头文件  
#include "py32f0xx_ll_adc.h"  
#include "py32f0xx_ll_gpio.h"  
#include "py32f0xx_ll_bus.h"  

// 定义ADC通道对应的GPIO（以通道1为例，假设连接至PA1）  
#define ADC_CHANNEL          LL_ADC_CHANNEL_1  
#define ADC_GPIO_PORT        GPIOA  
#define ADC_GPIO_PIN         LL_GPIO_PIN_1  

// 函数声明  
void ADC_Init(void);  
uint16_t ADC_GetValue(void);  

#endif  

//// oled.h  
//#ifndef __OLED_H  
//#define __OLED_H  

//// 定义OLED的I2C地址（默认0x78）  
//#define OLED_ADDRESS 0x78


//// 函数声明  
//void OLED_Init(void);  
//void OLED_Clear(void);  
//void OLED_ShowString(uint8_t x, uint8_t y, char *str);  

//#endif  