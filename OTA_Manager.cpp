#include <Arduino.h>
#include <Preferences.h>
#include <HTTPClient.h>
#include <Update.h>
#include <WiFi.h>

#include "esp_ota_ops.h"
#include "esp_app_desc.h"

#include "Version.h"

String current_version = FW_VERSION;

Preferences ota_nvs;

String failed_version;



/* =========================
   OTA初始化
   ========================= */

void OTA_Manager_Init()
{
    // 当前固件版本
    // 读取失败版本
    ota_nvs.begin("ota", true);

    failed_version =
        ota_nvs.getString(
            "failed_ver",
            ""
        );

    ota_nvs.end();


    // 当前运行分区
    const esp_partition_t *running =
        esp_ota_get_running_partition();


    Serial.print("Version: ");
    Serial.println(current_version);

    Serial.print("Running: ");
    Serial.println(running->label);

    Serial.print("Failed Version: ");
    Serial.println(failed_version);
}


/* =========================
   MQTT收到新版本后调用
   ========================= */

void OTA_Check_Update(
    String new_version,
    String firmware_url
)
{
    // 已经是当前版本
    if(new_version == current_version)
    {
        Serial.println("Already latest");
        return;
    }


    // 这个版本以前失败过
    if(new_version == failed_version)
    {
        Serial.println("Version blacklisted");
        return;
    }


    Serial.println("Start OTA");

    HTTPClient http;

    http.begin(firmware_url);

    int code = http.GET();

    if(code != HTTP_CODE_OK)
    {
        Serial.println("HTTP failed");
        http.end();
        return;
    }


    int size = http.getSize();

    if(!Update.begin(size))
    {
        Serial.println("Update begin failed");
        http.end();
        return;
    }


    WiFiClient *stream =
        http.getStreamPtr();


    size_t written =
        Update.writeStream(*stream);


    if(
        written == size &&
        Update.end() &&
        Update.isFinished()
    )
    {
        Serial.println("OTA download success");

        delay(1000);

        ESP.restart();
    }
    else
    {
        Serial.println("OTA download failed");
    }


    http.end();
}

void OTA_Verify_New_Firmware(bool system_ok)
{
    const esp_partition_t *running =
        esp_ota_get_running_partition();

    esp_ota_img_states_t state;

    if(
        esp_ota_get_state_partition(
            running,
            &state
        ) != ESP_OK
    )
    {
        return;
    }


    if(state != ESP_OTA_IMG_PENDING_VERIFY)
    {
        return;
    }


    // 新固件正常
    if(system_ok)
    {
        Serial.println("New firmware OK");

        esp_ota_mark_app_valid_cancel_rollback();
    }

    // 新固件有问题
    else
    {
        Serial.println("New firmware FAILED");


        // 记录这个失败版本
        ota_nvs.begin("ota", false);

        ota_nvs.putString(
            "failed_ver",
            current_version
        );

        ota_nvs.end();


        // 回滚旧程序并重启
        esp_ota_mark_app_invalid_rollback_and_reboot();
    }
}