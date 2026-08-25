#ifndef MPU6050_H
#define MPU6050_H
#include <Wire.h>
#include <Arduino.h>

#define MPU6050_ADDR 0x68

#define SDA_PIN 7
#define SCL_PIN 8

#define ACC_WINDOW 20
#define STATE_WINDOW 5

typedef struct
{

    int16_t ax;
    int16_t ay;
    int16_t az;

    int16_t gx;
    int16_t gy;
    int16_t gz;

    float temperature;

} MPU6050_Data;

typedef enum
{
    IDLE,
    WALK,
    RUN

}Motion_State;

extern MPU6050_Data mpu_data;
extern Motion_State current_state;

void MPU6050_Init();
void MPU6050_Read();
void MPU6050_Task();
#endif