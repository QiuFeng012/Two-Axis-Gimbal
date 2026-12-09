#include "stm32f10x.h"                  // Device header
#include "PWM.h"
#include "Timer.h"

void Led_Init(void){
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_Initstructure;
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstructure);
	
	GPIO_SetBits(GPIOA,GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7);
	PWM_SetCompare2(0);
}

void Ledx_Turn_On(uint8_t Num){
	if(Num != 4){
		GPIO_ResetBits(GPIOA,GPIO_Pin_0);
	}
}

void Ledx_Turn_Off(uint8_t Num){
	if(Num != 4){
		GPIO_SetBits(GPIOA,GPIO_Pin_0);
	}
}

