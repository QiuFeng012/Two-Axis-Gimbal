#include "stm32f10x.h"                  // Device header
#include "OLED.h"						//此文件由网络所得
#include "Timer.h"
#include "MyI2C.h"
#include "MPU6050.h"					//此文件由网络所得
#include "Encoder.h"
#include "Project.h"
#include "Key.h"
#include "Usart.h"

int main(void){
	
	MyI2C_Init();
	OLED_Init();
	Encoder_Init();
	Key_Tim_Init();
	Usart_Init();
	
	while(1){
		/*=====按键状态更新=====*/
		if(Key_Scan_Flag){
			Key_Scan_Flag = 0;
			Key_Scan(&key1);
			Key_Scan(&key2);
		}
		
		/*=====舵机控制模式切换=====*/
		if(key2.event == SINGLE){
			key2.event = NONE;
			if(Control_Mode == CONTROL_MODE_USART){
				Control_Mode = CONTROL_MODE_NONE;
			}
			else if(Control_Mode == CONTROL_MODE_NONE){
				Control_Mode = CONTROL_MODE_ENCODER;
			}
			else if(Control_Mode == CONTROL_MODE_ENCODER){
				Control_Mode = CONTROL_MODE_USART;
			}
		}
		
		/*=====旋转编码器x/y控制选择=====*/
		if(key1.event == SINGLE){
			key1.event = NONE;
			if(Encoder_Control_Flag){
				Encoder_Control_Flag = 0;
			}
			else{
				Encoder_Control_Flag = 1;
			}
		}
		
		/*=====角度发送给从机响应舵机=====*/
		if(I2C_Usart_SendAngle_Flag){
			I2C_Usart_SendAngle_Flag = 0;
			I2C_STM_SendAngle(Pitch, Roll);
			
			/**此部分由AI生成 START**/
			Usart_SendAngle(Pitch, Roll, MeasPitch, MeasRoll);
			/**此部分由AI生成 END**/
		}
		
		/*=====串口数据接收=====*/
		if(Control_Mode == CONTROL_MODE_USART){
			/**此部分由AI生成 START**/
			if(Usart_RxFlag){	
				Usart_RxFlag = 0;
				if(Usart_ParseAngle((char *)Usart_ParseBuffer, &Pitch_FromHost, &Roll_FromHost)){
					/* 需要转给从机就取消下面这行注释 */
					/* I2C_STM_SendAngle((float)Pitch_FromHost, (float)Roll_FromHost); */
					Pitch = (float)Pitch_FromHost;
					Roll  = (float)Roll_FromHost;
				}
			}
			/**此部分由AI生成 END**/
		}
		
		/*=====OLED数据显示=====*/
		if(Control_Mode == CONTROL_MODE_NONE) OLED_ShowString(1,1,"NONE   ");
		if(Control_Mode == CONTROL_MODE_ENCODER) OLED_ShowString(1,1,"ENCODER");
		if(Control_Mode == CONTROL_MODE_USART) OLED_ShowString(1,1,"USART  ");
		OLED_ShowSignedNum(4,1,Pitch,4);
		OLED_ShowSignedNum(4,9,Roll,4);
		
	}
	
}
