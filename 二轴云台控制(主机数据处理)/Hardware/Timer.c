#include "stm32f10x.h"                  // Device header
#include "PWM.h"
#include "Key.h"
#include "PID.h"
#include "MyI2C.h"

/*=====工程变量=====*/
uint8_t I2C_Usart_SendAngle_Flag 	= 0;
uint8_t I2C_Usart_SendAngle_Cnt 	= 0;
uint8_t Key_Scan_Flag 				= 0;
uint8_t Key_Scan_Cnt 				= 0;

/*=====函数定义=====*/
/**
  * 函    数：Timer对于Key的初始化(1ms)
  * 参    数：无
  * 返 回 值：无
  */
void Timer_1ms_Init(void){
	
	RCC_APB1PeriphClockCmd(Key_Rcc_Tim,ENABLE);
	
	TIM_InternalClockConfig(Key_Tim);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseStructInit(&TIM_TimeBaseInitStructure);
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 1000 - 1;	//ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;	//PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(Key_Tim,&TIM_TimeBaseInitStructure);
	
	TIM_ClearFlag(Key_Tim,TIM_FLAG_Update);
	TIM_ITConfig(Key_Tim,TIM_IT_Update,ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = Key_Tim_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_Cmd(Key_Tim,ENABLE);
}

/**
  * 函    数：Timer对于PWM的初始化(20ms)
  * 参    数：无
  * 返 回 值：无
  */
void Timer_PWM_Init(void){
	TIM_InternalClockConfig(PWM_TIM);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseStructInit(&TIM_TimeBaseInitStructure);
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_Period = 20000 - 1;			//ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;			//PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(PWM_TIM,&TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;							//CCR
	TIM_OC1Init(PWM_TIM,&TIM_OCInitStructure);
	TIM_OC2Init(PWM_TIM,&TIM_OCInitStructure);
	
	TIM_CtrlPWMOutputs(PWM_TIM, ENABLE);
	
	TIM_Cmd(PWM_TIM,ENABLE);
}

/**
  * 函    数：Timer定时中断
  * 参    数：无
  * 返 回 值：无
  */
void TIM2_IRQHandler(void){
	if(TIM_GetITStatus(TIM2,TIM_IT_Update) != RESET){
		
		/*=====I2C_Usart传输定时=====*/
		if(++I2C_Usart_SendAngle_Cnt >= I2C_T_ms){
			I2C_Usart_SendAngle_Flag = 1;
			I2C_Usart_SendAngle_Cnt = 0;
		}
		
		/*=====按键轮询定时=====*/
		if(++Key_Scan_Cnt >= Key_Scan_T_ms){
			Key_Scan_Flag = 1;
			Key_Scan_Cnt = 0;
		}
		
		/*=====清中断标志=====*/
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
}


