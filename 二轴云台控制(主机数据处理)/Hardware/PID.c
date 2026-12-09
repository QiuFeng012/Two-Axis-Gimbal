#include "stm32f10x.h"                  // Device header
#include "PID.h"
#include "Servo.h"

float PID_Target_X = 0,PID_Actual_X = 0,PID_Out_X = 0;
float PID_Target_Y = 0,PID_Actual_Y = 0,PID_Out_Y = 0;
float PID_Error_Last_X = 0,PID_Error_Now_X = 0,PID_ErrorInt_X = 0;
float PID_Error_Last_Y = 0,PID_Error_Now_Y = 0,PID_ErrorInt_Y = 0;

/**
  * 函    数：PID计算水平舵机姿态控制角度
  * 参    数：true_S 目标量 tar_S 实际量
  * 返 回 值：无
  */
void PID_Servo_X(float PID_Target_X, float PID_Actual_X){
	
	PID_Error_Last_X = PID_Error_Now_X;
	PID_Error_Now_X = PID_Target_X - PID_Actual_X;
	
	PID_ErrorInt_X += PID_Error_Now_X;
	
	PID_Out_X = Kp * PID_Error_Now_X + Ki * PID_ErrorInt_X + Kd * (PID_Error_Now_X - PID_Error_Last_X);
	
	if(PID_Out_X >= 180) PID_Out_X = 180;
	if(PID_Out_X <= 0) PID_Out_X = 0;
	
	Servo_SetAngle_X(PID_Out_X);
}

/**
  * 函    数：PID计算竖直舵机姿态控制角度
  * 参    数：true_S 目标量 tar_S 实际量
  * 返 回 值：无
  */
void PID_Servo_Y(float PID_Target_Y, float PID_Actual_Y){
	
	PID_Error_Last_Y = PID_Error_Now_Y;
	PID_Error_Now_Y = PID_Target_Y - PID_Actual_Y;
	
	PID_ErrorInt_Y += PID_Error_Now_Y;
	
	PID_Out_Y = Kp * PID_Error_Now_Y + Ki * PID_ErrorInt_Y + Kd * (PID_Error_Now_Y - PID_Error_Last_Y);
	
	if(PID_Out_Y >= 180) PID_Out_Y = 180;
	if(PID_Out_Y <= 0) PID_Out_Y = 0;
	
	Servo_SetAngle_X(PID_Out_Y);	
}

