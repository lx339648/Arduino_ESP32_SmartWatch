#ifndef __WIFI_MANAGER_H
#define __WIFI_MANAGER_H

#include <Arduino.h>

#define WIFI_TIMEOUT 10000U


extern void wifi_task(void *arg);
bool WiFi_Init(void);
void WiFi_Reconnect(void);


#endif
