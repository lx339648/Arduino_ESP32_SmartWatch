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

Motion_State state_buffer[STATE_WINDOW]=
{
    IDLE,
    IDLE,
    IDLE,
    IDLE,
    IDLE
};

volatile bool acc_ready=false;//acc采样完成通知标志
//当前统计数量
int idle_count=5;
int walk_count=0;
int run_count=0;

float current_acc;//加速度
float last_acc;

Motion_State current_state;
uint8_t state_index=0;
uint8_t acc_index=0;
MPU6050_Data mpu_data;
float acc_buffer[20]={0};

void MPU6050_Init()
{
    vTaskDelay(pdMS_TO_TICKS(800)); //等待硬件稳定
    Wire.begin(
        SDA_PIN,
        SCL_PIN
    );
    Wire.beginTransmission(
        MPU6050_ADDR
    );
    Wire.write(0x6B);
    Wire.write(0x00);
    uint8_t error =
    Wire.endTransmission();
    if(error==0)
    {
        Serial.println("MPU6050 OK");
    }
    else
    {
        Serial.print("MPU ERROR:");
        Serial.println(error);
    }
}

void MPU6050_Read()
{

    Wire.beginTransmission(
        MPU6050_ADDR
    );
    Wire.write(0x3B);
    Wire.endTransmission(false);
    if(Wire.requestFrom(
        MPU6050_ADDR,
        14
    ) != 14)
    {
        return;
    }
    mpu_data.ax =
    (Wire.read()<<8)
    |
    Wire.read();

    mpu_data.ay =
    (Wire.read()<<8)
    |
    Wire.read();

    mpu_data.az =
    (Wire.read()<<8)
    |
    Wire.read();

    int16_t temp =
    (Wire.read()<<8)
    |
    Wire.read();

    mpu_data.temperature =
    temp/340.0+36.53;

    mpu_data.gx =
    (Wire.read()<<8)
    |
    Wire.read();

    mpu_data.gy =
    (Wire.read()<<8)
    |
    Wire.read();

    mpu_data.gz =
    (Wire.read()<<8)
    |
    Wire.read();
}

void sensor_task(void*arg){
  MPU6050_Read();
  current_acc = sqrt(
    (float)mpu_data.ax*mpu_data.ax+
    (float)mpu_data.ay*mpu_data.ay+
    (float)mpu_data.az*mpu_data.az
  )/16384.0-1;
  
  
  while(1){
    last_acc=current_acc;
    MPU6050_Read();
    current_acc = sqrt(
    (float)mpu_data.ax*mpu_data.ax+
    (float)mpu_data.ay*mpu_data.ay+
    (float)mpu_data.az*mpu_data.az
    )/16384.0-1;

    //Serial.printf("mpu_data.ax = %d\n", mpu_data.ax);
    //Serial.printf("mpu_data.ay = %d\n", mpu_data.ay);
    //Serial.printf("mpu_data.az = %d\n", mpu_data.az);

    acc_buffer[acc_index]=fabs(current_acc-last_acc);

    //Serial.println("acc_buffer[");
    //Serial.printf("acc_buffer[acc_index] = %f/n", acc_buffer[acc_index]);
    //Serial.printf("]");

    acc_index++;
    if(acc_index>=20){
      //Serial.println("采样完成");
      acc_index=0;
      acc_ready=true;
    }
    vTaskDelay(
            pdMS_TO_TICKS(20)
        );
  }
}

Motion_State Detect_State()
{
    float sum=0;
    for(int i=0;i<20;i++)
    {
        sum += acc_buffer[i];
    }
    float avg=sum/ACC_WINDOW;
    //Serial.print("ACC AVG:");
    //Serial.println(avg);
    if(avg < 0.2)
    {
        return IDLE;
    }
    else if(avg < 0.5)
    {
        return WALK;
    }
    else
    {
        return RUN;
    }
}

void Update_State_Window(Motion_State new_state)
{
    //删除旧状态
    switch(state_buffer[state_index])
    {
        case IDLE:
            idle_count--;
            break;
        case WALK:
            walk_count--;
            break;
        case RUN:
            run_count--;
            break;
    }
    //写入新状态
    state_buffer[state_index]
    =
    new_state;
    //增加新状态
    switch(new_state)
    {
        case IDLE:
            idle_count++;
            break;
        case WALK:
            walk_count++;
            break;
        case RUN:
            run_count++;
            break;
    }
    state_index++;
    if(state_index>=STATE_WINDOW)
    {
        state_index=0;
    }
}

Motion_State Get_Final_State()
{
    if(walk_count>=run_count &&
       walk_count>=idle_count)
    {
        return WALK;
    }
    else if(run_count>=idle_count)
    {
        return RUN;
    }
    else
    {
        return IDLE;
    }
}

void Algorithm_Task(void *arg)
{
    while(1)
    {
       if(acc_ready)
        {
        acc_ready=false;
        //20点数据计算一次姿态
        Motion_State state;
        state = Detect_State();
        //加入5次投票
        Update_State_Window(state);
        //最终状态
        Motion_State final_state;
        final_state =
        current_state = Get_Final_State();
        /*switch(final_state)
        {
            case IDLE:
                Serial.println(
                    "STATE: IDLE"
                );
                break;
            case WALK:
                Serial.println(
                    "STATE: WALK"
                );
                break;
            case RUN:
                Serial.println(
                    "STATE: RUN"
                );
                break;
        }*/
        
        }
        vTaskDelay(
            pdMS_TO_TICKS(400)
        );
    }
}

void MPU6050_Task()
{
  xTaskCreate(sensor_task,
    "sensor_task",
    4096,
    NULL,
    3,
    NULL
  );
  xTaskCreate(Algorithm_Task,
    "Algorithm_Task",
    2048,
    NULL,
    2,
    NULL
  );
}