 /******************************************************************************
  * @file    vcom.c
  * @author  MCD Application Team
  * @version V1.0
  * @date    10-July-2018
  * @brief   manages virtual com port
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2017 STMicroelectronics International N.V. 
  * All rights reserved.</center></h2>
  *
  * Redistribution and use in source and binary forms, with or without 
  * modification, are permitted, provided that the following conditions are met:
  *
  * 1. Redistribution of source code must retain the above copyright notice, 
  *    this list of conditions and the following disclaimer.
  * 2. Redistributions in binary form must reproduce the above copyright notice,
  *    this list of conditions and the following disclaimer in the documentation
  *    and/or other materials provided with the distribution.
  * 3. Neither the name of STMicroelectronics nor the names of other 
  *    contributors to this software may be used to endorse or promote products 
  *    derived from this software without specific written permission.
  * 4. This software, including modifications and/or derivative works of this 
  *    software, must execute solely and exclusively on microcontroller or
  *    microprocessor devices manufactured by or for STMicroelectronics.
  * 5. Redistribution and use of this software other than as permitted under 
  *    this license is void and will automatically terminate your rights under 
  *    this license. 
  *
  * THIS SOFTWARE IS PROVIDED BY STMICROELECTRONICS AND CONTRIBUTORS "AS IS" 
  * AND ANY EXPRESS, IMPLIED OR STATUTORY WARRANTIES, INCLUDING, BUT NOT 
  * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A 
  * PARTICULAR PURPOSE AND NON-INFRINGEMENT OF THIRD PARTY INTELLECTUAL PROPERTY
  * RIGHTS ARE DISCLAIMED TO THE FULLEST EXTENT PERMITTED BY LAW. IN NO EVENT 
  * SHALL STMICROELECTRONICS OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
  * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
  * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, 
  * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF 
  * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING 
  * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
  * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */
  
#include "hw.h"
#include "vcom.h"
#include "nb.h"
#include "low_power_manager.h"
#include "timeServer.h"
#include "at.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Uart Handle */
UART_HandleTypeDef UartHandle1;//LPUART1,PB11,PB10
UART_HandleTypeDef UartHandle2;//usart2 PA2,PA3
UART_HandleTypeDef UartHandle3;//usart1 PA9,PA10

TimerEvent_t WTrunTimer;
void OnWTrunTimerEvent(void);

__IO ITStatus ischarreceive_uart1=RESET;
uint8_t aRxBuffer[1];

uint8_t charRx;
uint8_t __IO aRxBuffer_lpuart1[1];

__IO ITStatus UartReady = RESET;
__IO ITStatus ischarreceive_lpuart1=RESET;

uint8_t Angle_wakeup_jy61[48]={0xFF ,0xAA ,0x27 ,0x05 ,0x00 ,0xD5 ,0xFF ,0xAA ,0x27 ,0xFF ,0x00 ,0xCF ,0xFF ,0xAA ,0x27 ,0x12 ,0x00 ,0xE2 ,0xFF, 0xAA ,0x27 ,0xFF ,0x00 ,0xCF ,0xFF ,0xAA ,0x27 ,0x03 ,0x00 ,0xD3 ,0xFF ,0xAA ,0x27 ,0xFF ,0x00 ,0xCF ,0xFF ,0xAA ,0x27 ,0x02 ,0x00 ,0xD2 ,0xFF ,0xAA ,0x27 ,0xFF ,0x00 ,0xCF};
uint8_t Angle_sleep[6]={0XFF, 0XAA, 0X01, 0X01, 0X00, 0xAB};

uint8_t JY61_run_2s[6]={0XFF, 0XAA, 0X12, 0XD0, 0X07, 0X92};
uint8_t JY61_run_30s[6]={0XFF, 0XAA, 0X12, 0X30, 0X75, 0X60};
uint8_t JY61_install_level[6]={0XFF, 0XAA, 0X13, 0X00, 0X00, 0XBC};
uint8_t JY61_install_vertical[6]={0XFF, 0XAA, 0X13, 0X01, 0X00, 0XBD};
uint8_t Angle_sleep_jy61[6]={0XFF, 0XAA, 0X01, 0X01, 0X00, 0XAB};

static void (*TxCpltCallback) (void);

static void (*RxCpltCallback) (uint8_t *rxChar);

uint8_t k=0;
extern bool nb_reboot_status;

#define data_size 128
static char receive_data_lpuart1[data_size];
static char rx_nsonmi[128];

/* Private function prototypes -----------------------------------------------*/
/* Functions Definition ------------------------------------------------------*/
void vcom_Init(  void (*TxCb)(void) )
{

  /*Record Tx complete for DMA*/
  TxCpltCallback=TxCb;
  /*## Configure the UART peripheral ######################################*/
  /* Put the USART peripheral in the Asynchronous mode (UART Mode) */
  /* UART1 configured as follow:
      - Word Length = 8 Bits
      - Stop Bit = One Stop bit
      - Parity = ODD parity
      - BaudRate = 921600 baud
      - Hardware flow control disabled (RTS and CTS signals) */
  UartHandle2.Instance        = USARTX;
  
  UartHandle2.Init.BaudRate   = 9600;
  UartHandle2.Init.WordLength = UART_WORDLENGTH_8B;
  UartHandle2.Init.StopBits   = UART_STOPBITS_1;
  UartHandle2.Init.Parity     = UART_PARITY_NONE;
  UartHandle2.Init.HwFlowCtl  = UART_HWCONTROL_NONE;
  UartHandle2.Init.Mode       = UART_MODE_TX_RX;

  if(HAL_UART_Init(&UartHandle2) != HAL_OK)
  {
    /* Initialization Error */
    Error_Handler(); 
  }
}
void vcom_init_lpuart1(void)
{
	UART_WakeUpTypeDef WakeUpSelection;
	
	UartHandle1.Instance        = USARTNB;

  UartHandle1.Init.BaudRate   = 9600;
  UartHandle1.Init.WordLength = UART_WORDLENGTH_8B;
  UartHandle1.Init.StopBits   = UART_STOPBITS_1;
  UartHandle1.Init.Parity     = UART_PARITY_NONE;
  UartHandle1.Init.HwFlowCtl  = UART_HWCONTROL_NONE;
  UartHandle1.Init.Mode       = UART_MODE_TX_RX;
	
	if(HAL_UART_Init(&UartHandle1) != HAL_OK)
  {
    Error_Handler();
  }
	
	  /*Set wakeUp event on start bit*/
  WakeUpSelection.WakeUpEvent=UART_WAKEUP_ON_STARTBIT;  
	
	HAL_UARTEx_StopModeWakeUpSourceConfig(&UartHandle1, WakeUpSelection );
  
  /*Enable wakeup from stop mode*/
  HAL_UARTEx_EnableStopMode(&UartHandle1);
	
//  
  HAL_UARTEx_StopModeWakeUpSourceConfig(&UartHandle1, WakeUpSelection );
  
  /*Enable wakeup from stop mode*/
  HAL_UARTEx_EnableStopMode(&UartHandle1);
	
	HAL_UART_Receive_IT(&UartHandle1, (uint8_t *)aRxBuffer_lpuart1,1);	
}

void vcom_Trace(  uint8_t *p_data, uint16_t size )
{
  HAL_UART_Transmit_DMA(&UartHandle2,p_data, size);
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *UartHandle)
{
	if(UartHandle->Instance==USART2)
	{
  /* buffer transmission complete*/
   if (NULL != TxCpltCallback)
   {
     TxCpltCallback(); 
   }
  }
}

void vcom_ReceiveInit(  void (*RxCb)(uint8_t *rxChar) )
{
  UART_WakeUpTypeDef WakeUpSelection;
  
  /*record call back*/
  RxCpltCallback=RxCb;

  /*Set wakeUp event on start bit*/
  WakeUpSelection.WakeUpEvent=UART_WAKEUP_ON_STARTBIT;  
	
	HAL_UARTEx_StopModeWakeUpSourceConfig(&UartHandle2, WakeUpSelection );
  
  /*Enable wakeup from stop mode*/
  HAL_UARTEx_EnableStopMode(&UartHandle2);
	
//  
  HAL_UARTEx_StopModeWakeUpSourceConfig(&UartHandle2, WakeUpSelection );
  
  /*Enable wakeup from stop mode*/
  HAL_UARTEx_EnableStopMode(&UartHandle2);
  
  /*Start LPUART receive on IT*/
  HAL_UART_Receive_IT(&UartHandle2, &charRx,1);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *UartHandle)
{
	if(UartHandle->Instance==USART2)
	{
   if ((NULL != RxCpltCallback) && (HAL_UART_ERROR_NONE ==UartHandle->ErrorCode))
   {
     RxCpltCallback(&charRx);
   }
   HAL_UART_Receive_IT(&UartHandle2, &charRx,1);
	}else if(UartHandle->Instance==LPUART1)
	{
		ischarreceive_lpuart1=SET;

		HAL_UART_Receive_IT(&UartHandle1, (uint8_t *)aRxBuffer_lpuart1,1);
	}else	if(UartHandle->Instance==USART1)
	{
  	ischarreceive_uart1 = SET;
		HAL_UART_Receive_IT(&UartHandle3, (uint8_t *)aRxBuffer,1);
	}
}

void at_receive_lpuart1_nb_iot(void)
{
	if(ischarreceive_lpuart1==SET)
	{
		ischarreceive_lpuart1=RESET;
		
		receive_data_lpuart1[k]=aRxBuffer_lpuart1[0];
		PPRINTF("%c", receive_data_lpuart1[k]);

		if ((receive_data_lpuart1[k] == '\r') || (receive_data_lpuart1[k] == '\n'))
    {
      if (k != 0)
      {
        receive_data_lpuart1[k] = '\0';		
				k = 0;
				
        if(strncmp("+NSONMI", receive_data_lpuart1, 7) == 0)
	      {
					nb_RxData_through_cmd2();
	      }
        else if(strncmp("Neul", receive_data_lpuart1, 4) == 0)
				{
					nb_reboot_status=1;
				}					
      }
    }
    else if (k == (data_size - 1))
    {
      k = 0;
    }
    else
    {
      k++;
    }
	}
}

uint8_t rx_utill_NSONMI(void)
{
	uint8_t  ResponseComplete = 0;
  uint8_t RetCode=0;
	uint32_t timeout=0;
	
	memset(rx_nsonmi,0x00,128);
	
	HAL_UART_Receive_IT(&UartHandle1, (uint8_t *)aRxBuffer_lpuart1,1);
	
	while (!ResponseComplete)
  {    
		timeout++;
		
		if(timeout>50000000)
		{
			timeout=0;
			RetCode=0;
//			PPRINTF("receive NSONMI timeout\r");
			break;
		}
		
		if(ischarreceive_lpuart1==SET)
		{
			ischarreceive_lpuart1=RESET;
			
			rx_nsonmi[k]=aRxBuffer_lpuart1[0];
//			PPRINTF("%c", rx_nsonmi[k]);

			if ((rx_nsonmi[k] == '\r') || (rx_nsonmi[k] == '\n'))
			{
				if (k != 0)
				{
					rx_nsonmi[k] = '\0';		
					k = 0;
					
//					if(strncmp("+", rx_nsonmi, 1) == 0)
					if(strncmp("+NSONMI", rx_nsonmi, 7) == 0)
					{
						RetCode=1;
						ResponseComplete=1;
					}						 
				}
			}
			else if (k == (data_size - 1))
			{
				k = 0;
			}
			else
			{
				k++;
			}
		}
	}
	return RetCode;
}

FlagStatus HW_UART_Modem_IsNewCharReceived_Lpuart1(void)
{
	return ischarreceive_lpuart1;
}

void IsNewCharReceived_Lpuart1_Reset(void)
{
	ischarreceive_lpuart1=RESET;
}

uint8_t HW_UART_Modem_GetNewChar_Lpuart1(void)
{
	return aRxBuffer_lpuart1[0];
}

void vcom_DMA_TX_IRQHandler(void)
{
  HAL_DMA_IRQHandler(UartHandle2.hdmatx);
}

void vcom_IRQHandler(void)
{
  HAL_UART_IRQHandler(&UartHandle2);
}

void vcom_lpuart1_DMA_TX_IRQHandler(void)
{
  HAL_DMA_IRQHandler(UartHandle1.hdmatx);
}

void vcom_lpuart1_IRQHandler(void)
{
  HAL_UART_IRQHandler(&UartHandle1);
}

void wt31_uart_IRQHandler(void)
{
	HAL_UART_IRQHandler(&UartHandle3);
}

void vcom_DeInit(void)
{
  HAL_UART_DeInit(&UartHandle2);
}

void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
  static DMA_HandleTypeDef hdma_tx;
	static DMA_HandleTypeDef hdma_tx_lpuart1;
  GPIO_InitTypeDef  GPIO_InitStruct={0};
	
 if(huart->Instance==USART2)
 {
  /*##-1- Enable peripherals and GPIO Clocks #################################*/
  /* Enable GPIO TX/RX clock */
  USARTX_TX_GPIO_CLK_ENABLE();
  USARTX_RX_GPIO_CLK_ENABLE();

  /* Enable USARTX clock */
  USARTX_CLK_ENABLE();
   /* select USARTX clock source*/
  RCC_PeriphCLKInitTypeDef  PeriphClkInit={0};
  PeriphClkInit.PeriphClockSelection=RCC_PERIPHCLK_USART2;
  PeriphClkInit.Usart2ClockSelection=RCC_USART2CLKSOURCE_HSI;
  HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit);

  /* Enable DMA clock */
  DMAX_CLK_ENABLE();
  
  /*##-2- Configure peripheral GPIO ##########################################*/  
  /* UART  pin configuration  */
  vcom_IoInit();

  /*##-3- Configure the DMA ##################################################*/
  /* Configure the DMA handler for Transmission process */
  hdma_tx.Instance                 = USARTX_TX_DMA_CHANNEL;
  hdma_tx.Init.Direction           = DMA_MEMORY_TO_PERIPH;
  hdma_tx.Init.PeriphInc           = DMA_PINC_DISABLE;
  hdma_tx.Init.MemInc              = DMA_MINC_ENABLE;
  hdma_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
  hdma_tx.Init.MemDataAlignment    = DMA_MDATAALIGN_BYTE;
  hdma_tx.Init.Mode                = DMA_NORMAL;
  hdma_tx.Init.Priority            = DMA_PRIORITY_LOW;
#ifndef STM32L152xE
  hdma_tx.Init.Request             = USARTX_TX_DMA_REQUEST;
#endif
  HAL_DMA_Init(&hdma_tx);

  /* Associate the initialized DMA handle to the UART handle */
  __HAL_LINKDMA(huart, hdmatx, hdma_tx);
    
  /*##-4- Configure the NVIC for DMA #########################################*/
  /* NVIC configuration for DMA transfer complete interrupt*/
  HAL_NVIC_SetPriority(USARTX_DMA_TX_IRQn, USARTX_Priority, 2);
  HAL_NVIC_EnableIRQ(USARTX_DMA_TX_IRQn);
    
  /* NVIC for USART, to catch the TX complete */
  HAL_NVIC_SetPriority(USARTX_IRQn, USARTX_DMA_Priority, 2);
  HAL_NVIC_EnableIRQ(USARTX_IRQn);
 }
 else if(huart->Instance==LPUART1)
 {
	/*##-1- Enable peripherals and GPIO Clocks #################################*/
  /* Enable GPIO TX/RX clock */
  USARTNB_TX_GPIO_CLK_ENABLE();
  USARTNB_RX_GPIO_CLK_ENABLE();

  /* Enable USARTX clock */
  USARTNB_CLK_ENABLE();
   /* select USARTX clock source*/
  RCC_PeriphCLKInitTypeDef  PeriphClkInit={0};
  PeriphClkInit.PeriphClockSelection=RCC_PERIPHCLK_LPUART1;
  PeriphClkInit.Lpuart1ClockSelection=RCC_LPUART1CLKSOURCE_HSI;
  HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit);

  /* Enable DMA clock */
//  DMANB_CLK_ENABLE();
  
  /*##-2- Configure peripheral GPIO ##########################################*/  
  /* UART  pin configuration  */
  vcom_IoInit_Lpuart1();

  /*##-3- Configure the DMA ##################################################*/
  /* Configure the DMA handler for Transmission process */
//  hdma_tx_lpuart1.Instance                 = USARTNB_TX_DMA_CHANNEL;
//  hdma_tx_lpuart1.Init.Direction           = DMA_MEMORY_TO_PERIPH;
//  hdma_tx_lpuart1.Init.PeriphInc           = DMA_PINC_DISABLE;
//  hdma_tx_lpuart1.Init.MemInc              = DMA_MINC_ENABLE;
//  hdma_tx_lpuart1.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
//  hdma_tx_lpuart1.Init.MemDataAlignment    = DMA_MDATAALIGN_BYTE;
//  hdma_tx_lpuart1.Init.Mode                = DMA_NORMAL;
//  hdma_tx_lpuart1.Init.Priority            = DMA_PRIORITY_LOW;
//#ifndef STM32L152xE
//  hdma_tx_lpuart1.Init.Request             = USARTNB_TX_DMA_REQUEST;
//#endif
//  HAL_DMA_Init(&hdma_tx_lpuart1);

//  /* Associate the initialized DMA handle to the UART handle */
//  __HAL_LINKDMA(huart, hdmatx, hdma_tx_lpuart1);
    
  /*##-4- Configure the NVIC for DMA #########################################*/
  /* NVIC configuration for DMA transfer complete interrupt*/
//  HAL_NVIC_SetPriority(USARTNB_DMA_TX_IRQn, USARTNB_Priority, 1);
//  HAL_NVIC_EnableIRQ(USARTNB_DMA_TX_IRQn);
    
  /* NVIC for USART, to catch the TX complete */
  HAL_NVIC_SetPriority(USARTNB_IRQn, USARTNB_DMA_Priority, 1);
  HAL_NVIC_EnableIRQ(USARTNB_IRQn);
 }	
 else if(huart->Instance==USART1)
	{
	__HAL_RCC_GPIOA_CLK_ENABLE();	
	__HAL_RCC_USART1_CLK_ENABLE();
	
	GPIO_InitStruct.Pin       = GPIO_PIN_9;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF4_USART1;

  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* UART RX GPIO pin configuration  */
  GPIO_InitStruct.Pin = GPIO_PIN_10;
  GPIO_InitStruct.Alternate = GPIO_AF4_USART1;

  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	HAL_NVIC_SetPriority(USART1_IRQn, 3, 3);
  HAL_NVIC_EnableIRQ(USART1_IRQn);
 }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef *huart)
{
	if(huart->Instance==USART2)
 {
  vcom_IoDeInit( );
  /*##-1- Reset peripherals ##################################################*/
  USARTX_FORCE_RESET();
  USARTX_RELEASE_RESET();
   
  /*##-3- Disable the DMA #####################################################*/
  /* De-Initialize the DMA channel associated to reception process */
  if(huart->hdmarx != 0)
  {
    HAL_DMA_DeInit(huart->hdmarx);
  }
  /* De-Initialize the DMA channel associated to transmission process */
  if(huart->hdmatx != 0)
  {
    HAL_DMA_DeInit(huart->hdmatx);
  }  
  
  /*##-4- Disable the NVIC for DMA ###########################################*/
  HAL_NVIC_DisableIRQ(USARTX_DMA_TX_IRQn);
 }
  else if(huart->Instance==LPUART1)
 {
	vcom_IoDeInit_Lpuart1( );
  /*##-1- Reset peripherals ##################################################*/
  USARTNB_FORCE_RESET();
  USARTNB_RELEASE_RESET();
   
  /*##-3- Disable the DMA #####################################################*/
  /* De-Initialize the DMA channel associated to reception process */
  if(huart->hdmarx != 0)
  {
    HAL_DMA_DeInit(huart->hdmarx);
  }
  /* De-Initialize the DMA channel associated to transmission process */
  if(huart->hdmatx != 0)
  {
    HAL_DMA_DeInit(huart->hdmatx);
  }  
  
  /*##-4- Disable the NVIC for DMA ###########################################*/
  HAL_NVIC_DisableIRQ(USARTNB_DMA_TX_IRQn);
 }
}

void vcom_IoInit(void)
{
  GPIO_InitTypeDef  GPIO_InitStruct={0};
    /* Enable GPIO TX/RX clock */
  USARTX_TX_GPIO_CLK_ENABLE();
  USARTX_RX_GPIO_CLK_ENABLE();
    /* UART TX GPIO pin configuration  */
  GPIO_InitStruct.Pin       = USARTX_TX_PIN;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Speed     = GPIO_SPEED_HIGH;
  GPIO_InitStruct.Alternate = USARTX_TX_AF;

  HAL_GPIO_Init(USARTX_TX_GPIO_PORT, &GPIO_InitStruct);

  /* UART RX GPIO pin configuration  */
  GPIO_InitStruct.Pin = USARTX_RX_PIN;
  GPIO_InitStruct.Alternate = USARTX_RX_AF;

  HAL_GPIO_Init(USARTX_RX_GPIO_PORT, &GPIO_InitStruct);
}

void vcom_IoDeInit(void)
{
  GPIO_InitTypeDef GPIO_InitStructure={0};
  
  USARTX_TX_GPIO_CLK_ENABLE();

  GPIO_InitStructure.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStructure.Pull = GPIO_NOPULL;
  
  GPIO_InitStructure.Pin =  USARTX_TX_PIN ;
  HAL_GPIO_Init(  USARTX_TX_GPIO_PORT, &GPIO_InitStructure );
  
  GPIO_InitStructure.Pin =  USARTX_RX_PIN ;
  HAL_GPIO_Init(  USARTX_RX_GPIO_PORT, &GPIO_InitStructure ); 
}

void vcom_IoInit_Lpuart1(void)
{
  GPIO_InitTypeDef  GPIO_InitStruct={0};
    /* Enable GPIO TX/RX clock */
  USARTNB_TX_GPIO_CLK_ENABLE();
  USARTNB_RX_GPIO_CLK_ENABLE();
    /* UART TX GPIO pin configuration  */
  GPIO_InitStruct.Pin       = USARTNB_TX_PIN;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Speed     = GPIO_SPEED_HIGH;
  GPIO_InitStruct.Alternate = USARTNB_TX_AF;

  HAL_GPIO_Init(USARTNB_TX_GPIO_PORT, &GPIO_InitStruct);

  /* UART RX GPIO pin configuration  */
  GPIO_InitStruct.Pin = USARTNB_RX_PIN;
  GPIO_InitStruct.Alternate = USARTNB_RX_AF;

  HAL_GPIO_Init(USARTNB_RX_GPIO_PORT, &GPIO_InitStruct);
}

void vcom_IoDeInit_Lpuart1(void)
{
  GPIO_InitTypeDef GPIO_InitStructure={0};
  
  USARTNB_TX_GPIO_CLK_ENABLE();

  GPIO_InitStructure.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStructure.Pull = GPIO_NOPULL;
  
  GPIO_InitStructure.Pin =  USARTNB_TX_PIN ;
  HAL_GPIO_Init(  USARTNB_TX_GPIO_PORT, &GPIO_InitStructure );
  
  GPIO_InitStructure.Pin =  USARTNB_RX_PIN ;
  HAL_GPIO_Init(  USARTNB_RX_GPIO_PORT, &GPIO_InitStructure ); 
}

void vcom_init_uart1(void)
{
	UartHandle3.Instance        = USART1;

  UartHandle3.Init.BaudRate   = 115200;
  UartHandle3.Init.WordLength = UART_WORDLENGTH_8B;
  UartHandle3.Init.StopBits   = UART_STOPBITS_1;
  UartHandle3.Init.Parity     = UART_PARITY_NONE;
  UartHandle3.Init.HwFlowCtl  = UART_HWCONTROL_NONE;
  UartHandle3.Init.Mode       = UART_MODE_TX_RX;
	
	if(HAL_UART_Init(&UartHandle3) != HAL_OK)
  {
    Error_Handler();
  }
	
	HAL_UART_Receive_IT(&UartHandle3, (uint8_t *)aRxBuffer,1);
}

void vcom_IoInit_uart1(void)
{
  GPIO_InitTypeDef  GPIO_InitStruct={0};

  __HAL_RCC_GPIOA_CLK_ENABLE();	
	__HAL_RCC_USART1_CLK_ENABLE();
	
	GPIO_InitStruct.Pin       = GPIO_PIN_9;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF4_USART1;

  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* UART RX GPIO pin configuration  */
  GPIO_InitStruct.Pin = GPIO_PIN_10;
  GPIO_InitStruct.Alternate = GPIO_AF4_USART1;

  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	if(HAL_UART_Init(&UartHandle3) != HAL_OK)
  {
    Error_Handler();
  }
	
	HAL_UART_Receive_IT(&UartHandle3, (uint8_t *)aRxBuffer,1);
}

void init_wt_module(void)
{
  HAL_UART_Transmit(&UartHandle3, (uint8_t*)Angle_wakeup_jy61, 48, 0xFFFF);

	HAL_Delay(10);
	HAL_UART_Transmit(&UartHandle3,(uint8_t*)JY61_run_30s,6,0xffff);
	HAL_Delay(10);
}

void receive_angle_data(uint8_t *angle_data)
{
    uint8_t  ResponseComplete = 0,i=0;

    uint32_t timeout=0;
	
	  memset1((uint8_t *)angle_data, 0x00, 11);
		
		HAL_UART_Transmit(&UartHandle3, (uint8_t*)Angle_wakeup_jy61, 48, 0xFFFF);
	  HAL_Delay(1000);
	
		HAL_UART_Receive_IT(&UartHandle3, (uint8_t *)aRxBuffer,1); 
	
		while (!ResponseComplete)
		{ 
			timeout++;
			
			if(timeout>2000000)
			{
				PRINTF("receive jy61 data timeout\r");
				memset1((uint8_t *)angle_data, 0x7F, 11);
			  break;
			}
			
			if(ischarreceive_uart1 ==SET)
			{
				ischarreceive_uart1=RESET;
				
				angle_data[i++]=aRxBuffer[0];
				
				if(angle_data[0]!=0x55)
				{
					i=0;
				}
				
				if(i>10)
				{
					i=0;
					if(angle_data[1]==0x53)
					{
						ResponseComplete=1;
					}
				}
		  }
			HAL_UART_Receive_IT(&UartHandle3, (uint8_t *)aRxBuffer,1);
		}

		HAL_UART_Transmit(&UartHandle3, (uint8_t*)Angle_sleep_jy61, 6, 0xFFFF);	
}

void wt_wake_up_run_time_through_AT(void)
{
	TimerInit( &WTrunTimer, OnWTrunTimerEvent );
	TimerSetValue( &WTrunTimer, 29000);
	TimerStart( &WTrunTimer );

	HAL_UART_Transmit(&UartHandle3, (uint8_t*)Angle_wakeup_jy61, 48, 0xFFFF);
}

void OnWTrunTimerEvent(void)
{
	TimerStop(&WTrunTimer);
	HAL_UART_Transmit(&UartHandle3, (uint8_t*)Angle_sleep_jy61, 6, 0xFFFF);
	module_run_timeout();
}

void jy61_set_install_type(uint8_t type)
{
	uint8_t  ResponseComplete=0,i=0,j=0;
	uint32_t timeout=0;
	uint8_t angle_data[11]={0x00};
	
	if(type==0)
	{
		HAL_UART_Transmit(&UartHandle3, (uint8_t*)Angle_wakeup_jy61, 48, 0xFFFF);
		HAL_Delay(10);
		HAL_UART_Transmit(&UartHandle3, (uint8_t*)JY61_install_level, 6, 0xFFFF);
	}
	else if(type==1)
	{
		HAL_UART_Transmit(&UartHandle3, (uint8_t*)Angle_wakeup_jy61, 48, 0xFFFF);
		HAL_Delay(10);
		HAL_UART_Transmit(&UartHandle3, (uint8_t*)JY61_install_vertical, 6, 0xFFFF);
	}
	else
		j=1;
	
	if(j==0)
	{
		HAL_UART_Receive_IT(&UartHandle3, (uint8_t *)aRxBuffer,1); 
	
		while (!ResponseComplete)
		{ 
			timeout++;
			
			if(timeout>2000000)
			{
				PRINTF("receive jy61 data timeout\r");
				memset1((uint8_t *)angle_data, 0x7F, 11);
			  break;
			}
			
			if(ischarreceive_uart1 ==SET)
			{
				ischarreceive_uart1=RESET;
				
				angle_data[i++]=aRxBuffer[0];
				
				if(angle_data[0]!=0x55)
				{
					i=0;
				}
				
				if(i>10)
				{
					i=0;
					if(angle_data[1]==0x53)
					{
						ResponseComplete=1;
					}
				}
		  }
			HAL_UART_Receive_IT(&UartHandle3, (uint8_t *)aRxBuffer,1);
		}
		
		HAL_UART_Transmit(&UartHandle3, (uint8_t*)Angle_sleep_jy61, 6, 0xFFFF);
	}
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
