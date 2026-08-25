#ifndef OTA_MANAGER_H
#define OTA_MANAGER_H

#include <Arduino.h>

/* 当前版本号 */
extern String current_version;

/* 上一次失败的版本号 */
extern String failed_version;


/* OTA初始化 */
void OTA_Manager_Init(void);


/* 检查是否需要升级 */
void OTA_Check_Update(
    String new_version,
    String firmware_url
);


/* 新固件启动后的验证 */
void OTA_Verify_New_Firmware(
    bool system_ok
);

#endif