#ifndef __KEY_H
#define __KEY_H

/*=====配置宏定义=====*/
#define Key_Rcc_GPIO	RCC_APB2Periph_GPIOA
#define Key_Rcc_Tim		RCC_APB1Periph_TIM2
#define Key_GPIO		GPIOA
#define Key_Tim			TIM2
#define Key_Tim_IRQn	TIM2_IRQn
#define Key1_Pin		GPIO_Pin_0
#define Key2_Pin		GPIO_Pin_1
#define Key3_Pin		GPIO_Pin_2
#define Key4_Pin		GPIO_Pin_3
#define Key_Scan_T_ms	10

/*=====结构体配置=====*/
typedef enum{
	IDLE = 0,
	DEBOUNCE,
	PRESSED,
	WAIT_DOUBLE,
	LONG_PRESSED,
}Key_State_t;

typedef enum{
	NONE = 0,
	SINGLE,
	DOUBLE,
	LONG,
	REPEAT,
}Key_Event_t;

typedef struct{
	uint16_t key_Pin;
	uint8_t timer;
	uint8_t click_cnt;
	Key_State_t state;
	Key_Event_t event;
}Key_t;

/*======变量声明======*/
extern Key_t key1;
extern Key_t key2;
extern Key_t key3;
extern Key_t key4;

/*======函数声明======*/
void Key_Init(void);
void Key_Tim_Init(void);
void Key_Scan(Key_t* key);



#endif
