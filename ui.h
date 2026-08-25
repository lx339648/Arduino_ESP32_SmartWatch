#ifndef UI_H
#define UI_H


#include "lvgl.h"



extern lv_obj_t *home_page;
extern lv_obj_t *sport_page;
extern lv_obj_t *sensor_page;


extern lv_obj_t *time_label;
extern lv_obj_t *motion_label;
extern lv_obj_t *temp_label;


void ui_init();


void ui_update();


void change_page(uint8_t page);



#endif