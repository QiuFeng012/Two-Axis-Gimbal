#ifndef _Project_H
#define _Project_H

/*======定义变量类型======*/
typedef enum{
	CONTROL_MODE_NONE = 0,
	CONTROL_MODE_ENCODER,
	CONTROL_MODE_USART,
}Control_Mode_t;

/*======变量声明======*/
extern float Pitch;
extern float Roll;
extern int16_t AccX,AccY,AccZ,GyroX,GyroY,GyroZ;
extern Control_Mode_t Control_Mode;
extern int16_t Pitch_FromHost;
extern int16_t Roll_FromHost; 
extern float MeasPitch;
extern float MeasRoll;


#endif
