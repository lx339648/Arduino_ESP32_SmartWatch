#include "LCD.h"
#include "ST7735.h"
#include "lvgl.h"
#include <Arduino.h>
#include <mpu6050.h>
#include "timer.h"
#include "time.h"
#define KEY_UP 5
#define KEY_DOWN 6
#include "ui.h"

uint8_t page_index = 0;
uint8_t last_page = 0;

static lv_display_t *disp;
static lv_color_t buf1[128 * 20];   // 注意类型修正 lv_color_t



/* 页面事件 */
typedef struct
{
    uint8_t page;

} UI_Event_t;

QueueHandle_t ui_queue;

void Key_Init()
{
    pinMode(KEY_UP, INPUT_PULLUP);
    pinMode(KEY_DOWN, INPUT_PULLUP);
}

void LCD_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    uint16_t w = area->x2 - area->x1 + 1;
    uint16_t h = area->y2 - area->y1 + 1;
    LCD_DrawBitmap(area->x1, area->y1, w, h, (uint16_t *)px_map);

    lv_display_flush_ready(disp);
}

void LVGL_Init()
{
    lv_init();
    disp = lv_display_create(128, 160);
    lv_display_set_buffers(disp, buf1, NULL, sizeof(buf1), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(disp, LCD_flush);
}

/**********************
 *获取数据
 **********************/




/**********************
 * LVGL事件
 **********************/
void ui_event_handler(
    lv_event_t *e
)
{
    lv_event_code_t code =
    lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED)
    {
        uint8_t page =
        (uint32_t)
        lv_event_get_user_data(e);
        change_page(page);
    }
}

/**********************
 * 按键任务
 **********************/
void Key_Task(void *arg)
{
    while(1)
    {
        if(
        digitalRead(KEY_UP)
        == LOW)
        {
            UI_Event_t event;
            event.page =
            1;
            xQueueSend(
                ui_queue,
                &event,
                0
            );
            vTaskDelay(
                pdMS_TO_TICKS(300)
            );
        }
        if(
        digitalRead(KEY_DOWN)
        == LOW)
        {
            UI_Event_t event;
            event.page =
            0;
            xQueueSend(
                ui_queue,
                &event,
                0
            );
            vTaskDelay(
                pdMS_TO_TICKS(300)
            );
        }
        vTaskDelay(
            pdMS_TO_TICKS(20)
        );
    }
}





