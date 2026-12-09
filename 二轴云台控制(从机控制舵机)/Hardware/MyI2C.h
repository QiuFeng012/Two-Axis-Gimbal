#ifndef _MyI2C_H
#define _MyI2C_H

/*=====配置宏定义=====*/
/**此部分由AI生成 START**/
#define I2C1_OWN_ADDRESS	0x0A	/* 从机 7 位地址，必须和主机 MyI2C.h 的 I2C2_OWN_ADDRESS 一致 */
#define I2C_ANGLE_FRAME_LEN	8		/* 一帧 = Pitch(4B) + Roll(4B) */
/**此部分由AI生成 END**/

/*=====变量声明=====*/
extern volatile uint8_t RxBuffer[64];
extern volatile uint8_t Rx_Data_Flag;
extern volatile uint8_t RxIndex;
extern volatile uint8_t RxLen;					/*此部分由AI生成：本帧长度，STOP 时锁定*/

/*=====函数声明=====*/
void MyI2C_Init(void);
uint8_t MyI2C_GetAngle(float *Pitch, float *Roll);	/*此部分由AI生成*/

#endif




