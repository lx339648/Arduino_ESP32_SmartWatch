#include "LCD.h"
#include <stdint.h>
#include "freertos/FreeRTOS.h"

#define LCD_WIDTH  128
#define LCD_HEIGHT 160

void LCD_SPI_WriteByte(uint8_t data)
{
    spi_transaction_t t = {
        0
    };

    t.length = 8;          // 发送8bit
    t.tx_buffer = &data;   // 数据地址

    spi_device_transmit(
        lcd_spi,
        &t
    );
}

void LCD_WriteCommand(uint8_t cmd)
{
    gpio_set_level(LCD_DC,0);
    gpio_set_level(LCD_CS,0);
    LCD_SPI_WriteByte(cmd);
    gpio_set_level(LCD_CS,1);
}

void LCD_WriteData(uint8_t data)
{
    gpio_set_level(LCD_DC,1);
    gpio_set_level(LCD_CS,0);
    LCD_SPI_WriteByte(data);
    gpio_set_level(LCD_CS,1);
}

void LCD_Reset()
{
    gpio_set_level(LCD_RST,0);
    vTaskDelay(pdMS_TO_TICKS(20));
    gpio_set_level(LCD_RST,1);
    vTaskDelay(pdMS_TO_TICKS(120));
}

void ST7735_Init(void)
{
    // 硬件复位
    LCD_Reset();
    // 软件复位
    LCD_WriteCommand(0x01);
    vTaskDelay(pdMS_TO_TICKS(150));
    // 退出睡眠
    LCD_WriteCommand(0x11);
    vTaskDelay(pdMS_TO_TICKS(120));
    // 设置颜色模式
    LCD_WriteCommand(0x3A);
    // 16bit RGB565
    LCD_WriteData(0x05);
    // 显示方向
    LCD_WriteCommand(0x36);
    LCD_WriteData(0x08);
    // 打开反显（部分屏需要）
    LCD_WriteCommand(0x21);
    // 打开显示
    LCD_WriteCommand(0x29);
    vTaskDelay(pdMS_TO_TICKS(100));
}

void LCD_SetAddressWindow(
    uint16_t x0,
    uint16_t y0,
    uint16_t x1,
    uint16_t y1
)
{
    // Column Address Set
    LCD_WriteCommand(0x2A);
    LCD_WriteData(x0 >> 8);
    LCD_WriteData(x0 & 0xFF);
    LCD_WriteData(x1 >> 8);
    LCD_WriteData(x1 & 0xFF);
    // Row Address Set
    LCD_WriteCommand(0x2B);
    LCD_WriteData(y0 >> 8);
    LCD_WriteData(y0 & 0xFF);
    LCD_WriteData(y1 >> 8);
    LCD_WriteData(y1 & 0xFF);
    // Memory Write
    LCD_WriteCommand(0x2C);
}

void LCD_FillScreen(uint16_t color)
{
    LCD_SetAddressWindow(
        0,
        0,
        LCD_WIDTH-1,
        LCD_HEIGHT-1
    );
    uint32_t total_pixel =
        LCD_WIDTH * LCD_HEIGHT;
    for(uint32_t i=0;i<total_pixel;i++)
    {
        LCD_WriteData(color >> 8);
        LCD_WriteData(color & 0xff);
    }

}
void LCD_Draw_Pixel(uint16_t x,uint16_t y,uint16_t color){
    LCD_SetAddressWindow(
        x,
        y,
        x,
        y
    );
    LCD_WriteData(color >> 8);
    LCD_WriteData(color & 0xff);
}

void LCD_DrawBitmap(
    uint16_t x,
    uint16_t y,
    uint16_t w,
    uint16_t h,
    uint16_t *data
)
{
    LCD_SetAddressWindow(
        x,
        y,
        x+w-1,
        y+h-1
    );
    uint32_t size = w*h;
    for(uint32_t i=0;i<size;i++)
    {
        LCD_WriteData(
            data[i] >> 8
        );
        LCD_WriteData(
            data[i] & 0xff
        );
    }
}