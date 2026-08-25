# # ESP32-C3 SmartWatch

基于 **ESP32-C3 SuperMini + ST7735S TFT + LVGL** 开发的简易智能手表项目。

目前已实现基础 UI 显示、页面切换、运动姿态检测以及 Wi-Fi/MQTT 、联网校时等功能，可进一步在运动状态计算的基础上增加计步功能，同mpu6050的I2C总线上增加温湿度、心率检测设备，将图片、图标转化为.c文件，美化界面。

## 硬件

* ESP32-C3 SuperMini
* 1.8 英寸 ST7735S TFT 屏幕
* MPU6050
* 独立按键
* 后续可扩展心率、温湿度等传感器

## 软件环境

* Arduino IDE
* ESP32 Arduino Core
* LVGL
* TFT / ST7735S 显示驱动
* PubSubClient（MQTT）

## 已实现功能

* ST7735S 屏幕驱动
* LVGL 图形界面
* Home 主页面
* Sport 运动页面
* 按键切换页面
* FreeRTOS 按键任务
* Wi-Fi 连接
* MQTT 通信基础功能

## UI 页面

### Home

主页主要显示：

* 时间

* mpu6050温度信息

### Sport

运动页面主要显示：

* 运动状态


## Hardware Connection

### ST7735S TFT Display (SPI)

The ST7735S display communicates with the ESP32-C3 through SPI.

| ST7735S Pin | ESP32-C3 Pin | Function       |
| ----------- | ------------ | -------------- |
| SDA         | GPIO0        | SPI MOSI       |
| SCL         | GPIO1        | SPI SCLK       |
| RST         | GPIO2        | Reset          |
| DC          | GPIO3        | Data / Command |
| CS          | GPIO4        | Chip Select    |
| VCC         | 3.3V         | Power          |
| GND         | GND          | Ground         |
| BLK         | 3.3V         | Backlight      |



### Buttons

| Button   | ESP32-C3 Pin | Function  |
| -------- | ------------ | --------- |
| KEY_UP   | GPIO5        | Page Up   |
| KEY_DOWN | GPIO6        | Page Down |


### MPU6050 (I2C)

The MPU6050 communicates with the ESP32-C3 through I2C.

| MPU6050 Pin | ESP32-C3 Pin | Function  |
| ----------- | ------------ | --------- |
| SDA         | GPIO7        | I2C Data  |
| SCL         | GPIO8        | I2C Clock |
| VCC         | 3.3V         | Power     |
| GND         | GND          | Ground    |


### Pin Summary

```text
ESP32-C3
│
├── SPI - ST7735S
│   ├── GPIO0 -> SDA / MOSI
│   ├── GPIO1 -> SCL / SCLK
│   ├── GPIO2 -> RST
│   ├── GPIO3 -> DC
│   └── GPIO4 -> CS
│
├── Buttons
│   ├── GPIO5 -> KEY_UP
│   └── GPIO6 -> KEY_DOWN
│
└── I2C - MPU6050
    ├── GPIO7 -> SDA
    └── GPIO8 -> SCL
```


## 项目结构

```text
ESP32-SmartWatch/
├── ESP32-SmartWatch.ino
├── ui.cpp
├── ui.h
├── st7735.cpp
├── st7735.h
└── README.md
```

实际文件结构可能会随着项目开发继续调整。

## 基本流程

```text
ESP32-C3 启动
      |
      v
初始化 LCD
      |
      v
初始化 LVGL
      |
      v
创建 UI 页面
      |
      v
创建按键任务
      |
      v
LVGL 定时刷新
      |
      v
按键切换页面
```

## 后续计划

* [ ] 优化 LVGL 页面切换和刷新
* [ ] 增加更多手表 UI 页面

## 项目目的

该项目主要用于学习和实践：

* ESP32-C3 嵌入式开发
* SPI 显示屏驱动
* LVGL GUI 开发
* FreeRTOS 多任务
* Wi-Fi 网络通信
* MQTT 物联网通信
* 传感器数据采集与处理

## Status

🚧 **Work in Progress**

项目仍在持续开发和完善中。
