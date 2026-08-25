#include <stdint.h>

#include "LCD.h"
#include "ST7735.h"
#include "lvgl_port.h"
#include "timer.h"
#include "Time.h"
#include "mpu6050.h"
#include "WiFi_Manager.h"
#include "OTA_Manager.h"
#include "MQTT_Manager.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <WiFi.h>
#include <ArduinoOTA.h>


bool MPU6050_OK = false;
bool LCD_OK = false;

bool arduino_ota_started = false;


/* 系统自检 */
bool system_Init()
{
    return MPU6050_OK && LCD_OK;
}


void setup()
{
    Serial.begin(115200);

    Serial.println("SETUP START");


    /* =====================
       OTA信息初始化
       ===================== */

    OTA_Manager_Init();


    /* =====================
       LCD初始化
       ===================== */

    LCD_SPI_GPIO_init();

    ST7735_Init();

    LVGL_Init();

    ui_init();

    LVGL_Timer_Init();

    LCD_OK = true;


    /* =====================
       MPU6050初始化
       ===================== */

    MPU6050_Init();

    MPU6050_OK = true;


    /* =====================
       UI队列
       ===================== */

    ui_queue =
        xQueueCreate(
            5,
            sizeof(UI_Event_t)
        );


    /* =====================
       创建任务
       ===================== */

    xTaskCreate(
        wifi_task,
        "wifi_task",
        8192,
        NULL,
        2,
        NULL
    );

    xTaskCreate(
        Time_Task,
        "Time_Task",
        4096,
        NULL,
        2,
        NULL
    );

    xTaskCreate(
        Key_Task,
        "Key",
        2048,
        NULL,
        1,
        NULL
    );


    MPU6050_Task();


    /* =====================
       判断是不是OTA后的新固件
       如果是，就进行自检
       ===================== */

    OTA_Verify_New_Firmware(
        system_Init()
    );
}



void loop()
{
    /* =====================
       WiFi连接后启动ArduinoOTA
       ===================== */

    if(
        WiFi.status() == WL_CONNECTED &&
        !arduino_ota_started
    )
    {
        ArduinoOTA.begin();

        arduino_ota_started = true;

        Serial.println("ArduinoOTA Ready");

        Serial.print("IP: ");
        Serial.println(WiFi.localIP());

        MQTT_Loop();
    }


    if(arduino_ota_started)
    {
        ArduinoOTA.handle();
    }


    /* =====================
       LVGL
       ===================== */

    static uint32_t last = 0;

    uint32_t now = millis();

    lv_tick_inc(now - last);

    last = now;


    UI_Event_t event;

    if(
        xQueueReceive(
            ui_queue,
            &event,
            0
        )
    )
    {
        change_page(event.page);
    }


    lv_timer_handler();

    delay(5);
}