#include "ui.h"
#include "lvgl.h"
#include <mpu6050.h>
#include <lvgl_port.h>
#include "timer.h"

/* LVGL对象 */
lv_obj_t *home_page;
lv_obj_t *sport_page;
lv_obj_t *time_label;
lv_obj_t *temp_label;
lv_obj_t *motion_label;

/**********************
 * 创建主页
 **********************/
void create_home()
{
    home_page =
    lv_obj_create(NULL);

    time_label =
    lv_label_create(home_page);
    lv_label_set_text(
        time_label,
        "12:30:00"
    );
    lv_obj_align(
        time_label,
        LV_ALIGN_CENTER,
        0,
        -50
    );

    temp_label =
    lv_label_create(home_page);
    lv_label_set_text(
        temp_label,
        "Temp:25.0 C"
    );
    lv_obj_align(
        temp_label,
        LV_ALIGN_CENTER,
        0,
        0
    );
}

/**********************
 * 创建运动页
 **********************/
void create_sport()
{
    sport_page =
    lv_obj_create(NULL);

    motion_label =
    lv_label_create(sport_page);
    lv_label_set_text(
        motion_label,
        "IDLE"
    );
    lv_obj_align(
        motion_label,
        LV_ALIGN_CENTER,
        0,
        50
    );
}

void UI_Update(lv_timer_t *timer)
{
    char buf[32];
    /*更新时间*/
    lv_label_set_text(
        time_label,
        time_str
    );
    /* 更新温度*/
    sprintf(
        buf,
        "Temp:%.1f C",
        mpu_data.temperature
    );
    lv_label_set_text(
        temp_label,
        buf
    );
    /*   更新运动状态*/
    switch(current_state)
    {
        case IDLE:
            lv_label_set_text(
                motion_label,
                "IDLE"
            );
            break;
        case WALK:
            lv_label_set_text(
                motion_label,
                "WALK"
            );
            break;
        case RUN:
            lv_label_set_text(
                motion_label,
                "RUN"
            );
            break;
    }
}

void LVGL_Timer_Init()
{

    lv_timer_create(
        UI_Update,
        500,
        NULL
    );

}

/**********************
 * 页面切换
 **********************/
void change_page(uint8_t page)
{
    if(page==0)
    {
        lv_screen_load(home_page);
        lv_obj_invalidate(home_page);
        Serial.printf("0");
    }
    else
    {
        lv_screen_load(sport_page);
        lv_obj_invalidate(sport_page);
        Serial.printf("1");
    }
}
/**********************
 * 初始化UI
 **********************/

void ui_init()
{
    Key_Init();
    create_home();
    create_sport();
    lv_screen_load(
        home_page
    );
}
