#ifndef __PID_H
#define __PID_H

/*=====配置宏定义=====*/
#define Kp_X			0.5f
#define Ki_X			0.03f
#define Kd_X			0.0f
#define Kp_Y			0.2f
#define Ki_Y			0.05f
#define Kd_Y			0.0f
#define PID_T_ms		5

/*======变量声明======*/
extern float PID_Target_X;
extern float PID_Target_Y;
extern float PID_Actual_X;
extern float PID_Actual_Y;

extern float PID_Out_X;
extern float PID_Out_Y;
/*=====函数声明=====*/
void PID_Servo_X(float PID_Target_X, float PID_Actual_X);
void PID_Servo_Y(float PID_Target_Y, float PID_Actual_Y);

#endif

