#ifndef __LCD_H
#define __LCD_H

#include "driver/gpio.h"
#include "driver/spi_master.h"

// 引脚宏定义，放在头文件，外部调用代码可以直接使用这些宏
#define LCD_SCLK GPIO_NUM_0
#define LCD_MOSI GPIO_NUM_1

#define LCD_RST  GPIO_NUM_2
#define LCD_DC   GPIO_NUM_3
#define LCD_CS   GPIO_NUM_4

// 外部全局句柄声明，别的.c文件想用 lcd_spi 就要 extern
extern spi_device_handle_t lcd_spi;

// 函数声明
void LCD_GPIO_Init(void);
void SPI_Init(void);
void LCD_SPI_GPIO_init(void);


#endif
