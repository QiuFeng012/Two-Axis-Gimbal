#include "stm32f10x.h"                  // Device header
#include "Project.h"

/*=====工程变量=====*/
/*===统一俯仰横滚角===*/
float Pitch = 0.0f;
float Roll = 0.0f;
float MeasPitch = 0.0f;
float MeasRoll  = 0.0f;

/*===陀螺仪六轴数据===*/
int16_t AccX,AccY,AccZ,GyroX,GyroY,GyroZ;

/*===控制模式切换===*/
Control_Mode_t Control_Mode = CONTROL_MODE_NONE;



