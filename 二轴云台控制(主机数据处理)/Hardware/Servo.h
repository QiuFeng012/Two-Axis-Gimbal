#ifndef _Servo_H
#define _Servo_H

#include "PWM.h"

/*=====配置宏定义=====*/
#define Servo_Pin_X				PWM_Pin_1	
#define Servo_Pin_Y				PWM_Pin_2			

/*=====函数声明=====*/
void Servo_Init(void);
void Servo_SetAngle_X(float Angle);
void Servo_SetAngle_Y(float Angle);

#endif
