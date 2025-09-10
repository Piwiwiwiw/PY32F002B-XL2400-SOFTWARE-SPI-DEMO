#include "XL2400P.h"

/********************************
 * XL2400P ????SPI GPIO???
********************************/
static void RF_SPI_GPIO_Init(void)
{
	/*??????*/
	__HAL_RCC_GPIOA_CLK_ENABLE();//PA
	__HAL_RCC_GPIOB_CLK_ENABLE();//PB
	__HAL_RCC_GPIOC_CLK_ENABLE();//PC

	/************** DATA *******************/
	GPIO_InitTypeDef   GPIO_InitStruct;

	GPIO_InitStruct.Pin   = DATA_pin;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	
	HAL_GPIO_Init(DATA_port, &GPIO_InitStruct);

	/**************** SCK ********************/
	GPIO_InitStruct.Pin   = SCK_pin;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	
	HAL_GPIO_Init(SCK_port, &GPIO_InitStruct);

	/**************** CSN ********************/
   GPIO_InitStruct.Pin   = CSN_pin;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	
	HAL_GPIO_Init(CSN_port, &GPIO_InitStruct);
}

/***********************************
 * XL2400P DATA??????
***********************************/
static void RF_SPI_Data_OutPut(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();//PA

	GPIO_InitTypeDef   GPIO_InitStruct;

	GPIO_InitStruct.Pin   = DATA_pin;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	
	HAL_GPIO_Init(DATA_port, &GPIO_InitStruct);
}

/***********************************
 * XL2400P DATA??????`
***********************************/
static void RF_SPI_Data_InPut(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();//PA
	
	GPIO_InitTypeDef   GPIO_InitStruct;

	GPIO_InitStruct.Pin   = DATA_pin;
	GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	
	HAL_GPIO_Init(DATA_port, &GPIO_InitStruct);
}

/*************************
 * XL2400P SPI ?????
*************************/
void XL2400P_SPI_Init(void)
{
    RF_SPI_GPIO_Init();
	CSN_High();
	SCK_Low();
}

/**********************************************************************************************************************/
/*********************************************************????******************************************************/
/**********************************************************************************************************************/
//????????? ???????

//??????
void RF_DelayUs(unsigned char Time)
{
	unsigned char a;
	for(a=0;a<Time;a++)
	{
	}
	Time>>=1;
	for(a=0;a<Time;a++)
	{
	}
	Time>>=2;
	for(a=0;a<Time;a++)
	{
	}
} 

//??????
void RF_DelayMs(unsigned char Time)
{
	unsigned char a,b;
	for(a=0;a<Time;a++)
	{	
		for(b=0;b<5;b++)
		{
		 	RF_DelayUs(195); 	
		}
	}
}

/****************************************************************************************************************************/
/***************************************** ????SPI ***********************************************************************/
/****************************************************************************************************************************/

/**********************
 * SPI?????????
***********************/
static void RF_SPI_Write_Byte(unsigned char buff)
{
	unsigned char i = 0;

	RF_SPI_Data_OutPut();//????????

    for(i = 0; i < 8; i++)
	{
        SCK_Low();

        if(buff & 0x80)
		{
            SPI_DATA_High();
		}
        else
		{
            SPI_DATA_Low();
		}

        buff = buff << 1;

        SCK_High();
    }
    SPI_DATA_High();
    SCK_Low();
}

/**********************
 * SPI?????????
 * ???: ??????
***********************/
static unsigned char RF_SPI_Read_Byte(void)
{
	RF_SPI_Data_InPut();//????????

    unsigned char  buff = 0;
	unsigned char  i = 0;

    for(i = 0; i < 8; i++)
    {
        SCK_Low();
        buff = buff << 1;
        SCK_High();
        if(Read_DATA())
		{
			buff |= 0x01;
		}         
    }
    SCK_Low();

    return buff;
}

/********************************************************************
 * ?XL2400P?????????????
 * ??:RF_Reg ???|?????
 * ??:W_Data ?????
*********************************************************************/
void RF_SPI_Write_Reg(unsigned char RF_Reg,unsigned char W_Data)
{
	CSN_Low();//????
	RF_SPI_Write_Byte(RF_Reg);//????
	RF_SPI_Write_Byte(W_Data);//????
	CSN_High();//????????
}

/*******************************************************
 * ?XL2400P????????????
 * ??: ???|?????
 * ???:??????
********************************************************/
unsigned char RF_SPI_Read_Reg(unsigned char RF_Reg)
{
	unsigned char rTemp =0;
	CSN_Low();
	RF_SPI_Write_Byte(RF_Reg);//????+????
	rTemp = RF_SPI_Read_Byte();//????
	CSN_High();
	return rTemp;
}

/*****************************************************************************************
 * ?XL2400P??????????
 * ??: RFAdress ????|?????
 * ??:*pBuff   ?????????
 * ??:Len      ???????
******************************************************************************************/
void RF_Write_Buff(unsigned char RF_Reg , unsigned char *pBuff , unsigned char Len)
{
	unsigned char rTemp = 0;
	unsigned char i = 0;
	CSN_Low();
	RF_SPI_Write_Byte(RF_Reg);
	for(i = 0 ; i < Len ; i++)
	{
		rTemp = pBuff[i];
        RF_SPI_Write_Byte(rTemp);
	}
	CSN_High();
}

/*****************************************************************************************
 * ?XL2400P??????????
 * ??: RFAdress ????|?????
 * ??:*pBuff   ???????????
 * ??:Len      ???????
******************************************************************************************/
void RF_Read_Buff(unsigned char RF_Reg , unsigned char *pBuff , unsigned char Len)
{
	unsigned char i=0;
	CSN_Low();
	RF_SPI_Write_Byte(RF_Reg);
	for(i = 0 ; i < Len ; i++)
	{
		pBuff[i] = RF_SPI_Read_Byte();
	}
	CSN_High();
}


/****************************************************************************************************************************/
/*********************************************** RF?????? **************************************************************/
/****************************************************************************************************************************/

/***********************
 * ????CE
************************/
void RF_CE_High(void)
{
	RF_SPI_Write_Reg(W_REGISTER+CFG_TOP, 0xEF);
}

/**********************
 * ????CE
**********************/
void RF_CE_Low(void)
{
	RF_SPI_Write_Reg(W_REGISTER+CFG_TOP, 0xEE);
}

/***********************
 * ???????
 * ??TX-FIFO
 * ??RX-FIFO
************************/
void RF_Refresh_State(void)
{
	RF_SPI_Write_Reg(W_REGISTER+RF_STATUS, 0x70);
	RF_SPI_Write_Reg(FLUSH_TX, CMD_NOP);
	RF_SPI_Write_Reg(FLUSH_RX, CMD_NOP);
}

/**********************
 * ????
**********************/
void RF_Reset(void)
{
   RF_SPI_Write_Reg(W_REGISTER+CFG_TOP,0xEA);
   RF_DelayUs(200);
   RF_SPI_Write_Reg(W_REGISTER+CFG_TOP,0xEE);
   RF_DelayMs(1);
}

/**********************************
 * ??????
 * ??:??
**********************************/
void RF_Set_Chn(unsigned char Chn)
{
	/*??*/
   unsigned temp=0;
   temp = RF_SPI_Read_Reg(R_REGISTER + EN_AA);
   temp &= ~(1<<6);
	RF_SPI_Write_Reg(W_REGISTER + EN_AA, temp);
    
	/*????*/
	RF_SPI_Write_Reg(W_REGISTER + RF_CH, Chn + 0x60);
   
   /*??*/
   temp=0;
   temp = RF_SPI_Read_Reg(0x00|0x01);
   temp |= (1<<6);
	RF_SPI_Write_Reg(W_REGISTER + EN_AA, temp);							
}

/********************************************
 * ?????????
********************************************/
void RF_Set_Address(unsigned char *AddrBuff)
{
	RF_Write_Buff(W_REGISTER+TX_ADDR,AddrBuff , 5);/*??????*/
	RF_Write_Buff(W_REGISTER+RX_ADDR_P0, AddrBuff ,5);/*????????0???*/
	/*???????????????? ??????????????*/
}

/***************************************
 * ??????
****************************************/
void RF_Set_Power(unsigned char Power)
{
	unsigned char Power_Buff[3]={0};
	RF_Read_Buff(R_REGISTER+RF_SETUP , Power_Buff, 2);
	Power_Buff[1] = Power;
	RF_Write_Buff(W_REGISTER+RF_SETUP , Power_Buff ,2);
}

/**************************************
 * RF??
 * ???????????
 * ?????????
***************************************/
void RF_Sleep(void)
{
	RF_SPI_Write_Reg(W_REGISTER+CFG_TOP, 0x00);
}

/*************************
 * ??RF?????
*************************/
void RF_Tx_Mode(void)
{
   unsigned char Mode_Buff[3]={0};
   Mode_Buff[0] = 0xee;//??CRC?? 2??
   Mode_Buff[1] = 0x80; 
   RF_Write_Buff(W_REGISTER+CFG_TOP, Mode_Buff ,2);
   RF_Refresh_State();
   RF_DelayMs(1);
}

/************************
 * ??RF?????
************************/
void RF_Rx_Mode(void)
{
   unsigned char Mode_Buff[3]={0};
   Mode_Buff[0] = 0xee;//??CRC?? 2??
   Mode_Buff[1] = 0xc0; 
   RF_Write_Buff(W_REGISTER+CFG_TOP , Mode_Buff ,2);
   RF_Refresh_State();
   RF_CE_High();
   RF_DelayMs(1);
}


/****************************************************************************************************************************/
/************************************************* RF????? **************************************************************/
/****************************************************************************************************************************/

unsigned char RF_Test_Adrress[5]={0xcc,0xcc,0xcc,0xcc,0xcc};//RF??

/**********************
 * RF???
**********************/
void XL2400P_Init(void)
{
	unsigned char RF_Init_Buff[8]={0};
/////////////////////////////////////// ???? ////////////////////////////////////////////
	RF_SPI_Write_Reg(W_REGISTER+CFG_TOP,0x02);
	RF_DelayMs(2);
    RF_SPI_Write_Reg(W_REGISTER+CFG_TOP,0x3E);
	RF_DelayMs(2);
    /* ??????? */
    RF_Read_Buff(ANALOG_CFG3 , RF_Init_Buff , 6);
	RF_Init_Buff[5] =((RF_Init_Buff[5]&0xff) | 0x6d);
	RF_Write_Buff(W_REGISTER+ANALOG_CFG3 , RF_Init_Buff , 6);

    /* ?????? */
	RF_SPI_Write_Reg(W_REGISTER+SETUP_AW,  0xAF);//????5??
	/* ??RF?? */
	RF_Set_Address(RF_Test_Adrress);
    /* ?????? */
	RF_SPI_Write_Reg(W_REGISTER+RF_SETUP, RF_BAUD);
/////////////////////////////////////// ???? ////////////////////////////////////////////
    /*????????*/
    RF_SPI_Write_Reg(W_REGISTER + EN_RXADDR, 0x01);/*??????0*/
    /*??????0?????*/
	RF_SPI_Write_Reg(W_REGISTER+RX_PW_PX,RF_PACKET_SIZE);
    /* ????????? */
	RF_SPI_Write_Reg(W_REGISTER+EN_AA,0x00);/*???????????*/
    /*????????&&??????*/
    RF_SPI_Write_Reg(W_REGISTER+DYNPD, 0x00);//???????????????
	RF_SPI_Write_Reg(W_REGISTER+FEATURE, 0x18);//?????????
/////////////////////////////////////// ???? ////////////////////////////////////////////
    /* ??????????? */
	RF_SPI_Write_Reg(W_REGISTER + SETUP_RETR,0x33);//??3? ????1ms
    /* ?????? */
    RF_Set_Power(RF_TX_Power);
}


/****************************************************************************************************************************/
/************************************************* ???? ******************************************************************/
/****************************************************************************************************************************/


/*****************************************************
 * ??????
 * ??:????????????
*****************************************************/
unsigned char RF_TX_Data(unsigned char* tx_buff)
{
    RF_Refresh_State();//????

	RF_Write_Buff(W_TX_PLOAD,tx_buff,RF_PACKET_SIZE);//??????

	RF_CE_High();//??CE
	RF_DelayUs(100);//??100??
	RF_CE_Low();//??CE
    RF_DelayMs(100);//??
	  
	/*??????????*/
	if(RF_SPI_Read_Reg(R_REGISTER+RF_STATUS)&TX_DS)//??????
	{
		printf("Send OK!\r\n");
		RF_Refresh_State();//??FIFO ???????
		return 0x20;
	}
	else
	{
		printf("Send Error!\r\n");
		RF_Refresh_State();//??FIFO ???????
		return 0;	
	}
}

/*************************************************
 * ??????
 * ??:?????? ?????
 * ???:???????1 ????????0
**************************************************/
unsigned char RF_RX_Data(unsigned char* rx_buff)
{
    unsigned char RfPlwid=0;
	if(RF_SPI_Read_Reg(RF_STATUS)&RX_DR) //??????
	{
		RF_CE_Low();//??CE
		RfPlwid = RF_SPI_Read_Reg(R_RX_PL_WID);   //??????
		RF_Read_Buff(R_RX_PLOAD,rx_buff,RfPlwid); //??????
		RF_Refresh_State();                       //??FIFO ???????
		RF_CE_High();
		return 1;
	}
	else
	{
		return 0;
	}
}












