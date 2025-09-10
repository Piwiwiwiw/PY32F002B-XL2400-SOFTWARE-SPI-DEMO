#ifndef __XL2400P_H
#define __XL2400P_H
//-------------------------------------------
#include "main.h"
//-------------------------------------------

#define DATA_port		GPIOC
#define DATA_pin			GPIO_PIN_0	
#define CSN_port			GPIOA
#define CSN_pin			GPIO_PIN_3
#define SCK_port			GPIOA
#define SCK_pin			GPIO_PIN_4

#define CSN_Low()		              HAL_GPIO_WritePin(CSN_port, CSN_pin, GPIO_PIN_RESET);
#define CSN_High()		              HAL_GPIO_WritePin(CSN_port, CSN_pin, GPIO_PIN_SET);

#define SCK_High()                  HAL_GPIO_WritePin(SCK_port, SCK_pin	, GPIO_PIN_SET);
#define SCK_Low()                   HAL_GPIO_WritePin(SCK_port, SCK_pin	, GPIO_PIN_RESET);

#define SPI_DATA_High()             HAL_GPIO_WritePin(DATA_port, DATA_pin, GPIO_PIN_SET);
#define SPI_DATA_Low()              HAL_GPIO_WritePin(DATA_port, DATA_pin, GPIO_PIN_RESET);

#define Read_DATA()                 HAL_GPIO_ReadPin(DATA_port,DATA_pin)




/*********************************************************************/
/***************************** SPI函数声明*****************************/
/*********************************************************************/

void XL2400P_SPI_Init(void);
unsigned char RF_SPI_Read_Reg(unsigned char RF_Reg);
void RF_SPI_Write_Reg(unsigned char RF_Reg,unsigned char W_Data);
void RF_Read_Buff(unsigned char RF_Reg , unsigned char *pBuff , unsigned char Len);
void RF_Write_Buff(unsigned char RF_Reg , unsigned char *pBuff , unsigned char Len);


/*********************************************************************/
/************************* 寄存器地址定义 *****************************/
/*********************************************************************/

#define CFG_TOP				(0X00)
#define	EN_AA				(0X01)
#define	EN_RXADDR			(0X02)
#define	SETUP_AW			(0X03)
#define	SETUP_RETR			(0X04)
#define	RF_CH				(0X05)
#define	RF_SETUP			(0X06)
#define	RF_STATUS			(0X07)
#define	OBSERVE_TX			(0X08)
#define	RSSI				(0X09)
#define	RX_ADDR_P0			(0X0A)
#define	RX_ADDR_P1			(0X0B)
#define	RX_ADDR_P2			(0X2)
#define	RX_ADDR_P3			(0X3)
#define	RX_ADDR_P4			(0X4)
#define	RX_ADDR_P5			(0X5)
#define	RX_ADDR_P2TOP5		(0X0C)
#define	BER_RESULT			(0X0D)
#define	AGC_SETTING			(0X0E)
#define	PGA_SETTING			(0X0F)
#define	TX_ADDR				(0X10)
#define	RX_PW_PX			(0X11)
#define	ANALOG_CFG0			(0X12)
#define	ANALOG_CFG1			(0X13)
#define	ANALOG_CFG2			(0X14)
#define	ANALOG_CFG3			(0X15)
#define	STATUS_FIFO			(0X17)
#define	RSSIREC				(0X18)
#define	TXPROC_CFG			(0X19)
#define	RXPROC_CFG			(0X1A)	
#define	DYNPD				(0X1C)
#define	FEATURE				(0X1D)
#define	RAMP_CFG			(0X1E)

/*********************************************************************/
/*************************** 操作指令定义 *****************************/
/*********************************************************************/

#define	R_REGISTER		    0x00 //读寄存器指令                        				
#define	W_REGISTER		    0x20 //写寄存器指令
#define R_RX_PLOAD 			0x61 //读接收数据指令
#define W_TX_PLOAD			0xA0 //写发射数据指令
#define FLUSH_TX			0xE1 //清空TX-FIFO指令   
#define FLUSH_RX			0xE2 //清空RX-FIFO指令 
#define R_RX_PL_WID			0x60 //读RX-FIFO数据长度指令
#define W_ACK_PLOAD			0xA8
#define W_TX_PLOAD_NOACK	0xB0
#define CMD_NOP				0xFF //空操作

/*********************************************************************/
/********************* 状态寄存器标记位定义 ****************************/
/*********************************************************************/
#define RX_DR    		(0x40) //接收到数据中断标志位
#define TX_DS    		(0x20) //发送数据完成中断标志位
#define MAX_RT   		(0x10) //达到最大发送次数中断标志位

/*********************************************************************/
/*************************** 通讯速率令定义****************************/
/*********************************************************************/

#define C_DR_1M                 0x02						//1Mpbs					
#define C_DR_250K               0x22					   //250Kpbs

/***********************************************************************************************************/
/******************************************** 发射功率定义 **************************************************/
/***********************************************************************************************************/
/*******************
1M速率只能使用0dBm
250K可以使用全部的功率
*******************/
#define	C_RF10dBm               0x3f                            				// 10dBm
#define	C_RF9dBm                0x38                            				// 9dbm
#define	C_RF8dBm                0x34                            				// 8dbm
#define	C_RF7dBm                0x30                            				// 7dbm
#define	C_RF6dBm                0x2c                            				// 6dbm
#define	C_RF5dBm                0x28                            				// 5dbm
#define	C_RF4dBm                0x24                            				// 4dbm
#define	C_RF3dBm                0x20                            				// 3dbm
#define	C_RF2dBm                0x14                            				// 2dbm
#define	C_RF0dBm                0x10                            				// 0dBm
#define	C_RF_2dBm               0x0c                            				// -2dBm
#define	C_RF_6dBm               0x08                            				// -6dBm
#define	C_RF_12dBm              0x04                            				// -12dBm
#define	C_RF_18dBm              0x02                            				// -18dBm
#define	C_RF_24dBm              0x01                            				// -24dBm

void RF_Reset(void);
void RF_Sleep(void);
void RF_Rx_Mode(void);
void RF_Tx_Mode(void);
void RF_Set_Chn(unsigned char Chn);
void RF_Set_Power(unsigned char Power);
void RF_Refresh_State(void);
void XL2400P_Init(void);
unsigned char RF_TX_Data(unsigned char* tx_buff);
unsigned char RF_RX_Data(unsigned char* rx_buff);

/***********************************************************************************************************/
/******************************************* 用户自定义参数 *************************************************/
/***********************************************************************************************************/

#define RF_TX_Power             C_RF6dBm    //功率配置
#define RF_BAUD                 C_DR_250K   //速率配置
#define RF_PACKET_SIZE			8           //包长配置中

#define RF_Mode 0                           //模式配置 只对main函数有效





#endif

