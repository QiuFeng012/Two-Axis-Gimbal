#ifndef _DWT_H
#define _DWT_H

/*=====配置宏定义=====*/
#define DWT_CTRL      (*(volatile uint32_t *)0xE0001000UL)
#define DWT_CYCCNT    (*(volatile uint32_t *)0xE0001004UL)

/*======函数声明======*/
void DWT_Init(void);
void DWT_Update(void);
uint32_t DWT_Get_ms(void);

#endif
