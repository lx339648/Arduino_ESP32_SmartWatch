#include "LCD.h"
#include "ST7735.h"
#include "lvgl.h"
#include <mpu6050.h>
#ifndef LVGL_PORT_H
#define LVGL_PORT_H

extern uint8_t page_index;
extern uint8_t last_page;
typedef struct
{
    uint8_t page;

} UI_Event_t;

extern QueueHandle_t ui_queue;

void Key_Init(void);
void LVGL_Init();


void ui_init();

extern void change_page(uint8_t page);

void Key_Task(void *arg);
void LVGL_Timer_Init();
#endif