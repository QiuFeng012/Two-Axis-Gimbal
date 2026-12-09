#include "stm32f10x.h"                  // Device header
#include "PID.h"
#include <math.h>
#include "Servo.h"

float PID_Target_X = 0,PID_Actual_X = 0,PID_Out_X = 90;
float PID_Target_Y = 0,PID_Actual_Y = 0,PID_Out_Y = 90;
float PID_Error_Last1_X = 0,PID_Error_Last2_X = 0,PID_Error_Now_X = 0;
float PID_Error_Last1_Y = 0,PID_Error_Last2_Y = 0,PID_Error_Now_Y = 0;

/**
  * 函    数：PID计算水平舵机姿态控制角度
  * 参    数：PID_Target_X 目标量 PID_Actual_X 实际量
  * 返 回 值：无
  */
void PID_Servo_X(float PID_Target_X, float PID_Actual_X){
	
	PID_Error_Last2_X = PID_Error_Last1_X;
	PID_Error_Last1_X = PID_Error_Now_X;
	PID_Error_Now_X = PID_Target_X - PID_Actual_X;
	
	PID_Out_X += Kp_X * (PID_Error_Now_X - PID_Error_Last1_X) + Ki_X * PID_Error_Now_X + Kd_X * (PID_Error_Now_X - 2 * PID_Error_Last1_X + PID_Error_Last2_X);
	
	if(PID_Out_X >= 180) PID_Out_X = 180;
	if(PID_Out_X <= 0) PID_Out_X = 0;
	
	Servo_SetAngle_X(PID_Out_X);
}

/**
  * 函    数：PID计算竖直舵机姿态控制角度
  * 参    数：PID_Target_Y 目标量 PID_Actual_Y 实际量
  * 返 回 值：无
  */
void PID_Servo_Y(float PID_Target_Y, float PID_Actual_Y){
	
	PID_Error_Last2_Y = PID_Error_Last1_Y;
	PID_Error_Last1_Y = PID_Error_Now_Y;
	PID_Error_Now_Y = PID_Target_Y - PID_Actual_Y;
	
	PID_Out_Y += Kp_Y * (PID_Error_Now_Y - PID_Error_Last1_Y) + Ki_Y * PID_Error_Now_Y + Kd_Y * (PID_Error_Now_Y - 2 * PID_Error_Last1_Y + PID_Error_Last2_Y);
	
	if(PID_Out_Y >= 180) PID_Out_Y = 180;
	if(PID_Out_Y <= 70) PID_Out_Y = 70;
	
	Servo_SetAngle_Y(PID_Out_Y);	
}

