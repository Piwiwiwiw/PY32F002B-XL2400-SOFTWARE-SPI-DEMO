#include "RF_SPI.h"


extern SPI_HandleTypeDef hspi1;


#if RF_SPI == 3/*****************************************************************************************************/
//射频GPIO引脚初始化
void RF_GPIO_Init(void)
{
		__HAL_RCC_GPIOA_CLK_ENABLE();  
		__HAL_RCC_GPIOB_CLK_ENABLE();	
    GPIO_InitTypeDef GPIO_InitStruct = {0};
		
		GPIO_InitStruct.Pin = CSN_pin;  // SPI1 SCK, MISO, MOSI
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;  // ??????
    GPIO_InitStruct.Pull = GPIO_NOPULL;      // ??????
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;  // ??
    HAL_GPIO_Init(CSN_port, &GPIO_InitStruct);
		CSN_High();

		GPIO_InitStruct.Pin = SCK_pin;  // SPI1 SCK, MISO, MOSI
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;  // ??????
    GPIO_InitStruct.Pull = GPIO_NOPULL;      // ??????
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;  // ??
		GPIO_InitStruct.Alternate = GPIO_AF0_SPI1;
    HAL_GPIO_Init(SCK_port, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = DATA_pin;  // SPI1 SCK, MISO, MOSI
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;  // ??????
    GPIO_InitStruct.Pull = GPIO_NOPULL;      // ??????
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;  // ??
		GPIO_InitStruct.Alternate = GPIO_AF0_SPI1;
    HAL_GPIO_Init(DATA_port, &GPIO_InitStruct);
}




#else/*****************************************************************************************************/

//射频GPIO引脚初始化
void RF_GPIO_Init(void)
{
	/*使能模块时钟*/
	__HAL_RCC_GPIOF_CLK_ENABLE();//PF
	__HAL_RCC_GPIOA_CLK_ENABLE();//PA

	GPIO_InitTypeDef   GPIO_InitStruct;
	/* MISO */
    GPIO_InitStruct.Pin   = GPIO_PIN_1;
	GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull  = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	
	HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

	/* MOSI */
	GPIO_InitStruct.Pin   = GPIO_PIN_3;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	
	HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

	/* SCK */
    GPIO_InitStruct.Pin   = GPIO_PIN_0;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	/* CSN */
	GPIO_InitStruct.Pin   = GPIO_PIN_1;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

//SPI写数据（1字节）
//参数 需要写入的数据
void SPI_Write_Byte(unsigned char buff)
{
    for(unsigned char i = 0; i < 8; i++)
	{
        SCK_Low;

        if(buff & 0x80)
		{
            SPI_MOSI_High;
		}
        else
		{
            SPI_MOSI_Low;
		}

        buff = buff << 1;

        SCK_High;
    }
    SPI_MOSI_High;
    SCK_Low;
}

//SPI读数据（1字节）
//返回 读取到的数据
unsigned char SPI_Read_Byte(void)
{  
    unsigned char  buff = 0;

    for(unsigned char i = 0; i < 8; i++)
    {
        SCK_Low;
        buff = buff << 1;
        SCK_High;
        if(Read_MISO)
		{
			buff |= 0x01;
		}         
    }
    SCK_Low;

    return buff;
}

#endif/*****************************************************************************************************/

//SPI通讯初始化
void RF_SPI_Init(void)
{
	RF_GPIO_Init();
	CSN_High();
}

//SPI写数据到寄存器
//参数1 寄存器地址+写指令
//参数2 需要写入的数据
void SPI_Write_Reg(unsigned char RfAdress,unsigned char RfData)
{
	unsigned char buff[2] = {RfAdress, RfData};
	CSN_Low();//????
	HAL_SPI_Transmit(RF_hSPI, buff, 2, HAL_MAX_DELAY);
	CSN_High();//???
}

//SPI从寄存器读取数据
//参数 寄存器地址+读指令
//返回 读取到的数据
unsigned char SPI_Read_Reg(unsigned char RfAdress)
{
	unsigned char rTemp =0;
	CSN_Low();
	HAL_SPI_Transmit(RF_hSPI, &RfAdress, 1, HAL_MAX_DELAY);
	HAL_SPI_Receive(RF_hSPI, &rTemp, 1, HAL_MAX_DELAY);
	CSN_High();;
	return rTemp;
}

//写入多个数据到寄存器
//参数1 寄存器地址+指令
//参数2 需要写入的数据地址
//参数3 写入次数
void Write_RF_Buff(unsigned char RFAdress , unsigned char *pBuff , unsigned char Len)
{
	CSN_Low();
	HAL_SPI_Transmit(RF_hSPI, &RFAdress, 1, HAL_MAX_DELAY);
	HAL_SPI_Transmit(RF_hSPI, pBuff, Len, HAL_MAX_DELAY);
	CSN_High();
}

//从寄存器读取多个数据
//参数1 寄存器地址+指令
//参数2 读取到的数据存放地址
//参数3 读取的次数
void Read_RF_Buff(unsigned char RFAdress , unsigned char *pBuff , unsigned char Len)
{
	CSN_Low();
	HAL_SPI_Transmit(RF_hSPI, &RFAdress, 1, HAL_MAX_DELAY);
	HAL_SPI_Receive(RF_hSPI, pBuff, Len, HAL_MAX_DELAY);
	CSN_High();
}
