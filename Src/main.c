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
/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;
TIM_HandleTypeDef htim_delay;

uint8_t RF_TX_Test[128]={0X06,0XB3,4,5,1,4,1,9};//????
uint8_t RF_RX_Test[128]={0};//????
/* Private user code ---------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void GPIO_Init(void);
static void SPI_Init(void);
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
		GPIO_Init();
    SPI_Init();
		Timer_Delay_Init();
		//RF Init
		RF_SPI_Init();//??SPI?????
		RF_Init(); //?????
		RF_Tx_Mode();//???????
		RF_Set_Chn(76);
		HAL_Delay(200);
	
		//main loop
		while(1) 
		{
			uint8_t RF_RX_Test[8]={0};
			RF_Send_Data(RF_TX_Test);
			//HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_6);
			HAL_Delay(250);
		}
}	
/**
  * @brief  GPIO configuration.
  * @param  None
  * @retval None
  */

static void GPIO_Init(void)
{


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
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;  // ???
    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;          // MSB ???
    HAL_SPI_Init(&hspi1);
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

void SystemClock_Config(void)
{
	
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
