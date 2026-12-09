#include "stm32f10x.h"                  // Device header
#include "OLED.h"						//此文件由网络所得
#include "Servo.h"
#include "MyI2C.h"
#include "PID.h"
#include "MPU6050.h"
#include "DWT.h"

float Pitch_Tar = 0.0f,Roll_Tar = 0.0f;
float Pitch_Act = 0.0f,Roll_Act = 0.0f;

int main(void){
	
	Servo_Init();
	MyI2C_Init();
	OLED_Init();
	MPU6050_Init();
	DWT_Init();
	
	while(1){
		
		/*=====DWT计时=====*/
		DWT_Update();
		
		/*=====主机传输角度=====*/
		if(Rx_Data_Flag){
			MyI2C_GetAngle(&Pitch_Tar,&Roll_Tar);
			
			Pitch_Tar += 90;
			Roll_Tar += 90;
			
			if(Roll_Tar <= 0)	 Roll_Tar = 0;
			if(Roll_Tar >= 180)	 Roll_Tar = 180;
			if(Pitch_Tar <= 70)	 Pitch_Tar = 70;
			if(Pitch_Tar >= 180) Pitch_Tar = 180;
			
		}
		
		/*=====获取实际角度=====*/
		MPU6050_GetAngle(&Pitch_Act,&Roll_Act);
		
		/*=====解决偏差问题=====*/
		Pitch_Act += 90;
		Roll_Act += 90;	
		
		/*=====PID实现自稳=====*/
		PID_Servo_X(Roll_Tar,Roll_Act);
		PID_Servo_Y(Pitch_Tar,Pitch_Act);
		//Servo_SetAngle_X(90);
		//Servo_SetAngle_Y(90);
		
		/*=====OLED数据显示=====*/
		OLED_ShowSignedNum(1,1,Roll_Act,4);
		OLED_ShowSignedNum(1,9,PID_Out_X,4);
		OLED_ShowSignedNum(2,1,Pitch_Act,4);
		OLED_ShowSignedNum(2,9,PID_Out_Y,4);
		OLED_ShowSignedNum(3,1,Roll_Tar,4);
		OLED_ShowSignedNum(3,9,Pitch_Tar,4);
	}
	
}
