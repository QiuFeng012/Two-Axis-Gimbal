#include "stm32f10x.h"                  // Device header
#include "MyI2C.h"

/*=====工程变量=====*/
volatile uint8_t RxBuffer[64];	
volatile uint8_t Rx_Data_Flag = 0;			
volatile uint8_t RxIndex = 0;				
/**此部分由AI生成 START**/
volatile uint8_t RxLen   = 0;				/* 上一帧的完整长度（STOP 时锁定） */
/**此部分由AI生成 END**/

/*=====函数定义=====*/
/**
  * 函    数：I2C初始化
  * 参    数：无
  * 返 回 值：无
  */
void MyI2C_Init(void){

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
	I2C_InitTypeDef I2C_InitStructure;
	I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
	I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
	I2C_InitStructure.I2C_ClockSpeed = 50000;
	I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
	I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
	I2C_InitStructure.I2C_OwnAddress1 = (I2C1_OWN_ADDRESS << 1);
	I2C_Init(I2C1,&I2C_InitStructure);
	
	I2C_Cmd(I2C1,ENABLE);
	
	I2C_ITConfig(I2C1,I2C_IT_EVT | I2C_IT_BUF,ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = I2C1_EV_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
}

/**此部分由AI生成 START**/
/**
  * 函    数：I2C1 事件中断 —— 从机接收
  * 说    明：只负责“收齐一帧 + 置标志”，全程无延时、无阻塞
  */
void I2C1_EV_IRQHandler(void)
{
	uint16_t sr2;

	/* ---------- 1. ADDR：主机寻址成功 ---------- */
	if (I2C_GetITStatus(I2C1, I2C_IT_ADDR) != RESET)
	{
		
		sr2 = I2C_ReadRegister(I2C1, I2C_Register_SR2);

		if ((sr2 & 0x0004) == 0)		/* TRA = 0：主机要写，本机做接收 */
		{
			RxIndex = 0;				/* 新的一帧，计数清零 */
			Rx_Data_Flag = 0;			/* 旧帧作废，等这一帧 STOP 后再置 1 */
		}
		else							/* TRA = 1：主机要读，本工程用不到 */
		{
			I2C_SendData(I2C1, 0xFF);	/* 兜底：塞一个字节，别让从机把 SCL 拉死 */
		}
	}

	/* ---------- 2. RXNE：收到一个字节 ---------- */
	if (I2C_GetITStatus(I2C1, I2C_IT_RXNE) != RESET)
	{
		uint8_t data = I2C_ReceiveData(I2C1);	/* 读 DR：硬件自动清 RXNE，同时放开 SCL */

		if (RxIndex < 64)
		{
			RxBuffer[RxIndex++] = data;
		}
		else
		{
			RxIndex = 64;			/* 超长：多余字节丢掉 */
		}
	}

	/* ---------- 3. STOPF：一帧结束 ---------- */
	if (I2C_GetITStatus(I2C1, I2C_IT_STOPF) != RESET)
	{
		/* 清 STOPF 的标准时序：读 SR1（上面已读）后“写 CR1”，
		   所以把原值写回去；别用 I2C1->CR1 |= 0x0000 这种写法 */
		I2C1->CR1 = I2C1->CR1;

		RxLen = RxIndex;			/* 锁定本帧长度 */

		if (RxIndex > 0)
		{
			Rx_Data_Flag = 1;		/* 通知主循环：新的一帧到了 */
		}
	}
}

/**
  * 函    数：从机取一帧角度
  * 参    数：Pitch / Roll —— 输出，单位 °
  * 返 回 值：1 = 取到一帧新的合法数据；0 = 没新数据 / 帧不完整 / 数值非法
  * 说    明：只能在主循环调用，不要在中断里调用
  */
uint8_t MyI2C_GetAngle(float *Pitch, float *Roll)
{
	uint8_t buf[I2C_ANGLE_FRAME_LEN];
	uint8_t i, len = 0;
	union
	{
		float   f;
		uint8_t b[4];
	} u;

	if ((Pitch == 0) || (Roll == 0))
	{
		return 0;
	}

	/* 判标志、清标志、拷数据一口气做完，防止拷到一半被新帧覆盖 */
	__disable_irq();

	if (Rx_Data_Flag == 0)
	{
		__enable_irq();
		return 0;
	}

	Rx_Data_Flag = 0;
	len = RxLen;
	if (len > I2C_ANGLE_FRAME_LEN)
	{
		len = I2C_ANGLE_FRAME_LEN;
	}
	for (i = 0; i < len; i++)
	{
		buf[i] = RxBuffer[i];
	}

	__enable_irq();

	if (len != I2C_ANGLE_FRAME_LEN)		/* 帧长不对，整帧丢掉 */
	{
		return 0;
	}

	/* 主机按字节发的小端 float，这里按字节还原，和 CPU 大小端无关 */
	for (i = 0; i < 4; i++)
	{
		u.b[i] = buf[i];
	}
	*Pitch = u.f;

	for (i = 0; i < 4; i++)
	{
		u.b[i] = buf[4 + i];
	}
	*Roll = u.f;

	/* 防呆：错帧（NaN / 离谱角度）不喂 PID */
	if ((*Pitch != *Pitch) || (*Roll != *Roll))
	{
		return 0;
	}
	if ((*Pitch > 180.0f) || (*Pitch < -180.0f) ||
	    (*Roll  > 180.0f) || (*Roll  < -180.0f))
	{
		return 0;
	}

	return 1;
}
/**此部分由AI生成 END**/
