#include "stm32f10x.h"                  // Device header
#include "PWM.h"

/*=====函数定义=====*/
/**
  * 函    数：Servo初始化
  * 参    数：无
  * 返 回 值：无
  */
void Servo_Init(void){
	PWM_Servo_Init();
	PWM_SetCompare1(1500);
	PWM_SetCompare2(1500);
}

/**
  * 函    数：X舵机控制
  * 参    数：无
  * 返 回 值：无
  */
void Servo_SetAngle_X(float Angle){
	PWM_SetCompare1(500+Angle / 180 * 2000);
}

/**
  * 函    数：Y舵机控制
  * 参    数：无
  * 返 回 值：无
  */
void Servo_SetAngle_Y(float Angle){
	PWM_SetCompare2(500+Angle / 180 * 2000);
}
