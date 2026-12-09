#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include "Usart.h"

uint8_t Usart_RxBuffer[USART_RX_BUF_SIZE];
uint8_t Usart_ParseBuffer[USART_RX_BUF_SIZE];
volatile uint8_t Usart_RxFlag = 0;
uint8_t Usart_Rx_len = 0;

/**此部分由AI生成 START**/
static char Usart_TxBuffer[USART_TX_BUF_SIZE];
static volatile uint8_t Usart_TxBusy = 0;

int16_t Pitch_FromHost = 0;
int16_t Roll_FromHost  = 0;

/*=====函数定义=====*/
/**
  * 函    数：DMA 初始化
  * 说    明：USART1_RX = DMA1_Channel5，USART1_TX = DMA1_Channel4
  */
static void Usart_DMA_Init(void)
{
	DMA_InitTypeDef DMA_InitStructure;

	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
	DMA_StructInit(&DMA_InitStructure);

	/*---- 接收：USART1_RX -> DMA1_Channel5 ----*/
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&USART1->DR;
	DMA_InitStructure.DMA_MemoryBaseAddr     = (uint32_t)Usart_RxBuffer;
	DMA_InitStructure.DMA_DIR                = DMA_DIR_PeripheralSRC;
	DMA_InitStructure.DMA_BufferSize         = USART_RX_BUF_SIZE;
	DMA_InitStructure.DMA_PeripheralInc      = DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_MemoryInc          = DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	DMA_InitStructure.DMA_MemoryDataSize     = DMA_MemoryDataSize_Byte;
	DMA_InitStructure.DMA_Mode               = DMA_Mode_Normal;   /* IDLE 中断里重装 */
	DMA_InitStructure.DMA_Priority           = DMA_Priority_VeryHigh;
	DMA_InitStructure.DMA_M2M                = DMA_M2M_Disable;
	DMA_Init(DMA1_Channel5, &DMA_InitStructure);
	DMA_Cmd(DMA1_Channel5, ENABLE);
	USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);

	/*---- 发送：USART1_TX -> DMA1_Channel4（只配置，发的时候再装长度）----*/
	DMA_StructInit(&DMA_InitStructure);
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&USART1->DR;
	DMA_InitStructure.DMA_MemoryBaseAddr     = (uint32_t)Usart_TxBuffer;
	DMA_InitStructure.DMA_DIR                = DMA_DIR_PeripheralDST;
	DMA_InitStructure.DMA_BufferSize         = 1;                 /* 发的时候用 DMA_SetCurrDataCounter 改 */
	DMA_InitStructure.DMA_PeripheralInc      = DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_MemoryInc          = DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	DMA_InitStructure.DMA_MemoryDataSize     = DMA_MemoryDataSize_Byte;
	DMA_InitStructure.DMA_Mode               = DMA_Mode_Normal;
	DMA_InitStructure.DMA_Priority           = DMA_Priority_Medium;
	DMA_InitStructure.DMA_M2M                = DMA_M2M_Disable;
	DMA_Init(DMA1_Channel4, &DMA_InitStructure);
	USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);
}

/**
  * 函    数：USART1 初始化（9600-8-N-1，PA9/PA10）
  */
void Usart_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef  NVIC_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);

	/* PA9 = USART1_TX */
	GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/* PA10 = USART1_RX */
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	USART_InitStructure.USART_BaudRate            = 115200;
	USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits            = USART_StopBits_1;
	USART_InitStructure.USART_Parity              = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode                = USART_Mode_Tx | USART_Mode_Rx;
	USART_Init(USART1, &USART_InitStructure);

	Usart_DMA_Init();               /* 先把 DMA 通道挂好，再开串口 */
	USART_Cmd(USART1, ENABLE);

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitStructure.NVIC_IRQChannel                   = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
	NVIC_Init(&NVIC_InitStructure);

	USART_ITConfig(USART1, USART_IT_IDLE, ENABLE);   /* 最后开中断 */
}

/**
  * 函    数：解析 "Pitch:-45 Roll:+45"
  * 说    明：用关键字定位，空格/逗号/换行都不影响，±180 以外判为无效
  */
uint8_t Usart_ParseAngle(const char *str, int16_t *pitch, int16_t *roll)
{
	const char *p;
	const char *r;
	int32_t v;

	if (str == NULL || pitch == NULL || roll == NULL) return 0;

	p = strstr(str, "Pitch:");
	r = strstr(str, "Roll:");
	if (p == NULL || r == NULL) return 0;

	v = atoi(p + 6);
	if (v < -180 || v > 180) return 0;
	*pitch = (int16_t)v;

	v = atoi(r + 5);
	if (v < -180 || v > 180) return 0;
	*roll = (int16_t)v;

	return 1;
}

/* 把一个角度按“整数.小数”追加到 buf，返回新的写入位置；限幅 ±180 防止缓冲区溢出 */
static uint16_t Usart_AppendAngle(char *buf, uint16_t pos, float v)
{
	int32_t  x10 = (int32_t)((v >= 0.0f) ? (v * 10.0f + 0.5f) : (v * 10.0f - 0.5f));
	uint32_t a;

	if (x10 > 1800)  x10 = 1800;
	if (x10 < -1800) x10 = -1800;
	a = (uint32_t)((x10 < 0) ? -x10 : x10);

	return (uint16_t)(pos + sprintf(&buf[pos], "%s%u.%u",
	                                (x10 < 0) ? "-" : "",
	                                (unsigned int)(a / 10u), (unsigned int)(a % 10u)));
}

/**
  * 函    数：角度发送（VOFA+ FireWater 协议，文本 CSV）
  * 说    明：一行 4 个通道，逗号分隔、回车换行结尾，例如
  *           "tgt_mea:12.5,-30.2,11.9,-29.8\r\n"
  *           通道0 目标俯仰，通道1 目标横滚，通道2 实测俯仰，通道3 实测横滚
  *           VOFA+ 接收区能直接看清数值，波形图也能同时画 4 条曲线
  * 参    数：pitch/roll 目标角度(°)，mpitch/mroll 实测角度(°)
  * 返 回 值：无；上一帧还没发完时本次直接跳过
  */
void Usart_SendAngle(float pitch, float roll, float mpitch, float mroll)
{
	uint16_t len;

	/* 上一帧还在发送直接放过，等下一次调用 */
	if (Usart_TxBusy && DMA_GetFlagStatus(DMA1_FLAG_TC4) == RESET) {
		return;
	}
	Usart_TxBusy = 0;

	/* 前缀 tgt_mea 只是给接收区看的，VOFA+ 解析时会自动忽略冒号前的部分 */
	len = (uint16_t)sprintf(Usart_TxBuffer, "tgt_mea:");
	len  = Usart_AppendAngle(Usart_TxBuffer, len, pitch);
	Usart_TxBuffer[len++] = ',';
	len  = Usart_AppendAngle(Usart_TxBuffer, len, roll);
	Usart_TxBuffer[len++] = ',';
	len  = Usart_AppendAngle(Usart_TxBuffer, len, mpitch);
	Usart_TxBuffer[len++] = ',';
	len  = Usart_AppendAngle(Usart_TxBuffer, len, mroll);
	Usart_TxBuffer[len++] = '\r';
	Usart_TxBuffer[len++] = '\n';
	Usart_TxBuffer[len]  = '\0';

	DMA_Cmd(DMA1_Channel4, DISABLE);
	DMA_ClearFlag(DMA1_FLAG_TC4);
	DMA1_Channel4->CMAR = (uint32_t)Usart_TxBuffer;
	DMA_SetCurrDataCounter(DMA1_Channel4, len);
	DMA_Cmd(DMA1_Channel4, ENABLE);
	Usart_TxBusy = 1;
}
/**此部分由AI生成 END**/

void Usart_SendByte(uint16_t Data){
	while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
	USART_SendData(USART1,Data);
}

void Usart_SendArray(uint8_t *Array,uint16_t Length){
	uint16_t i;
	for(i = 0;i < Length;i++){
		Usart_SendByte(Array[i]);
	}
}

void Usart_SendString(char *String){
	uint8_t i;
	for(i = 0;i < String[i] != '\0';i++){
		Usart_SendByte(String[i]);
	}
}

uint32_t Usart_Pow(uint32_t x,uint32_t y){
	uint32_t Result = 1;
	while(y--){
		Result *= x;
	}
	return Result;
}

void Usart_SendNumber(uint32_t Number,uint8_t Length){
	uint8_t i;
	for(i = 0;i < Length;i++){
		Usart_SendByte(Number / Usart_Pow(10,Length - i - 1) % 10 + '0');
	}
}

void Usart_Printf(char *format,...){
	char String[100];
	va_list arg;
	va_start(arg,format);
	vsprintf(String,format,arg);
	va_end(arg);
	Usart_SendString(String);
	
}

/**此部分由AI生成 START**/
/**
  * 函    数：Usart数据接收处理
  * 参    数：无
  * 返 回 值：无
  */
void USART1_IRQHandler(void)
{
    if (USART_GetFlagStatus(USART1,USART_FLAG_IDLE) != RESET)
    {
        uint16_t temp;
        temp = USART1->SR;          // 先读 SR
        temp = USART1->DR;          // 再读 DR，这才是清 IDLE 的正确时序
        (void)temp;
		
        DMA_Cmd(DMA1_Channel5,DISABLE);
        Usart_Rx_len = (uint8_t)(USART_RX_BUF_SIZE  - DMA_GetCurrDataCounter(DMA1_Channel5));
        if (Usart_Rx_len > USART_RX_BUF_SIZE - 1) Usart_Rx_len = USART_RX_BUF_SIZE - 1;
		if (Usart_Rx_len > 0){
			memcpy(Usart_ParseBuffer,Usart_RxBuffer,Usart_Rx_len);
			Usart_ParseBuffer[Usart_Rx_len] = '\0';
			Usart_RxFlag = 1;
		}

        DMA_SetCurrDataCounter(DMA1_Channel5, USART_RX_BUF_SIZE);
        DMA_Cmd(DMA1_Channel5, ENABLE);
    }
}
/**此部分由AI生成 END**/


