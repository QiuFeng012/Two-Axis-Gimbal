#include "stm32f10x.h"                 // Device header
#include "Key.h"
#include "Timer.h"

/*=====工程变量=====*/
Key_t key1 = {Key1_Pin,0,0,IDLE,NONE};
Key_t key2 = {Key2_Pin,0,0,IDLE,NONE};
Key_t key3 = {Key3_Pin,0,0,IDLE,NONE};
Key_t key4 = {Key4_Pin,0,0,IDLE,NONE};

/*=====函数定义=====*/
/**
  * 函    数：按键初始化
  * 参    数：无
  * 返 回 值：无
  */
void Key_Init(void){
	
	RCC_APB2PeriphClockCmd(Key_Rcc_GPIO, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = Key1_Pin | Key2_Pin | Key3_Pin | Key4_Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(Key_GPIO, &GPIO_InitStructure);
}

/**
  * 函    数：按键初始化+Timer初始化(1ms)
  * 参    数：无
  * 返 回 值：无
  */
void Key_Tim_Init(void){
	Key_Init();
	Timer_1ms_Init();
}

/**
  * 函    数：按键状态轮询+按键事件辨识
  * 参    数：按键结构体Key_t
  * 返 回 值：无
  */
void Key_Scan(Key_t* key){
	switch(key->state){
		case(IDLE):
			if(GPIO_ReadInputDataBit(Key_GPIO,key->key_Pin) == RESET){
				key->state = DEBOUNCE;
				key->timer = 0;
			}
			break;
		case(DEBOUNCE):
			if(++key->timer >= 2){
				if(GPIO_ReadInputDataBit(Key_GPIO,key->key_Pin) == RESET){
					key->state = PRESSED;
					key->timer = 0;
				}
			}
			else{
				key->state = IDLE;
			}
			break;
		case(PRESSED):
			if(GPIO_ReadInputDataBit(Key_GPIO,key->key_Pin) == SET){
				key->click_cnt++;
				key->state = WAIT_DOUBLE;
				key->timer = 0;
			}
			else{
				if(++key->timer >= 100){
					key->event = LONG;
					key->state = LONG_PRESSED;
					key->timer = 0;
				}
			}
			break;
		case(WAIT_DOUBLE):
			if(GPIO_ReadInputDataBit(Key_GPIO,key->key_Pin) == RESET){
				key->state = DEBOUNCE;
			}
			else if(++key->timer >= 30){
				if(key->click_cnt == 1){
					key->event = SINGLE;
				}
				else if(key->click_cnt >= 2){
					key->event = DOUBLE;
				}
				key->click_cnt = 0;
				key->state = IDLE;
			}
			break;
		case(LONG_PRESSED):
			if(GPIO_ReadInputDataBit(Key_GPIO,key->key_Pin) == SET){
				key->state = IDLE;
			}
			else{
				if(++key->timer >= 20){
					key->event = REPEAT;
				}
			}
	}
}


