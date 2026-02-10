// adc.c  
#include "adc.h"  

void ADC_Init(void)  
{  
    // 1. 使能GPIO时钟  
    LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOA);  

    // 2. 配置GPIO为模拟输入模式  
    LL_GPIO_SetPinMode(ADC_GPIO_PORT, ADC_GPIO_PIN, LL_GPIO_MODE_ANALOG);  

    // 3. 使能ADC时钟  
    LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_ADC1);	

    // 4. ADC基本参数配置  
    LL_ADC_SetResolution(ADC1, LL_ADC_RESOLUTION_12B);     // 12位分辨率  
    LL_ADC_SetDataAlignment(ADC1, LL_ADC_DATA_ALIGN_RIGHT); // 数据右对齐  
    LL_ADC_SetSamplingTimeCommonChannels(ADC1, LL_ADC_SAMPLINGTIME_239CYCLES_5); // 采样时间  

    // 5. 校准ADC（必须步骤）  
    LL_ADC_Enable(ADC1);  
    while (LL_ADC_IsEnabled(ADC1) == 0);          // 等待ADC使能完成  
    LL_ADC_StartCalibration(ADC1);                // 启动校准  
    while (LL_ADC_IsCalibrationOnGoing(ADC1));    // 等待校准完成  
}  

uint16_t ADC_GetValue(void)  
{  
    // 1. 启动ADC转换  
    LL_ADC_REG_StartConversion(ADC1);  

    // 2. 等待转换完成  
    while (!LL_ADC_IsActiveFlag_EOC(ADC1));  

    // 3. 清除转换完成标志  
    LL_ADC_ClearFlag_EOC(ADC1);  

    // 4. 返回转换结果  
    return LL_ADC_REG_ReadConversionData12(ADC1);  
}  


//// oled.c  
//#include "oled.h"  
//#include "py32f0xx_hal_i2c.h"  

//// I2C 句柄（需与主程序中初始化一致）  
//extern I2C_HandleTypeDef hi2c;  

//// 向OLED发送命令或数据  
//void OLED_WriteCmd(uint8_t cmd) {  
//    uint8_t buf[2] = {0x00, cmd};  // 0x00 表示命令  
//    HAL_I2C_Master_Transmit(&hi2c, OLED_ADDRESS, buf, 2, 100);  
//}  

//void OLED_WriteData(uint8_t data) {  
//    uint8_t buf[2] = {0x40, data}; // 0x40 表示数据  
//    HAL_I2C_Master_Transmit(&hi2c, OLED_ADDRESS, buf, 2, 100);  
//}  

//// OLED初始化（简化版）  
//void OLED_Init(void) {  
//    // 初始化序列（参考SSD1306手册）  
//    OLED_WriteCmd(0xAE); // 关闭显示  
//    OLED_WriteCmd(0xD5); // 设置显示时钟分频  
//    OLED_WriteCmd(0x80);  
//    OLED_WriteCmd(0xA8); // 设置多路复用率  
//    OLED_WriteCmd(0x3F);  
//    OLED_WriteCmd(0x20); // 设置内存地址模式  
//    OLED_WriteCmd(0x00);  
//    OLED_WriteCmd(0x8D); // 电荷泵设置  
//    OLED_WriteCmd(0x14);  
//    OLED_WriteCmd(0xAF); // 开启显示  
//}  

//// 显示字符串（需实现字库，此处为示例）  
//void OLED_ShowString(uint8_t x, uint8_t y, char *str) {  
//    // 实现字符显示逻辑（可参考开源代码填充）  
//}  