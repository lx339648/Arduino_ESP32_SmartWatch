#include "Time.h"
#include <WiFi.h>
#include "timer.h"
#include "WiFi_Manager.h"
#include "freertos/FreeRTOS.h"

char time_str[48];

#define GMT_OFFSET (8*3600)
#define DAYLIGHT_OFFSET 0

const char* week[] = {"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};


struct tm timeinfo;
    // 今日零点同步是否已经完成
static bool daily_ntp_done = false;
//标记：NTP是否已经初始化
static bool ntp_inited = false;

void Time_Init()
{
    configTime(
        GMT_OFFSET,
        DAYLIGHT_OFFSET,
        "pool.ntp.org",
        "ntp1.aliyun.com"
    );
    ntp_inited = true;
    Serial.println("NTP Start");
}

void Time_Task(void *arg)
{
    while(1)
    {
        wl_status_t wifi_sta = WiFi.status();

        if(wifi_sta != WL_CONNECTED)
        {
            ntp_inited = false;
            strcpy(time_str, "WiFi Disconnect");
            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;   // ✅断开直接跳过后面读时间格式化
        }
        else
        {
            if(!ntp_inited)
            {
                Time_Init();
                ntp_inited = true;
            }
        }

        if(!getLocalTime(&timeinfo))
        {
            strcpy(time_str, "Time Error");
            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }

        int wday = timeinfo.tm_wday;
        if(wday < 0 || wday > 6)
        {
            wday = 0;
        }
        const char* wd_str = week[wday];

        snprintf(time_str, sizeof(time_str),
            "%04d-%02d-%02d %s\n%02d:%02d:%02d",
            timeinfo.tm_year+1900,
            timeinfo.tm_mon+1,
            timeinfo.tm_mday,
            wd_str,
            timeinfo.tm_hour,
            timeinfo.tm_min,
            timeinfo.tm_sec
        );
        Serial.println(time_str);

        //每日凌晨同步逻辑
        if(timeinfo.tm_hour >= 6)
        {
            daily_ntp_done = false;
        }
        if( (timeinfo.tm_hour >= 0 && timeinfo.tm_hour <=5) && (!daily_ntp_done) && (wifi_sta == WL_CONNECTED) )
        {
            Serial.println("Daily NTP resync trigger");
            Time_Init();
            daily_ntp_done = true;
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}



