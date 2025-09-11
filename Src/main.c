/**
  ******************************************************************************
  * @file    main.c
  * @author  MCU Application Team
  * @brief   Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2023 Puya Semiconductor Co.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by Puya under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "RF_SPI.h"
#include "RF.h"
#include "RF_Delay.h"
#include <string.h>
#include <stdio.h>
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;
UART_HandleTypeDef huart1;
TIM_HandleTypeDef htim_delay;

uint8_t USART_RX_BUFF[40];
uint8_t USART_TX_BUFF[40];

uint8_t RESET_FLAG = 0;
uint8_t mode = 1;
uint8_t FREQ_POINT = 76;
uint8_t ADDR[5] = {0};
uint8_t Config[9] = {0x01, C_RF_6dBm, 0x08, 0x4c, 0xcc, 0xcc ,0xcc, 0xcc, 0xcc};
//RX TEST CMD 2B 0A CF 00 08 02 4B CC CC CC CC CC
//TX TEST CMD 2B 0A CF 01 08 02 4C CC CC CC CC CC


/* Private user code ---------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void GPIO_Init(void);
static void SPI_Init(void);
static void USART_Init(void);
static void Timer_Delay_Init(void);
static void SystemClock_Config(void);
// ???? printf ?????,??????

/**
  * @brief  Main program.
  * @retval int
  */
int main(void)
{		
	
		//Init
	  HAL_Init();
		SystemClock_Config();
		GPIO_Init();
    SPI_Init();
		USART_Init();
		Timer_Delay_Init();
		HAL_UART_Receive_IT(&huart1, USART_RX_BUFF, 1);
		
		RF_SPI_Init();//??SPI?????
		RF_Init(); //?????
		RF_Set_Chn(76);
		RF_Tx_Mode();//???????
		HAL_Delay(200);

		//main loop
		while(1) 
		{	
			if(RESET_FLAG){
					unsigned char RF_Init_Buff[16]={0};
					SPI_Write_Reg(W_REGISTER+CFG_TOP,0x02);
					DelayMs(2);
					SPI_Write_Reg(W_REGISTER+CFG_TOP,0x3E);
					DelayMs(2);
					Read_RF_Buff(ANALOG_CFG3 , RF_Init_Buff , 6);
					RF_Init_Buff[5] =((RF_Init_Buff[5]&0xff) | 0x6d);
					Write_RF_Buff(W_REGISTER+ANALOG_CFG3 , RF_Init_Buff , 6);
					SPI_Write_Reg(W_REGISTER + EN_AA,     0x00);//?????
					SPI_Write_Reg(W_REGISTER + EN_RXADDR, 0x01);//??????0-5
					SPI_Write_Reg(W_REGISTER + SETUP_AW,  0xaf);//???????5??
					SPI_Write_Reg(W_REGISTER + SETUP_RETR,0x33);//
					SPI_Write_Reg(W_REGISTER + RF_SETUP, C_DR_250K);//???????250Kpbs
					SPI_Write_Reg(W_REGISTER+RX_PW_PX,Config[2]);
					SPI_Write_Reg(W_REGISTER+DYNPD, 0x00);//???
					RF_Set_Power(Config[1]);
					RF_Set_Address(Config+4);
					RF_Clear_Buf();
					RF_Set_Chn(Config[3]);
					if(Config[0]){
						RF_Tx_Mode();
					}
					else{
						RF_Rx_Mode();
					}
					mode = Config[0];
					RESET_FLAG = 0;
			}
			
			
			if(!mode){
				unsigned char length = RF_RX_Data(USART_TX_BUFF);
				if(length){
					HAL_UART_Transmit(&huart1, USART_TX_BUFF, length, HAL_MAX_DELAY);
				}
			}
		}	
}



void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART1) {
				if(USART_RX_BUFF[0] == 0X2B){
					uint8_t CMD_length;
					HAL_UART_Receive(&huart1, &CMD_length, 1, 5);
					if(HAL_UART_Receive(&huart1, USART_RX_BUFF, CMD_length, 10) == HAL_OK){
						switch(USART_RX_BUFF[0]){
							
							case 0xA0:
								Config[0] = 1;
								RESET_FLAG = 1;
								break;
						
								
							case 0xB0:
								Config[0] = 0;
								RESET_FLAG = 1;
								break;
							
			
							case 0XC0:
								Config[1] = USART_RX_BUFF[1];
								RESET_FLAG = 1;
								break;
							
							case 0XC1:
								Config[2] = USART_RX_BUFF[1];
								RESET_FLAG = 1;
								break;
							
							case 0XC2:
								Config[3] = USART_RX_BUFF[1];
								RESET_FLAG = 1;
								break;
							
							case 0XC3:
								memcpy(Config+4, USART_RX_BUFF+1, 5);
								RESET_FLAG = 1;
								break;
							
							case 0XCF:
								memcpy(Config, USART_RX_BUFF+1, 9);
								RESET_FLAG = 1;
								break;
							
							case 0xA1:
								if(mode == 1){
									RF_Send_Data(USART_RX_BUFF+1, CMD_length-1);
								}
								break;
								
								
							default:
								break;
							}
						}
					}		
					uint8_t m = 63;
					HAL_UART_Transmit(&huart1, &m, 1, HAL_MAX_DELAY);
					__HAL_UART_CLEAR_FLAG(&huart1, UART_IT_RXNE);
					HAL_UART_Receive_IT(&huart1, USART_RX_BUFF, 1);
    }

}


/**
  * @brief  GPIO configuration.
  * @param  None
  * @retval None
  */

static void GPIO_Init(void)
{
		/**USART1 GPIO Configuration    
        PA4     ------> USART1_RX
        PA6     ------> USART1_TX 
      */
		__HAL_RCC_GPIOA_CLK_ENABLE();
		GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_4;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF1_USART1;  // Alternate Function 1
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = GPIO_PIN_6;
		GPIO_InitStruct.Alternate = GPIO_AF1_USART1;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
				
}

/**
  * @brief  SPI configuration.
  * @param  None
  * @retval None
  */

static void SPI_Init(void)
{
		__HAL_RCC_SPI1_CLK_ENABLE();
	  hspi1.Instance = SPI1;
    hspi1.Init.Mode = SPI_MODE_MASTER;               // ???????
    hspi1.Init.Direction = SPI_DIRECTION_1LINE;      // 1-line ????
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;         // ???? 8 ?
    hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;       // ????
    hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;           // ????
    hspi1.Init.NSS = SPI_NSS_SOFT;                   // ??????
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_32;  // ???
    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;          // MSB ???
    HAL_SPI_Init(&hspi1);
}
	

/**
  * @brief  TIMER delay configuration.
  * @param  None
  * @retval None
  */
static void USART_Init(void){
	
		__HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
		__HAL_RCC_USART1_CLK_ENABLE();    // ?? USART1 ??
		huart1.Instance = USART1;
		huart1.Init.BaudRate = 115200;         // ?????
		huart1.Init.WordLength = UART_WORDLENGTH_8B;  // 8 ????
		huart1.Init.StopBits = UART_STOPBITS_1;  // 1 ????
		huart1.Init.Parity = UART_PARITY_NONE;   // ???
		huart1.Init.Mode = UART_MODE_TX_RX;     // ?????????
		huart1.Init.Parity       = UART_PARITY_NONE;
		huart1.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
		huart1.Init.OverSampling = UART_OVERSAMPLING_16;
		huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
		HAL_UART_Init(&huart1);
	
		HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
		HAL_NVIC_EnableIRQ(USART1_IRQn);
}


/**
  * @brief  TIMER delay configuration.
  * @param  None
  * @retval None
  */
static void Timer_Delay_Init(void)
{
		__HAL_RCC_TIM14_CLK_ENABLE();
    htim_delay.Instance = TIM14;
    htim_delay.Init.Prescaler = 24 - 1;      // 24MHz/24 = 1MHz ? 1us??
    htim_delay.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim_delay.Init.Period = 0xFFFF;         // ??65535us
    htim_delay.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim_delay.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_Base_Init(&htim_delay);
}


/**
  * @brief  SystemClock configuration.
  * @param  None
  * @retval None
  */
void SystemClock_Config(void)
{
	__HAL_RCC_SYSCFG_CLK_ENABLE();
  __HAL_RCC_PWR_CLK_ENABLE();
}

/**
  * @brief  Error executing function.
  * @param  None
  * @retval None
  */

void APP_ErrorHandler(void)
{
  while (1)
  {
  }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* Users can add their own printing information as needed,
     for example: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* Infinite loop */
  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
