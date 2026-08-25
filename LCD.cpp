#include "driver/gpio.h"
#include "driver/spi_master.h"


#define LCD_SCLK GPIO_NUM_0
#define LCD_MOSI GPIO_NUM_1

#define LCD_RST  GPIO_NUM_2
#define LCD_DC   GPIO_NUM_3
#define LCD_CS   GPIO_NUM_4

spi_device_handle_t lcd_spi;

void LCD_GPIO_Init(void)
{
    gpio_config_t io_conf = {0};


    // RST DC CS 三个输出
    io_conf.pin_bit_mask =
        (1ULL<<LCD_RST) |
        (1ULL<<LCD_DC)  |
        (1ULL<<LCD_CS);

    io_conf.mode = GPIO_MODE_OUTPUT;

    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;

    io_conf.intr_type = GPIO_INTR_DISABLE;

    gpio_config(&io_conf);


    // 默认状态

    gpio_set_level(LCD_CS,1);   // CS空闲拉高

    gpio_set_level(LCD_DC,1);   // 默认数据模式

    gpio_set_level(LCD_RST,1);  // 复位释放
}



void SPI_Init(void)
{

    spi_bus_config_t buscfg =
    {
        .mosi_io_num = LCD_MOSI,
        .miso_io_num = -1,
        .sclk_io_num = LCD_SCLK,

        .quadwp_io_num = -1,
        .quadhd_io_num = -1,

        .max_transfer_sz = 128*160*2
    };


    spi_bus_initialize(
        SPI2_HOST,
        &buscfg,
        SPI_DMA_CH_AUTO
    );



    spi_device_interface_config_t devcfg =
    {
    .mode = 0,

    .clock_speed_hz = 10 * 1000 * 1000,

    .spics_io_num = LCD_CS,

    .queue_size = 7
    };


    spi_bus_add_device(
        SPI2_HOST,
        &devcfg,
        &lcd_spi
    );

}

void LCD_SPI_GPIO_init(){
  LCD_GPIO_Init();
  SPI_Init();
}