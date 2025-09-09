#ifndef	RF_SPI_H
#define	RF_SPI_H

#include "main.h"

#define RF_SPI 3
/*********************************************** 三线SPI ***********************************************************/
#if RF_SPI == 3//-------------------------------------------------------------------------------

#define DATA_port		GPIOA
#define DATA_pin		GPIO_PIN_0
#define CSN_port		GPIOA
#define CSN_pin			GPIO_PIN_1
#define SCK_port		GPIOB
#define SCK_pin			GPIO_PIN_0

#define CSN_Low		            HAL_GPIO_WritePin(CSN_port, CSN_pin, GPIO_PIN_RESET)
#define CSN_High		          HAL_GPIO_WritePin(CSN_port, CSN_pin, GPIO_PIN_SET)

#define SCK_High            HAL_GPIO_WritePin(SCK_port, SCK_pin	, GPIO_PIN_SET)
#define SCK_Low              HAL_GPIO_WritePin(SCK_port, SCK_pin	, GPIO_PIN_RESET)

#define SPI_DATA_High         HAL_GPIO_WritePin(DATA_port, DATA_pin, GPIO_PIN_SET)
#define SPI_DATA_Low         HAL_GPIO_WritePin(DATA_port, DATA_pin, GPIO_PIN_RESET)

#define Read_DATA            HAL_GPIO_ReadPin(DATA_port,DATA_pin)

/*********************************************** 四线SPI ***********************************************************/
#else//-----------------------------------------------------------------------------------------

#define SPI_MISO_GPIO_PIN         GPIO_PIN_1 //PF1
#define SPI_MOSI_GPIO_PIN         GPIO_PIN_3 //PF3
#define SPI_SCK_GPIO_PIN          GPIO_PIN_0 //PA0
#define SPI_CSN_GPIO_PIN          GPIO_PIN_1 //PA1

#define SCK_High                  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);
#define SCK_Low                   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);

#define SPI_MOSI_High             HAL_GPIO_WritePin(GPIOF, GPIO_PIN_3, GPIO_PIN_SET);
#define SPI_MOSI_Low              HAL_GPIO_WritePin(GPIOF, GPIO_PIN_3, GPIO_PIN_RESET);

#define CSN_Low		              HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
#define CSN_High		          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);

#define Read_MISO                 HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_1)

#endif//---------------------------------------------------------------------------------------

/*********************************************** 函数声明 ***********************************************************/

void RF_GPIO_Init(void);
void RF_SPI_Init(void);
void SPI_Write_Byte(unsigned char buff);
unsigned char SPI_Read_Byte(void);
void SPI_Write_Reg(unsigned char RfAdress,unsigned char RfData);
unsigned char SPI_Read_Reg(unsigned char RfAdress);
void Write_RF_Buff(unsigned char RFAdress , unsigned char *pBuff , unsigned char Len);
void Read_RF_Buff(unsigned char RFAdress , unsigned char *pBuff , unsigned char Len);

#endif

