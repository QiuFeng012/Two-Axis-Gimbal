#ifndef _PWM_H
#define _PWM_H

/*=====配置宏定义=====*/
#define	PWM_Rcc_TIM			RCC_APB2Periph_TIM1
#define	PWM_Rcc_GPIO		RCC_APB2Periph_GPIOA
#define	PWM_GPIO			GPIOA
#define	PWM_TIM				TIM1
#define	PWM1_Pin			GPIO_Pin_8
#define	PWM2_Pin			GPIO_Pin_9

/*=====函数声明=====*/
void PWM_Servo_Init(void);
void PWM_SetCompare1(uint16_t Compare);
void PWM_SetCompare2(uint16_t Compare);

#endif
