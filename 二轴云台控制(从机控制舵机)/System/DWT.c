#include "stm32f10x.h"                  // Device header
#include "DWT.h"

static uint32_t current_cyc = 0;  	/* 当前计次 */
static uint32_t s_last_cyc = 0;   	/* 上次读到的计次，用于查回绕 */
static uint32_t s_wrap_cnt = 0;   	/* 回绕次数，拼成 64 位 */

/**
  * 函    数：DWT初始化(1ms)
  * 参    数：无
  * 返 回 值：无
  */
void DWT_Init(void){
	
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;  /* 1. 总开关 TRCENA */
    DWT_CYCCNT = 0;                                  /* 2. 必须先清零 */
    DWT_CTRL  |= 0x01UL;                             /* 3. CYCCNTENA 使能 */
    s_last_cyc = 0;
    s_wrap_cnt = 0;
	
}

/**此部分由AI生成 START**/
/**
  * 函    数：DWT更新
  * 参    数：无
  * 返 回 值：无
  */
void DWT_Update(void){
	current_cyc = DWT_CYCCNT;
	
	if(current_cyc < s_last_cyc){
		s_wrap_cnt++;
	}
	s_last_cyc = current_cyc;
	
}

/**
  * 函    数：获得当前DWT计时
  * 参    数：无
  * 返 回 值：uint32_t时间刻
  */
uint32_t DWT_Get_ms(void){
	uint64_t total_cyc = ((uint64_t)s_wrap_cnt << 32) | current_cyc;
	return (uint32_t)(total_cyc / (SystemCoreClock / 1000));
}
/**此部分由AI生成 END**/
