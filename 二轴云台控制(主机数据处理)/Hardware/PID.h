#ifndef __PID_H
#define __PID_H

/*=====配置宏定义=====*/
#define Kp				0.32
#define Ki				0.05
#define Kd				0.5
#define PID_T_ms		5

/*======变量声明======*/
extern float PID_Target_X;
extern float PID_Target_Y;
extern float PID_Actual_X;
extern float PID_Actual_Y;

/*=====函数声明=====*/
void PID_Servo_X(float PID_Target_X, float PID_Actual_X);
void PID_Servo_Y(float PID_Target_Y, float PID_Actual_Y);

#endif

