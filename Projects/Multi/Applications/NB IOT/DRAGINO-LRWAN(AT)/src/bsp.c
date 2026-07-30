 /******************************************************************************
  * @file    bsp.c
  * @author  MCD Application Team
  * @version V1.0
  * @date    04-Dec-2019
  * @brief   manages the sensors on the application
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
#include <string.h>
#include <stdlib.h>
#include "hw.h"
#include "timeServer.h"
#include "bsp.h"

#include "pwr_out.h"
#include "gpio_exti.h"
#include "ds18b20.h"
#include "systime.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Exported functions ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

//static GPIO_InitTypeDef  GPIO_InitStruct;
static __IO uint16_t AD_code1=0;
extern uint16_t batteryLevel_mV;

void BSP_sensor_Read( sensor_t *sensor_data)
{
		HW_GetBatteryLevel( );
	
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_0,GPIO_PIN_RESET);
	  AD_code1=HW_AdcReadChannel( ADC_READ_CHANNEL );
	  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_0,GPIO_PIN_SET);
	
	  sensor_data->bat=AD_code1*batteryLevel_mV*2/4095;
	
	  sensor_data->temp_ds=DS18B20_GetTemp_SkipRom();
	
		struct tm localtime;
		SysTime_t sysTimeCurrent = { 0 };
		
		sysTimeCurrent=SysTimeGet();	
		SysTimeLocalTime( sysTimeCurrent.Seconds, &localtime );
	
	  sensor_data->year=localtime.tm_year-100;
	  sensor_data->mon=localtime.tm_mon;
	  sensor_data->day=localtime.tm_mday;
		sensor_data->hour=localtime.tm_hour;
		sensor_data->min=localtime.tm_min;
		sensor_data->sec=localtime.tm_sec;
}

void  BSP_sensor_Init( void  )
{
	pwr_control_IoInit();
	bat_voltage_collection();
	
	GPIO_ACT_IoInit();
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
