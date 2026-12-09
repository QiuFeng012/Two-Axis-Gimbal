#include "stm32f10x.h"                  // Device header
#include "Timer.h"
#include "PWM.h"

/*=====函数定义=====*/
/**
  * 函    数：PWM初始化
  * 参    数：无
  * 返 回 值：无
  */
void PWM_Servo_Init(void){			//舵机驱动PWM
	
	RCC_APB2PeriphClockCmd(PWM_Rcc_TIM,ENABLE);
	RCC_APB2PeriphClockCmd(PWM_Rcc_GPIO,ENABLE);
	
	GPIO_InitTypeDef GPIO_Initstructure;
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Initstructure.GPIO_Pin = PWM1_Pin | PWM2_Pin;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(PWM_GPIO,&GPIO_Initstructure);
	
	Timer_PWM_Init();
}

/**
  * 函    数：PWM舵机控制1
  * 参    数：无
  * 返 回 值：无
  */
void PWM_SetCompare1(uint16_t Compare){	
	TIM_SetCompare1(PWM_TIM,Compare);
}

/**
  * 函    数：PWM舵机控制2
  * 参    数：无
  * 返 回 值：无
  */
void PWM_SetCompare2(uint16_t Compare){	
	TIM_SetCompare2(PWM_TIM,Compare);
}
