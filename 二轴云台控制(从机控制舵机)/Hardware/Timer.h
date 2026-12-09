#ifndef _Timer_H
#define _Timer_H

/*======变量声明======*/
extern uint8_t Key_Scan_Flag;
extern uint8_t PID_Calculate_Flag;

/*=======函数声明=======*/
void Timer_1ms_Init(void);
void Timer_PWM_Init(void);

#endif
