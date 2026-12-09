#ifndef __MPU6050_H
#define __MPU6050_H

/*=====配置宏定义=====*/
#define MPU6050_Rcc_I2C				RCC_APB1Periph_I2C2
#define MPU6050_Rcc_GPIO			RCC_APB2Periph_GPIOB
#define MPU6050_GPIO				GPIOB
#define MPU6050_I2C					I2C2
#define MPU6050_SCL_Pin				GPIO_Pin_10
#define MPU6050_SDA_Pin				GPIO_Pin_11

#define MPU6050_ADDRESS				0xD0		//MPU6050的I2C从机地址


#define RAD_TO_DEG					57.2958f
#define ALPHA					    0.96f
#define dt_s						0.005

/*======函数声明======*/
void MPU6050_WriteReg(uint8_t RegAddress, uint8_t Data);
uint8_t MPU6050_ReadReg(uint8_t RegAddress);

void MPU6050_Init(void);
uint8_t MPU6050_GetID(void);
void MPU6050_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ, 
						int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ);
void MPU6050_GetAngle(float* MPU6050_Pitch,float* MPU6050_Roll);

#endif
