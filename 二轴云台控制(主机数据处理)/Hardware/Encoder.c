#include "stm32f10x.h"                  // Device header
#include "Project.h"

/*=====工程变量=====*/
int16_t Encoder_cnt;
uint8_t Encoder_Control_Flag = 0;

/*=====函数定义=====*/
/**
  * 函    数：Encoder初始化
  * 参    数：无
  * 返 回 值：无
  */
void Encoder_Init(void){

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	
	GPIO_InitTypeDef GPIO_Initstructure;
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstructure);
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource0);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource1);
	
	EXTI_InitTypeDef EXTI_InitStructure;
	EXTI_InitStructure.EXTI_Line = EXTI_Line0 | EXTI_Line1;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&EXTI_InitStructure);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
	NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);
	
}

/**
  * 函    数：Encoder中断函数，解析顺时针旋转得到的结果
  * 参    数：无
  * 返 回 值：无
  */
void EXTI0_IRQHandler(void){			//正向
	if(EXTI_GetITStatus(EXTI_Line0) == SET){
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1) == RESET){
			if(Control_Mode == CONTROL_MODE_ENCODER){
				if(Encoder_Control_Flag){
					if(Pitch < 90){
						Pitch += 5;
					}
				}
				else{
					if(Roll < 90){
						Roll += 5;
					}
				}
			}
		}
		EXTI_ClearITPendingBit(EXTI_Line0);
	}
}

/**
  * 函    数：Encoder中断函数，解析逆时针旋转得到的结果
  * 参    数：无
  * 返 回 值：无
  */
void EXTI1_IRQHandler(void){			//反向
	if(EXTI_GetITStatus(EXTI_Line1) == SET){
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0) == RESET){
			if(Control_Mode == CONTROL_MODE_ENCODER){
				if(Encoder_Control_Flag){
					if(Pitch > -90){
						Pitch -= 5;
					}
				}
				else{
					if(Roll > -90){
						Roll -= 5;
					}
				}
			}
		}
		EXTI_ClearITPendingBit(EXTI_Line1);
	}
}
