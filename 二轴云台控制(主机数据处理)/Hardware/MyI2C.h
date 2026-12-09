#ifndef _MyI2C_H
#define _MyI2C_H

/*=====配置宏定义=====*/
/**此部分由AI生成 START**/
/* 从机（I2C1）的 7 位自身地址，要和从机 MyI2C.c 里的 I2C1_OWN_ADDRESS 保持一致 */
#define I2C1_OWN_ADDRESS			0x0A
/**此部分由AI生成 END**/
#define I2C_Rcc_GPIO				RCC_APB2Periph_GPIOB
#define I2C_Rcc_I2C					RCC_APB1Periph_I2C1
#define I2C_GPIO					GPIOB
#define I2C_I2C						I2C1
#define I2C_Pin_1					GPIO_Pin_6
#define I2C_Pin_2					GPIO_Pin_7
#define I2C_T_ms					5

/*======函数声明======*/
void MyI2C_Init(void);
uint8_t MyI2C_SendBytes(const uint8_t *buf, uint8_t len);
uint8_t MyI2C_STM_SendData_4Byte(uint8_t Data1,uint8_t Data2,uint8_t Data3,uint8_t Data4);
uint8_t I2C_STM_SendAngle(float Pitch, float Roll);

#endif
