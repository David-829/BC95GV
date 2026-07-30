 /*
 / _____)             _              | |
( (____  _____ ____ _| |_ _____  ____| |__
 \____ \| ___ |    (_   _) ___ |/ ___)  _ \
 _____) ) ____| | | || |_| ____( (___| | | |
(______/|_____)_|_|_| \__)_____)\____)_| |_|
    (C)2013 Semtech

Description: LoRaMac classA device implementation

License: Revised BSD License, see LICENSE.TXT file include in the project

Maintainer: Miguel Luis, Gregory Cristian and Wael Guibene
*/
/******************************************************************************
  * @file    nb.h
  * @author  MCD Application Team
  * @version V1.0
  * @date    04-Dec-2019
  * @brief   lora API to drive the lora state Machine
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

#ifndef __NB_H__
#define __NB_H__

#ifdef __cplusplus
 extern "C" {
#endif
   
/* Includes ------------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/
   /*!
 * LoRaWAN confirmed messages
 */
	 
/* Exported types ------------------------------------------------------------*/


/*!
 * LoRa State Machine states 
 */
typedef enum eDevicState
{
    DEVICE_STATE_INIT,
    DEVICE_STATE_JOIN,
    DEVICE_STATE_JOINED,
    DEVICE_STATE_SEND,
    DEVICE_STATE_CYCLE,
    DEVICE_STATE_SLEEP
} DeviceState_t;

/**
 * NB Configuration
 */
typedef struct
{
 uint8_t DevEui[8];      
 uint8_t Device_ID[16];
 uint8_t Device_ID_size;
 uint8_t Product_ID[16];
 uint8_t Product_ID_size;	
 uint8_t AuthInfo[32];
 uint8_t AuthInfo_size;
 uint8_t Server_IP[4];
 uint16_t Server_port;	
 uint8_t userapn[32];
 uint8_t userapn_size;
 uint8_t usercops[32];
 uint8_t usercops_size;	
} nb_configuration_t;

/*!
 * LoRa State Machine states 
 */
typedef enum eTxEventType
{
/*!
 * @brief AppdataTransmition issue based on timer every TxDutyCycleTime
 */
    TX_ON_TIMER,
/*!
 * @brief AppdataTransmition external event plugged on OnSendEvent( )
 */
    TX_ON_EVENT
} TxEventType_t;

typedef struct sReceivedData
{
    uint8_t *Buffer;
    uint32_t DataSize;	
}sReceivedData_t;

typedef struct sNBMainCallback
{
	void ( *NBDownLinkDataControl)(sReceivedData_t *receivedata);
} NBMainCallback_t;

void EEPROM_Store_key(void);
void EEPROM_Store_Config(void);
void store_data(uint8_t size,uint8_t *data1,uint32_t data2);
void read_data(uint8_t size,uint8_t *data1,uint32_t data3,uint32_t data4,uint32_t data5,uint32_t data6,uint32_t data7,uint32_t data8,uint32_t data9,uint32_t data10);	 
void EEPROM_Read_Config(void);
void key_printf(void);
void nb_init(NBMainCallback_t *callbacks);

DeviceState_t lora_getDeviceState( void );
void str_to_hexstr(const char* str, char* hex);
void nb_connect_device_buff(void);
//void nb_send_sensor_data(float bat,double roll,float pitch,float yaw,uint16_t stdc,uint16_t tdc, uint8_t status,float temp,uint8_t csq);
void nb_send_sensor_data(float bat,double roll,float pitch,uint16_t stdc,uint16_t tdc, uint8_t status,float temp,uint8_t csq);
void nb_RxData_through_cmd(void);
void nb_RxData_through_cmd2(void);
uint8_t stringHexToByteArray(char *hexString, uint8_t *buffer, int8_t bufSize);
//uint8_t prepare_to_send(float bat,float roll,float pitch,float yaw,uint16_t stdc,uint16_t tdc,uint8_t status,float temp);
uint8_t prepare_to_send(float bat,float roll,float pitch,uint16_t stdc,uint16_t tdc,uint8_t status,float temp);

void nb_config_Device_ID_get(void);
void nb_config_Device_ID_set(uint8_t Device_ID[16],uint8_t datasize);
void nb_config_Product_ID_get(void);
void nb_config_Product_ID_set(uint8_t Product_ID[16],uint8_t datasize);
void nb_config_AuthInfo_get(void);
void nb_config_AuthInfo_set(uint8_t AuthInfo[32],uint8_t datasize);
void nb_config_Server_IP_get(void);
void nb_config_Server_IP_set(uint8_t Server_IP[5],uint16_t port);
void nb_config_userapn_get(void);
void nb_config_userapn_set(uint8_t userapn[32],uint8_t datasize);
void nb_config_usercops_get(void);
void nb_config_usercops_set(uint8_t usercops[32],uint8_t datasize);
uint8_t close_socket(void);
//uint8_t send_sensor_data(float bat,float roll,float pitch,float yaw,uint16_t sdtc,uint16_t tdc,uint8_t status,float temp,uint8_t csq);
uint8_t send_sensor_data(float bat,float roll,float pitch,uint16_t sdtc,uint16_t tdc,uint8_t status,float temp,uint8_t csq);
uint8_t connect_device(void);
uint8_t connect_network(void);
uint8_t get_socket(void);
uint8_t connect_apn(void);
uint8_t connect_cops(void);
uint8_t get_csq(void);
uint8_t get_imsi(void);
#ifdef __cplusplus
}
#endif

#endif /*__LORA_MAIN_H__*/

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
