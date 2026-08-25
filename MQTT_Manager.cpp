#include <WiFi.h>
#include <PubSubClient.h>

#include "OTA_Manager.h"

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

const char* MQTT_SERVER = "192.168.1.12";
const int MQTT_PORT = 1883;


/* 收到MQTT消息 */
void mqtt_callback(
    char* topic,
    byte* payload,
    unsigned int length
)
{
    String msg;

    for(unsigned int i = 0; i < length; i++)
    {
        msg += (char)payload[i];
    }

    Serial.print("MQTT: ");
    Serial.println(msg);

    /*
      先用最简单格式：

      1.1.0|http://192.168.1.100:8000/firmware.bin
    */

    int pos = msg.indexOf('|');

    if(pos == -1)
        return;

    String new_version =
        msg.substring(0, pos);

    String url =
        msg.substring(pos + 1);

    OTA_Check_Update(
        new_version,
        url
    );
}


/* MQTT连接 */
void MQTT_Connect()
{
    if(WiFi.status() != WL_CONNECTED)
        return;

    if(mqttClient.connected())
        return;

    mqttClient.setServer(
        MQTT_SERVER,
        MQTT_PORT
    );

    mqttClient.setCallback(
        mqtt_callback
    );

    if(
        mqttClient.connect(
            "ESP32C3_WATCH"
        )
    )
    {
        Serial.println("MQTT connected");

        mqttClient.subscribe(
            "watch/ota/update"
        );

        // 告诉服务器自己的版本
        mqttClient.publish(
            "watch/ota/check",
            current_version.c_str()
        );
    }
    else
    {
        Serial.print("MQTT failed: ");
        Serial.println(
            mqttClient.state()
        );
    }
}


void MQTT_Loop()
{
    if(!mqttClient.connected())
    {
        MQTT_Connect();
    }

    mqttClient.loop();
}