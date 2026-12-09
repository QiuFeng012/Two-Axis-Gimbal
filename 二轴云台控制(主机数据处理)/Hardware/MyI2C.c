#include "stm32f10x.h"                  // Device header
#include "MyI2C.h"

/*=====函数定义=====*/
/**
  * 函    数：I2C初始化
  * 参    数：无
  * 返 回 值：无
  */
void MyI2C_Init(void){

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1,ENABLE);
	RCC_APB2PeriphClockCmd(I2C_Rcc_GPIO,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
	GPIO_InitStructure.GPIO_Pin = I2C_Pin_1 | I2C_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(I2C_GPIO,&GPIO_InitStructure);
	
	I2C_InitTypeDef I2C_InitStructure;
	I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
	I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
	I2C_InitStructure.I2C_ClockSpeed = 50000;
	I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
	I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
	I2C_InitStructure.I2C_OwnAddress1 = 0x00;
	I2C_Init(I2C_I2C,&I2C_InitStructure);
	
	I2C_Cmd(I2C_I2C, ENABLE);
}

/**此部分由AI生成 START**/
/**
  * 函    数：I2C超时检测
  * 参    数：event：I2C事件
  * 返 回 值：无
  */
static uint8_t I2C_WaitEvent(uint32_t event)
{
	uint32_t t = 20000;
	
	while (I2C_CheckEvent(I2C_I2C, event) != SUCCESS)
	{
		if (--t == 0)
		{
			return 0;
		}
	}
	
	return 1;
}

/**
  * 函    数：I2C发送字节
  * 参    数：buf：接收数据组，len：接收数据组长
  * 返 回 值：无
  */
uint8_t MyI2C_SendBytes(const uint8_t *buf, uint8_t len)
{
	uint8_t i;
	
	if ((buf == 0) || (len == 0) || (len > 16))
	{
		return 2;
	}
	
	I2C_GenerateSTART(I2C_I2C,ENABLE);
	if (!I2C_WaitEvent(I2C_EVENT_MASTER_MODE_SELECT))
	{
		goto err;
	}
	
	/*标准库不会左移，这里必须传 8 位形式（7 位地址 << 1），否则实际寻址会变成地址的一半*/
	I2C_Send7bitAddress(I2C_I2C,I2C1_OWN_ADDRESS << 1,I2C_Direction_Transmitter);
	if (!I2C_WaitEvent(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED))
	{
		goto err;
	}
	
	for (i = 0; i < len; i++)
	{
		I2C_SendData(I2C_I2C,buf[i]);
		
		if (i < (len - 1))
		{
			/*中间字节：TXE 置位即可继续写下一个*/
			if (!I2C_WaitEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTING))
			{
				goto err;
			}
		}
		else
		{
			/*最后一个字节：必须等 BTF，再发 STOP，否则可能把最后一位截掉*/
			if (!I2C_WaitEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED))
			{
				goto err;
			}
		}
	}
	
	I2C_GenerateSTOP(I2C_I2C,ENABLE);
	return 0;
	
err:
	I2C_GenerateSTOP(I2C_I2C,ENABLE);		/*先释放总线*/
	I2C_SoftwareResetCmd(I2C_I2C,ENABLE);	/*复位外设，清 AF / BERR 等错误标志*/
	I2C_SoftwareResetCmd(I2C_I2C,DISABLE);
	MyI2C_Init();						/*复位后必须重新配置并使能，下次还能用*/
	return 1;
}

/**
  * 函    数：I2C整合姿态角
  * 参    数：Pitch：俯仰角，Roll：横滚角
  * 返 回 值：uint8_t
  */
uint8_t I2C_STM_SendAngle(float Pitch, float Roll)
{
	union
	{
		float f;
		uint8_t b[4];
	} u;
	uint8_t buf[8];
	
	u.f = Pitch;
	buf[0] = u.b[0];
	buf[1] = u.b[1];
	buf[2] = u.b[2];
	buf[3] = u.b[3];
	
	u.f = Roll;
	buf[4] = u.b[0];
	buf[5] = u.b[1];
	buf[6] = u.b[2];
	buf[7] = u.b[3];
	
	return MyI2C_SendBytes(buf,8);
}
/**此部分由AI生成 END**/
