#include "RF.h"
#include "RF_SPI.h"
#include "RF_Delay.h"

unsigned char    gRFChnl;

unsigned char RF_Test_Adrress[5]={0xcc,0xcc,0xcc,0xcc,0xcc};//RF地址

//射频初始化
void RF_Init(void)
{
	unsigned char RF_Init_Buff[16]={0};

	SPI_Write_Reg(W_REGISTER+CFG_TOP,0x02);
	DelayMs(2);

  SPI_Write_Reg(W_REGISTER+CFG_TOP,0x3A);
	DelayMs(2);
	
    /* 配置模拟寄存器 */
  Read_RF_Buff(ANALOG_CFG3 , RF_Init_Buff , 6);
	RF_Init_Buff[5] =((RF_Init_Buff[5]&0xff) | 0x6d);
	Write_RF_Buff(W_REGISTER+ANALOG_CFG3 , RF_Init_Buff , 6);
	 
    /* 配置应答数据通道道 */
	SPI_Write_Reg(W_REGISTER + EN_AA,     0x00);//不使用应答

    /* 配置使能地址 */
	SPI_Write_Reg(W_REGISTER + EN_RXADDR, 0x01);//使能数据通道0-5

    /* 配置地址长度 */
	SPI_Write_Reg(W_REGISTER + SETUP_AW,  0xaf);//配置地址长度为5字节

    /* 配置重传次数和时间间隔 */
	SPI_Write_Reg(W_REGISTER + SETUP_RETR,0x33);//

    /* 配置通讯速率 */
	SPI_Write_Reg(W_REGISTER + RF_SETUP, C_DR_250K);//配置通讯速率为250Kpbs

    /* 配置数据通道0&数据通道1 接收包长度 */
	SPI_Write_Reg(W_REGISTER+RX_PW_PX,RF_PACKET_SIZE);

    /* 配置PIPE动态长度使能位 */
	SPI_Write_Reg(W_REGISTER+DYNPD, 0x00);//不使能

//配置其他RF特性:
//bit7&6=00 发送寄存器地址时返回State
//bit5=0 非长数据包
//bit4=1 禁止FEC功能
//bit3=1 FEATURE 配置有效
//bit2=0 动态长度功能打开
//bit1=0 ACK不用带PL
//bit0=0 未开启W_TX_PAYLOAD_NOACK模式
	SPI_Write_Reg(W_REGISTER+FEATURE, 0x18);

//-----------------------------------------------------------------------------------------------
	RF_Set_Power(C_RF6dBm);//设置发射功率

	RF_Set_Address(RF_Test_Adrress);//设置RF地址

	RF_Clear_Buf();//清除状态
}


//拉高RF_CE
void RF_CE_High(void)
{
	SPI_Write_Reg(W_REGISTER+CFG_TOP, 0xEF);
}

//拉低RF_CE
void RF_CE_Low(void)
{
	SPI_Write_Reg(W_REGISTER+CFG_TOP, 0xEE);
}

//清除状态
void RF_Clear_Buf(void)
{
	SPI_Write_Reg(FLUSH_TX, CMD_NOP);
	SPI_Write_Reg(FLUSH_RX, CMD_NOP);
	SPI_Write_Reg(W_REGISTER+RF_STATUS, 0x70);
}

//复位RF
void RF_Reset(void)
{
   SPI_Write_Reg(W_REGISTER+CFG_TOP,0xEA);
   DelayUs(200);
   SPI_Write_Reg(W_REGISTER+CFG_TOP,0xEE);
   DelayMs(1);
}

//设置频点
void RF_Set_Chn(unsigned char Chn)
{
	 unsigned temp=0;
   temp = SPI_Read_Reg(R_REGISTER + EN_AA);
   temp &= ~(1<<6);
	 SPI_Write_Reg(W_REGISTER + EN_AA, temp);

	/*????*/
	 SPI_Write_Reg(W_REGISTER + RF_CH, Chn + 0x60);

   /*??*/
   temp=0;
   temp = SPI_Read_Reg(0x00|0x01);
   temp |= (1<<6);
	 SPI_Write_Reg(W_REGISTER + EN_AA, temp);							
}

//设置地址
void RF_Set_Address(unsigned char *AddrBuff)
{
	Write_RF_Buff(W_REGISTER+TX_ADDR,AddrBuff , 5);
	Write_RF_Buff(W_REGISTER+RX_ADDR_P0, AddrBuff ,5);
}

//设置发射功率
void RF_Set_Power(unsigned char Power)
{
	unsigned char Power_Buff[3]={0};
	Read_RF_Buff(R_REGISTER+RF_SETUP , Power_Buff, 2);
	Power_Buff[1] = Power;
	Write_RF_Buff(W_REGISTER+RF_SETUP , Power_Buff ,2);
}

//RF休眠
void RF_Sleep(void)
{
	SPI_Write_Reg(W_REGISTER+CFG_TOP, 0x00);
}

//设置为发射模式
void RF_Tx_Mode(void)
{
   unsigned char Mode_Buff[3]= {0xee, 0x80};
   Write_RF_Buff(W_REGISTER+CFG_TOP, Mode_Buff ,2);
   RF_Clear_Buf();
}

//设置为接收模式
void RF_Rx_Mode(void)
{
   unsigned char Mode_Buff[3]= {0xee, 0xc0};
   Write_RF_Buff(W_REGISTER+CFG_TOP , Mode_Buff ,2);
   RF_Clear_Buf();
   RF_CE_High();
}



/********************************************* 通讯测试 ***********************************************************/

//发送动态长度数据
//参数1 发送数据的地址
//参数2 发送数据的长度
unsigned char RF_Send_Data(unsigned char *Data_Buff, unsigned char length)
{
  RF_Clear_Buf();
	Write_RF_Buff(W_TX_PLOAD,Data_Buff, length);//??????
	RF_CE_High();//??CE
	DelayUs(30);
	RF_CE_Low();//??CE
	DelayUs(1000);
	uint8_t peek_times = 0;
	while(peek_times < 5){
		if(SPI_Read_Reg(R_REGISTER+RF_STATUS)&TX_DS){
			RF_Clear_Buf();
			return 1;
		}
		peek_times++;
	}
	RF_Clear_Buf();
	return 0;
}



unsigned char RF_RX_Data(unsigned char* rx_buff)
{
    unsigned char RfPlwid=0;
		if(SPI_Read_Reg(RF_STATUS)&RX_DR){
			RF_CE_Low();//??CE
			RfPlwid = SPI_Read_Reg(R_RX_PL_WID);   //??????
			Read_RF_Buff(R_RX_PLOAD,rx_buff,RfPlwid); //??????
			RF_Clear_Buf();                       //??FIFO ???????
			RF_CE_High();
			return RfPlwid;
		}
		else{
			return 0;
		}
}
