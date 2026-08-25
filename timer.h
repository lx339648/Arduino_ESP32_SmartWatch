#ifndef __TIME_H
#define __TIME_H

#include <Arduino.h>

extern char time_str[48];

void Time_Init(void);
void Time_Task(void *arg);

#endif
