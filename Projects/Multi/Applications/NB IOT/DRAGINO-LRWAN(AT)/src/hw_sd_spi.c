/*
 / _____)             _              | |
( (____  _____ ____ _| |_ _____  ____| |__
 \____ \| ___ |    (_   _) ___ |/ ___)  _ \
 _____) ) ____| | | || |_| ____( (___| | | |
(______/|_____)_|_|_| \__)_____)\____)_| |_|
    (C)2013 Semtech

Description: Bleeper board SPI driver implementation

License: Revised BSD License, see LICENSE.TXT file include in the project

Maintainer: Miguel Luis and Gregory Cristian
*/
 /*******************************************************************************
  * @file    hw_sd_spi.c
  * @author  MCD Application Team
  * @version V1.0
  * @date    04-Dec-2019
  * @brief   manages the SPI interface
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

/* Includes ------------------------------------------------------------------*/
#include "hw.h"
#include "utilities.h"


///* Private typedef -----------------------------------------------------------*/
///* Private define ------------------------------------------------------------*/
///* Private macro -------------------------------------------------------------*/
///* Private variables ---------------------------------------------------------*/
//SPI_HandleTypeDef hspi2;
///* Private function prototypes -----------------------------------------------*/

///* Exported functions ---------------------------------------------------------*/

///*!
// * @brief Initializes the SPI object and MCU peripheral
// *
// * @param [IN] none
// */
//void HW_SD_SPI_Init( void )
//{
//	/*##-2- Configure the SPI GPIOs */
//	HW_SD_SPI_IoInit(  );
//	
//  /*##-1- Configure the SPI peripheral #######################################*/
//  /* Set the SPI parameters */
////  hspi2.Instance               = SD_SPIx;
////  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
////  hspi2.Init.Direction         = SPI_DIRECTION_2LINES;
////  hspi2.Init.CLKPhase          = SPI_PHASE_1EDGE;
////  hspi2.Init.CLKPolarity       = SPI_POLARITY_LOW;
////  hspi2.Init.DataSize          = SPI_DATASIZE_8BIT;
////  hspi2.Init.FirstBit          = SPI_FIRSTBIT_MSB;
////  hspi2.Init.TIMode            = SPI_TIMODE_DISABLE;
////  hspi2.Init.CRCCalculation    = SPI_CRCCALCULATION_DISABLE;
////  hspi2.Init.CRCPolynomial     = 7;
////  hspi2.Init.NSS               = SPI_NSS_SOFT;
////  hspi2.Init.Mode              = SPI_MODE_MASTER;

//	hspi2.Instance               = SD_SPIx;
//	hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
//	hspi2.Init.Direction      = SPI_DIRECTION_2LINES;
//  hspi2.Init.Mode           = SPI_MODE_MASTER;
//  hspi2.Init.CLKPolarity    = SPI_POLARITY_LOW;
//  hspi2.Init.CLKPhase       = SPI_PHASE_1EDGE;
//  hspi2.Init.DataSize       = SPI_DATASIZE_8BIT;
//  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;  
//  hspi2.Init.FirstBit       = SPI_FIRSTBIT_MSB;
//  hspi2.Init.NSS            = SPI_NSS_SOFT;
//  hspi2.Init.TIMode         = SPI_TIMODE_DISABLE;
//	
//  if(HAL_SPI_Init(&hspi2) != HAL_OK)
//  {
//    /* Initialization Error */
//    Error_Handler();
//  }
//}

///*!
// * @brief De-initializes the SPI object and MCU peripheral
// *
// * @param [IN] none
// */
//void HW_SD_SPI_DeInit( void )
//{
//  HAL_SPI_DeInit( &hspi2);

//    /*##-1- Reset peripherals ####*/
//  SD_FORCE_RESET();
//  SD_RELEASE_RESET();
//  /*##-2- Configure the SPI GPIOs */
//  HW_SD_SPI_IoDeInit( );
//}

//void HW_SD_SPI_IoInit( void )
//{
//  GPIO_InitTypeDef initStruct={0};
//  
//  SD_SCK_GPIO_CLK_ENABLE();
//  SD_MISO_GPIO_CLK_ENABLE();
//  SD_MOSI_GPIO_CLK_ENABLE();
//  /* Enable SPI clock */
//  SD_CLK_ENABLE(); 
//    
//  /*##-2- Configure peripheral GPIO ##########################################*/  
//  /* SPI SCK GPIO pin configuration  */
//  initStruct.Pin       = SD_SCK_PIN;
//  initStruct.Mode      = GPIO_MODE_AF_PP;
//  initStruct.Pull      = GPIO_PULLDOWN;
//  initStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
//  initStruct.Alternate = SD_SCK_AF;
//  HAL_GPIO_Init(SD_SCK_GPIO_PORT, &initStruct);

//  /* SPI MISO GPIO pin configuration  */
//  initStruct.Pin = SD_MISO_PIN;
//  initStruct.Alternate = SD_MISO_AF;
//  HAL_GPIO_Init(SD_MISO_GPIO_PORT, &initStruct);

//  /* SPI MOSI GPIO pin configuration  */
//  initStruct.Pin = SD_MOSI_PIN;
//  initStruct.Alternate = SD_MOSI_AF;
//  HAL_GPIO_Init(SD_MOSI_GPIO_PORT, &initStruct);
//	
//	/*Configure GPIO pin : SD_CS_Pin */
//  initStruct.Pin = SD_NSS_PIN;
//  initStruct.Mode = GPIO_MODE_OUTPUT_PP;
//	initStruct.Pull = GPIO_PULLUP;
//  initStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
//  HAL_GPIO_Init(SD_NSS_GPIO_PORT, &initStruct);
//	
//	  /*Configure GPIO pin Output Level */
//  HAL_GPIO_WritePin(SD_NSS_GPIO_PORT, SD_NSS_PIN, GPIO_PIN_SET);
//}

//void HW_SD_SPI_IoDeInit( void )
//{
//  GPIO_InitTypeDef initStruct={0};
//    
//  initStruct.Mode =GPIO_MODE_OUTPUT_PP;

//  initStruct.Pull =GPIO_PULLDOWN  ;
//  HW_GPIO_Init ( SD_MOSI_GPIO_PORT, SD_MOSI_PIN, &initStruct ); 
//  HW_GPIO_Write( SD_MOSI_GPIO_PORT, SD_MOSI_PIN, 0 );
//  
//  initStruct.Pull =GPIO_PULLDOWN; 
//  HW_GPIO_Init ( SD_MISO_GPIO_PORT, SD_MISO_PIN, &initStruct ); 
//  HW_GPIO_Write( SD_MISO_GPIO_PORT, SD_MISO_PIN, 0 );
//  
//  initStruct.Pull =GPIO_PULLDOWN  ; 
//  HW_GPIO_Init ( SD_SCK_GPIO_PORT, SD_SCK_PIN, &initStruct ); 
//  HW_GPIO_Write(  SD_SCK_GPIO_PORT, SD_SCK_PIN, 0 );

//  initStruct.Pull = GPIO_PULLDOWN;
//  HW_GPIO_Init ( SD_NSS_GPIO_PORT, SD_NSS_PIN , &initStruct ); 
//  HW_GPIO_Write( SD_NSS_GPIO_PORT, SD_NSS_PIN , 0 );
//}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

