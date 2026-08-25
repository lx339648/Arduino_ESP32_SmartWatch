#include "WiFi_Manager.h"
#include <WiFi.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

//const char* ssid = "ppp";
//const char* password = "12345678";

bool WiFi_Init()
{
    Serial.println("WiFi Connecting...");

    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);

    // 删掉 WiFi.setAutoReconnect(true);

    WiFi.begin("27-201", "12345678");

    uint32_t start = millis();

    while(WiFi.status() != WL_CONNECTED)
    {
        if(millis() - start > WIFI_TIMEOUT)
        {
            Serial.println("\nWiFi Connect Timeout");
            return false;
        }

        Serial.print(".");
        vTaskDelay(pdMS_TO_TICKS(200));
    }

    Serial.println("\nWiFi Connected");
    Serial.println(WiFi.localIP());

    return true;
}

void WiFi_Reconnect()
{
    Serial.println("WiFi reconnect...");

    WiFi.disconnect(false);

    vTaskDelay(pdMS_TO_TICKS(1000));

    WiFi.begin("27-201", "12345678");

    uint32_t start = millis();

    while(WiFi.status() != WL_CONNECTED)
    {
        if(millis() - start > WIFI_TIMEOUT)
        {
            Serial.println("\nReconnect Failed");
            return;
        }

        Serial.print(".");
        vTaskDelay(pdMS_TO_TICKS(200));
    }

    Serial.println("\nReconnect Success");
}

void wifi_task(void *arg)
{
    vTaskDelay(pdMS_TO_TICKS(2000));

    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
    WiFi.setAutoReconnect(true);

    Serial.println("WiFi Connecting...");

    WiFi.begin("27-201", "12345678");

    while(1)
    {
        if(WiFi.status() == WL_CONNECTED)
        {
            Serial.print("WiFi Connected IP:");
            Serial.println(WiFi.localIP());

            // 连上以后别一直打印
            vTaskDelay(pdMS_TO_TICKS(5000));
        }
        else
        {
            Serial.println("WiFi not connected...");

            // 不再调用 WiFi.begin()
            // 不再调用 WiFi.disconnect()
            // 让底层继续自动重连

            vTaskDelay(pdMS_TO_TICKS(2000));
        }
    }
}