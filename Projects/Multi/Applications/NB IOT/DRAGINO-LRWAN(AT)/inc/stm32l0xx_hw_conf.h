/*
 / _____)             _              | |
( (____  _____ ____ _| |_ _____  ____| |__
 \____ \| ___ |    (_   _) ___ |/ ___)  _ \
 _____) ) ____| | | || |_| ____( (___| | | |
(______/|_____)_|_|_| \__)_____)\____)_| |_|
    (C)2013 Semtech

Description: contains hardaware configuration Macros and Constants

License: Revised BSD License, see LICENSE.TXT file include in the project

Maintainer: Miguel Luis and Gregory Cristian
*/
 /******************************************************************************
  * @file    stm32l0xx_hw_conf.h
  * @author  MCD Application Team
  * @version V1.0
  * @date    04-Dec-2019
  * @brief   contains hardaware configuration Macros and Constants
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __HW_CONF_L0_H__
#define __HW_CONF_L0_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/* ADC MACRO redefinition */

#ifdef USE_STM32L0XX_NUCLEO
#define ADC_READ_CHANNEL                 ADC_CHANNEL_4
#define ADCCLK_ENABLE()                 __HAL_RCC_ADC1_CLK_ENABLE() ;
#define ADCCLK_DISABLE()                __HAL_RCC_ADC1_CLK_DISABLE() ;
#endif

/* --------------------------- SD Card HW definition -------------------------------- */
/* Definition for SD clock resources */
#define SD_SPIx                        SPI2
#define SD_CLK_ENABLE()                __HAL_RCC_SPI2_CLK_ENABLE()
#define SD_SCK_GPIO_CLK_ENABLE()       __HAL_RCC_GPIOB_CLK_ENABLE()
#define SD_MISO_GPIO_CLK_ENABLE()      __HAL_RCC_GPIOB_CLK_ENABLE()
#define SD_MOSI_GPIO_CLK_ENABLE()      __HAL_RCC_GPIOB_CLK_ENABLE()

#define SD_FORCE_RESET()               __HAL_RCC_SPI2_FORCE_RESET()
#define SD_RELEASE_RESET()             __HAL_RCC_SPI2_RELEASE_RESET()

/* Definition for SD Pins */
#define SD_NSS_PIN                     GPIO_PIN_12
#define SD_NSS_GPIO_PORT               GPIOB
#define SD_SCK_PIN                     GPIO_PIN_13
#define SD_SCK_GPIO_PORT               GPIOB
#define SD_SCK_AF                      GPIO_AF0_SPI2
#define SD_MISO_PIN                    GPIO_PIN_14
#define SD_MISO_GPIO_PORT              GPIOB
#define SD_MISO_AF                     GPIO_AF0_SPI2
#define SD_MOSI_PIN                    GPIO_PIN_15
#define SD_MOSI_GPIO_PORT              GPIOB
#define SD_MOSI_AF                     GPIO_AF0_SPI2

/* ---------------------------  SD Card PWR EN definition -------------------------------*/
#define SD_PWR_EN_PORT              GPIOB
#define SD_PWR_EN_PIN               GPIO_PIN_5

/* ---------------------------  GPIO EXTI definition -------------------------------*/
#define GPIO_EXTI_CLK_ENABLE()      __GPIOB_CLK_ENABLE()
#define GPIO_EXTI_PORT              GPIOB
#define GPIO_EXTI_PIN               GPIO_PIN_3

/* ---------------------------  GPIO ACT definition -------------------------------*/
#define GPIO_ACT_CLK_ENABLE()      __GPIOA_CLK_ENABLE()
#define GPIO_ACT_PORT              GPIOA
#define GPIO_ACT_PIN               GPIO_PIN_1

/* --------------------------- I2C HW definition -------------------------------*/
#define I2Cx                            I2C1
#define RCC_PERIPHCLK_I2Cx              RCC_PERIPHCLK_I2C1
#define RCC_I2CxCLKSOURCE_SYSCLK        RCC_I2C1CLKSOURCE_SYSCLK
#define I2Cx_CLK_ENABLE()               __HAL_RCC_I2C1_CLK_ENABLE()
#define I2Cx_SDA_GPIO_CLK_ENABLE()      __HAL_RCC_GPIOB_CLK_ENABLE()
#define I2Cx_SCL_GPIO_CLK_ENABLE()      __HAL_RCC_GPIOB_CLK_ENABLE() 

#define I2Cx_FORCE_RESET()              __HAL_RCC_I2C1_FORCE_RESET()
#define I2Cx_RELEASE_RESET()            __HAL_RCC_I2C1_RELEASE_RESET()

/* Definition for I2Cx Pins */
#define I2Cx_SCL_PIN                    GPIO_PIN_6
#define I2Cx_SCL_GPIO_PORT              GPIOB
#define I2Cx_SDA_PIN                    GPIO_PIN_7
#define I2Cx_SDA_GPIO_PORT              GPIOB
#define I2Cx_SCL_SDA_AF                 GPIO_AF1_I2C1

/* --------------------------- RTC HW definition -------------------------------- */

#define RTC_OUTPUT       DBG_RTC_OUTPUT

#define RTC_Alarm_IRQn              RTC_IRQn

/* --------------------------- USART2 HW definition -------------------------------*/
#define USARTX                           USART2
#define USARTX_CLK_ENABLE()              __USART2_CLK_ENABLE()
#define USARTX_RX_GPIO_CLK_ENABLE()      __GPIOA_CLK_ENABLE()
#define USARTX_TX_GPIO_CLK_ENABLE()      __GPIOA_CLK_ENABLE() 
#define DMAX_CLK_ENABLE()                __HAL_RCC_DMA1_CLK_ENABLE()

#define USARTX_FORCE_RESET()             __USART2_FORCE_RESET()
#define USARTX_RELEASE_RESET()           __USART2_RELEASE_RESET()


/* Definition for USARTx Pins */
#define USARTX_TX_PIN                  GPIO_PIN_2
#define USARTX_TX_GPIO_PORT            GPIOA  
#define USARTX_TX_AF                   GPIO_AF4_USART2
#define USARTX_RX_PIN                  GPIO_PIN_3
#define USARTX_RX_GPIO_PORT            GPIOA 
#define USARTX_RX_AF                   GPIO_AF4_USART2

/* Definition for USARTx's NVIC */
#define USARTX_IRQn                      USART2_IRQn
#define USARTX_IRQHandler                USART2_IRQHandler
/* Definition for USARTx's DMA */
#define USARTX_TX_DMA_CHANNEL             DMA1_Channel4

/* Definition for USARTx's DMA Request */
#define USARTX_TX_DMA_REQUEST             DMA_REQUEST_4

/* Definition for USARTx's NVIC */
#define USARTX_DMA_TX_IRQn                DMA1_Channel4_5_6_7_IRQn
#define USARTX_DMA_TX_IRQHandler          DMA1_Channel4_5_6_7_IRQHandler

#define USARTX_Priority 1
#define USARTX_DMA_Priority 1

/* ---------------------------  DS18B20 HW definition -------------------------------*/
#define DOUT_CLK_ENABLE()  __HAL_RCC_GPIOA_CLK_ENABLE()
#define DOUT_PORT          GPIOA	 
#define DOUT_PIN           GPIO_PIN_11
#define DOUT_READ()        HAL_GPIO_ReadPin(DOUT_PORT,DOUT_PIN)
#define DOUT_0             HAL_GPIO_WritePin(DOUT_PORT,DOUT_PIN,GPIO_PIN_RESET)
#define DOUT_1             HAL_GPIO_WritePin(DOUT_PORT,DOUT_PIN,GPIO_PIN_SET)

/* --------------------------- LPUART1 HW definition -------------------------------*/
#define USARTNB                           LPUART1
#define USARTNB_CLK_ENABLE()              __LPUART1_CLK_ENABLE()
#define USARTNB_RX_GPIO_CLK_ENABLE()      __GPIOB_CLK_ENABLE()
#define USARTNB_TX_GPIO_CLK_ENABLE()      __GPIOB_CLK_ENABLE() 
#define DMANB_CLK_ENABLE()                __HAL_RCC_DMA1_CLK_ENABLE()

#define USARTNB_FORCE_RESET()             __LPUART1_FORCE_RESET()
#define USARTNB_RELEASE_RESET()           __LPUART1_RELEASE_RESET()


/* Definition for USARTx Pins */
#define USARTNB_TX_PIN                  GPIO_PIN_11
#define USARTNB_TX_GPIO_PORT            GPIOB  
#define USARTNB_TX_AF                   GPIO_AF7_LPUART1
#define USARTNB_RX_PIN                  GPIO_PIN_10
#define USARTNB_RX_GPIO_PORT            GPIOB 
#define USARTNB_RX_AF                   GPIO_AF7_LPUART1

/* Definition for USARTx's NVIC */
#define USARTNB_IRQn                      RNG_LPUART1_IRQn
#define USARTNB_IRQHandler                RNG_LPUART1_IRQHandler
/* Definition for USARTx's DMA */
#define USARTNB_TX_DMA_CHANNEL             DMA1_Channel7

/* Definition for USARTx's DMA Request */
#define USARTNB_TX_DMA_REQUEST             DMA_REQUEST_5

/* Definition for USARTx's NVIC */
#define USARTNB_DMA_TX_IRQn                DMA1_Channel4_5_6_7_IRQn
#define USARTNB_DMA_TX_IRQHandler          DMA1_Channel4_5_6_7_IRQHandler

#define USARTNB_Priority 2
#define USARTNB_DMA_Priority 2

#ifdef __cplusplus
}
#endif

#endif /* __HW_CONF_L0_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
