#ifndef _Usart_H
#define _Usart_H

#define USART_RX_BUF_SIZE 				64
#define USART_TX_BUF_SIZE				64

extern uint8_t Usart_RxBuffer[64];
extern uint8_t Usart_ParseBuffer[64];
extern volatile uint8_t Usart_RxFlag;
extern uint8_t Usart_Rx_len;

void Usart_Init(void);
/**此部分由AI生成 START**/
/* 解析 "Pitch:-45 Roll:+45"，成功返回 1 */
uint8_t Usart_ParseAngle(const char *str, int16_t *pitch, int16_t *roll);
/* 发送 VOFA+ FireWater 帧：目标俯仰,目标横滚,实测俯仰,实测横滚（文本 CSV，4 通道） */
void Usart_SendAngle(float pitch, float roll, float mpitch, float mroll);
/**此部分由AI生成 END**/

void Usart_SendByte(uint16_t Data);
void Usart_SendArray(uint8_t *Array,uint16_t Length);
void Usart_SendString(char *String);
void Usart_SendNumber(uint32_t Number,uint8_t Length);
void Usart_Printf(char *format,...);


#endif
