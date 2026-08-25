#ifndef __ST7735_H
#define __ST7735_H

#include "LCD.h"
#include <stdint.h>
#include "freertos/FreeRTOS.h"

#define RED     0xF800
#define GREEN   0x07E0
#define BLUE    0x001F
#define WHITE   0xFFFF
#define BLACK   0x0000
#define YELLOW  0xFFE0   //红+绿
#define MAGENTA 0xF81F   //红+蓝
#define CYAN    0x07FF   //绿+蓝
#define GRAY    0x8410


void LCD_SPI_WriteByte(uint8_t data);
void LCD_WriteCommand(uint8_t cmd);
void LCD_WriteData(uint8_t data);
void LCD_Reset(void);
void ST7735_Init(void);
void LCD_FillScreen(uint16_t color);
void LCD_Draw_Pixel(uint16_t x,uint16_t y,uint16_t color);
void LCD_DrawBitmap(
    uint16_t x,
    uint16_t y,
    uint16_t w,
    uint16_t h,
    uint16_t *data
);

#endif