/******************************************************************************
  * @file    nb.c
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

/* Includes ------------------------------------------------------------------*/
#include "hw.h"
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include "timeServer.h"
#include "nb.h"
#include "tiny_sscanf.h"
#include "flash_eraseprogram.h"
#include "at.h"

uint8_t rssi=0;
uint8_t ACK_status=0;
extern uint8_t exti_open_status;

extern uint8_t downlinkrssi;
extern uint32_t APP_TX_DUTYCYCLE;
extern uint32_t Store_DUTYCYCLE;
uint32_t password_get;
extern uint8_t Angle_change_threshold;
uint32_t FDR_status[1]={0x11};

char fix_header[10]={0x00, 0x04, 0x4D, 0x51, 0x54, 0x54, 0x04, 0xC0, 0x00, 0x14};
char *Ptr_socket="STREAM,6,56000,1";//create a socket

char Device_ID[16]="\0";
char Product_ID[16]="\0";
char AuthInfo[32]="\0";
char apn_id[32]="\0";
char cops_id[32]="\0";
char Ptr_server_ID[32]="\0";

char Ptr_device[254]="\0";//connect device
char Ptr_tx_data_buff[300]="\0";
uint8_t socket_type=0;
char uuid[254]="\0";
char dat_raw[254]="\0";
const uint8_t mqtt_type=0x10;
uint16_t remainedLength=0;

uint8_t receive_data_buff[64]={0};
sReceivedData_t rx={receive_data_buff};

char hex[3]="\0";
char hexstring[64]="\0";
char ostr[300]="\0";
char *return_data="\0";

static DeviceState_t DeviceState = DEVICE_STATE_INIT ;

static uint8_t config_count=0;
static uint8_t key_count=0;

//extern uint8_t time_mode;

static uint32_t s_config[32]; //store config
static uint32_t s_key[32];    //store key
 
static char sim_id_record[15];
extern TimerEvent_t TxTimer;

nb_configuration_t nb_config = 
{
  .Device_ID="0000",
	.Device_ID_size=4,
	.Product_ID="0000",
	.Product_ID_size=4,
	.AuthInfo="0000",
	.AuthInfo_size=4,
	.userapn="0000",
	.userapn_size=4,	
	.usercops="0000",
	.usercops_size=4,	
	.Server_port=0
};

NBMainCallback_t *NBMainCallbacks;

void nb_init(NBMainCallback_t *callbacks)
{
	uint8_t uapn[10]="NULL";
	uint8_t ucops[10]="NULL";
	  /* init the main call backs*/
  NBMainCallbacks = callbacks;
	
	if(*(__IO uint32_t *)DATA_EEPROM_BASE==0x00)
	{
		APP_TX_DUTYCYCLE=10800000;
		Store_DUTYCYCLE= 3600000;
//		time_mode=2;
		
		password_get=83724;
		Angle_change_threshold=10;
		exti_open_status=1;
		memset(nb_config.userapn,0x00,32);
		memcpy1(nb_config.userapn, uapn, 4);
		nb_config.userapn_size=4;
			
		memset(nb_config.usercops,0x00,32);
		memcpy1(nb_config.usercops, ucops, 4);
		nb_config.usercops_size=4;
		
		EEPROM_Store_Config();
		EEPROM_program(DATA_EEPROM_BASE,FDR_status,1);		
	}
  EEPROM_Read_Config();
 	
//	if(time_mode==1)
//	{
//		APP_TX_DUTYCYCLE=43200000;
//		Store_DUTYCYCLE= 10800000;
//	}
//	else if(time_mode==3)
//	{
//		APP_TX_DUTYCYCLE= 3600000;
//		Store_DUTYCYCLE=  3600000;
//	}
//	else if(time_mode==4)
//	{
//		APP_TX_DUTYCYCLE=300000;
//		Store_DUTYCYCLE= 300000;
//	}
//	else if(time_mode==2)
//	{
//		APP_TX_DUTYCYCLE=10800000;
//		Store_DUTYCYCLE=  3600000;
//	}
				
  memset(ostr,0x00,16);
	
	if(nb_config.Device_ID_size>0)
	{
		for(int i=0;i<nb_config.Device_ID_size;i++)
		{
			snprintf(ostr+strlen(ostr),nb_config.Device_ID_size,"%c",nb_config.Device_ID[i]);
		}	
		
		strncpy(Device_ID,ostr,sizeof(ostr));
  }
	
	PPRINTF("Device ID= %s\r\n",Device_ID);
	
	memset(ostr,0x00,16);
	
	if(nb_config.Product_ID_size>0)
	{
		for(int i=0;i<nb_config.Product_ID_size;i++)
		{
			snprintf(ostr+strlen(ostr),nb_config.Product_ID_size,"%c",nb_config.Product_ID[i]);
		}	
		
		strncpy(Product_ID,ostr,sizeof(ostr));
  }
	PPRINTF("Product ID= %s\r\n",Product_ID);
	
	memset(ostr,0x00,32);
	
	if(nb_config.AuthInfo_size>0)
	{
		for(int i=0;i<nb_config.AuthInfo_size;i++)
		{
			snprintf(ostr+strlen(ostr),nb_config.AuthInfo_size,"%c",nb_config.AuthInfo[i]);
		}	
		
		strncpy(AuthInfo,ostr,sizeof(ostr));
  }
	PPRINTF("AuthInfo= %s\r\n",AuthInfo);
	memset(ostr,0x00,32);
	
	if(nb_config.userapn_size>0)
	{
		for(int i=0;i<nb_config.userapn_size;i++)
		{
			snprintf(ostr+strlen(ostr),nb_config.userapn_size,"%c",nb_config.userapn[i]);
		}	
		
		strncpy(apn_id,ostr,sizeof(ostr));
  }
	PPRINTF("APN= %s\r\n",apn_id);

	memset(ostr,0x00,32);
	
	if(nb_config.usercops_size>0)
	{
		for(int i=0;i<nb_config.usercops_size;i++)
		{
			snprintf(ostr+strlen(ostr),nb_config.usercops_size,"%c",nb_config.usercops[i]);
		}	
		
		strncpy(cops_id,ostr,sizeof(ostr));
  }
	PPRINTF("COPS= %s\r\n",cops_id);
	memset(ostr,0x00,32);
	
	snprintf(ostr,sizeof(ostr),"%d.%d.%d.%d,%d",nb_config.Server_IP[0],nb_config.Server_IP[1],nb_config.Server_IP[2],nb_config.Server_IP[3],nb_config.Server_port);
	
	strncpy(Ptr_server_ID,ostr,sizeof(ostr));
	PPRINTF("Server IP & PORT= %s\r\n",ostr);	
	
	if(nb_config.Device_ID_size>0 && nb_config.Product_ID_size>0 && nb_config.AuthInfo_size>0)
	{
		if(APP_TX_DUTYCYCLE>=180000)
		{
			NB_SetNRB(NULL);
		}
		else
			PPRINTF("STDC or TDC setting error\r\n");	
  }
	else
		PPRINTF("Keys error\r\n");
	
		uint32_t config[4];
//	uint8_t sim_id[15];
	
	config[0]=*(__IO uint32_t *)EEPROM_USER_START_ADDR_SIM;
	config[1]=*(__IO uint32_t *)(EEPROM_USER_START_ADDR_SIM+4);
	config[2]=*(__IO uint32_t *)(EEPROM_USER_START_ADDR_SIM+8);
	config[3]=*(__IO uint32_t *)(EEPROM_USER_START_ADDR_SIM+12);
	
	sim_id_record[0]=config[0]>>24 & 0xFF;
	sim_id_record[1]=config[0]>>16 & 0xFF;
	sim_id_record[2]=config[0]>>8 & 0xFF;
	sim_id_record[3]=config[0] & 0xFF;
	
	sim_id_record[4]=config[1]>>24 & 0xFF;
	sim_id_record[5]=config[1]>>16 & 0xFF;
	sim_id_record[6]=config[1]>>8 & 0xFF;
	sim_id_record[7]=config[1] & 0xFF;
	
	sim_id_record[8]=config[2]>>24 & 0xFF;
	sim_id_record[9]=config[2]>>16 & 0xFF;
	sim_id_record[10]=config[2]>>8 & 0xFF;
	sim_id_record[11]=config[2] & 0xFF;	
	
	sim_id_record[12]=config[3]>>24 & 0xFF;
	sim_id_record[13]=config[3]>>16 & 0xFF;
	sim_id_record[14]=config[3]>>8 & 0xFF;	
	
	for(int i=0;i<15;i++)
	PPRINTF("%c",sim_id_record[i]);
	
	AT_PRINTF("\r\n");
}

void nb_RxData_through_cmd(void)
{
	char *remain_len="\0";
	uint8_t i=0,j=0,num[5]={0},re_len=0,dat_raw_len=0;
	ACK_status=0;
	
	if(rx_utill_NSONMI()==1)
	{
		do
		{
			HAL_Delay(200);
			i=0;
			j=0;
      re_len=0;
			
			memset(uuid,0x00,254);
			memset(dat_raw,0x00,254);
			memset(ostr,0x00,254);
			snprintf(ostr,sizeof(ostr),"%d,%d",socket_type,100);
			NB_SetNSORF(ostr);
	
			while(ostr[i]!='\0' && i<254)
			{
				if(ostr[i]==',')
				{
					num[j]=i;
					j++;
				}
				
				if(j==5)
				{
					break;
				}

				i++;
			}

			if(j==5)
			{
				strncpy(dat_raw,(ostr+num[3]+1),num[4]-num[3]-1);//dat_raw:uuid & data	
				remain_len = strchr((strchr((strchr((strchr((strchr(ostr,',') + 1),',') + 1),',')+1),',')+1),',')+1;//,,,,,remain_len
				re_len=atoi(remain_len);

				dat_raw_len=strlen(dat_raw);
				if(dat_raw_len>8)
				{
					strncpy(uuid,(dat_raw+20),72);
					strncpy(hexstring,(dat_raw+92),strlen(dat_raw)-91);
					
					snprintf(ostr,sizeof(ostr),"%d,%d,%02X%02X%s%s%s",socket_type,47,0x30,45,"002A24637273702F",uuid,"31");
					if(NB_SetNSOSD(ostr)==AT_OK)
					{
						ACK_status=1;
//						rx.DataSize=stringHexToByteArray(hexstring,rx.Buffer,64);
//					  rx.Buffer[rx.DataSize] = NULL;	
//				
//					  NBMainCallbacks->NBDownLinkDataControl(rx.Buffer,rx.DataSize);
					}
				}
				else
				{
					if(strncmp(dat_raw,"40020001",8) == 0)
					{
						PPRINTF("Publish ACK OK\r\n");
            ACK_status=1;
					}
					else if(strncmp(dat_raw,"20020000",8)==0)
					{
						PPRINTF("Connect ACK OK\r\n");
            ACK_status=1;
					}
					else
					{
						PPRINTF("wrong keys\r\n");
            ACK_status=1;
					}
				}
			}
			else
			{
				PPRINTF("Receive data error\r\n");
			}
		}while(re_len>0);
	}
	else
		PPRINTF("Receive data timeout\r\n");
}

void nb_RxData_through_cmd2(void)
{
	char *remain_len="\0";
	uint8_t i=0,j=0,num[5]={0},re_len=0,dat_raw_len=0;
	
	do
	{
		HAL_Delay(200);
		i=0;
		j=0;
    re_len=0;
		
		memset(dat_raw,0x00,254);
		memset(ostr,0x00,254);
		snprintf(ostr,sizeof(ostr),"%d,%d",socket_type,100);
		NB_SetNSORF(ostr);
		
		while(ostr[i]!='\0' && i<254)
		{
			if(ostr[i]==',')
			{
				num[j]=i;
				j++;
			}
			
			if(j==5)
			{
				break;
			}

			i++;
		}

		if(j==5)
		{
			strncpy(dat_raw,(ostr+num[3]+1),num[4]-num[3]-1);//dat_raw:uuid & data	
			remain_len= strchr((strchr((strchr((strchr((strchr(ostr,',') + 1),',') + 1),',')+1),',')+1),',')+1;//,,,,,remain_len
			re_len=atoi(remain_len);
			
			dat_raw_len=strlen(dat_raw);
			if(dat_raw_len>8)
			{
				strncpy(uuid,(dat_raw+20),72);
				strncpy(hexstring,(dat_raw+92),strlen(dat_raw)-91);
				
				snprintf(ostr,sizeof(ostr),"%d,%d,%02X%02X%s%s%s",socket_type,47,0x30,45,"002A24637273702F",uuid,"31");
				if(NB_SetNSOSD(ostr)==AT_OK)
				{			
					rx.DataSize=stringHexToByteArray(hexstring,rx.Buffer,64);
					rx.Buffer[rx.DataSize] = NULL;	
				
					NBMainCallbacks->NBDownLinkDataControl(&rx);
				}
			}
			else
			{
				if(strncmp(dat_raw,"40020001",8) == 0)
				{
					PPRINTF("Publish ACK OK\r\n");
				}
				else if(strncmp(dat_raw,"20020000",8)==0)
				{
					PPRINTF("Connect ACK OK\r\n");
				}
				else
				{
					PPRINTF("wrong keys\r\n");
				}
			}
		}
		else
		{
			PPRINTF("Receive data error\r\n");
		}		
	}while(re_len>0);
}

void str_to_hexstr(const char* str, char* hex)
{
    const char* cHex = "0123456789ABCDEF";
    uint16_t i=0;
    for(uint16_t j =0; j < strlen(str); j++)
    {
        unsigned int a =  (unsigned int) str[j];
        hex[i++] = cHex[(a & 0xf0) >> 4];
        hex[i++] = cHex[(a & 0x0f)];
    }
    hex[i] = '\0';
}

uint8_t stringHexToByteArray( char *hexString, uint8_t *buffer, int8_t bufSize)
{
    uint8_t count = 0;
    char hex[3];
    hex[2] = '\0';

    while( (*hexString != '\0') && (*(hexString + 1) != '\0') )
    {
    	// Separate two digits(i.e 1 HexByte) from the hex string
        hex[0] = *hexString;
        hex[1] = *(hexString + 1);

        if((tiny_sscanf(hex, "%hhx",&buffer[count]) != 1))
        {
            // hex doesn't have valid numbers
            break;
        }
        count++;
        if (count == bufSize)
        {
          // We are out of space
          break;
        }
        // Advance string hex pointer by two
        hexString += 2;
    }
	
	buffer[count] = NULL;
	
    return count;
}

void nb_connect_device_buff(void)
{
	uint16_t len=0;
	memset(ostr,0x00,254);
	snprintf(Ptr_device,sizeof(ostr),"%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X",fix_header[0],fix_header[1],fix_header[2],fix_header[3],fix_header[4],fix_header[5],fix_header[6],fix_header[7],fix_header[8],fix_header[9]);
	
	len=strlen(Device_ID);//Device ID
	snprintf(ostr,sizeof(ostr),"%04X",len);
	strncat(Ptr_device,ostr,sizeof(Ptr_device)-1);
  str_to_hexstr(Device_ID,ostr);
	strncat(Ptr_device,ostr,sizeof(Ptr_device)-1);
	
	len=strlen(Product_ID);//Product ID
	snprintf(ostr,sizeof(ostr),"%04X",len);
	strncat(Ptr_device,ostr,sizeof(Ptr_device)-1);
	str_to_hexstr(Product_ID,ostr);
	strncat(Ptr_device,ostr,sizeof(Ptr_device)-1);
	
	len=strlen(AuthInfo);//AuthInfo
	snprintf(ostr,sizeof(ostr),"%04X",len);
	strncat(Ptr_device,ostr,sizeof(Ptr_device)-1);
	str_to_hexstr(AuthInfo,ostr);
	strncat(Ptr_device,ostr,sizeof(Ptr_device)-1);
	
	len=strlen(Ptr_device)/2;
	snprintf(ostr,sizeof(ostr),"%d,%d,%02X%02X",socket_type,(len+2),0x10,len);//MQTT type 0x10
	
	strncat(ostr,Ptr_device,sizeof(ostr)-1);
	strncpy(Ptr_device,ostr,sizeof(Ptr_device));
	
//	PPRINTF("struct=%s\r",Ptr_device);
}

//void nb_send_sensor_data(float bat,double roll,float pitch,float yaw,uint16_t stdc,uint16_t tdc, uint8_t status,float temp,uint8_t csq)
void nb_send_sensor_data(float bat,double roll,float pitch,uint16_t stdc,uint16_t tdc, uint8_t status,float temp,uint8_t csq)
{
	char p[40]="\0";
	uint16_t value;

	uint16_t len=0;

	memset(ostr,0x00,300);
//  snprintf(ostr,sizeof(ostr),"{\"TREE\":{\"Bat\":%0.1f,\"Roll\":%0.2f,\"Pitch\":%0.2f,\"Yaw\":%0.2f,\"STDC\":%d,\"TDC\":%d,\"Status\":%d,\"Tem\":%0.2f,\"CSQ\":%d}}",(bat*10/10),(roll*100/100),(pitch*100/100),(yaw*100/100),stdc,tdc,status,temp,csq);
	snprintf(ostr,sizeof(ostr),"{\"TREE\":{\"Bat\":%0.1f,\"Roll\":%0.2f,\"Pitch\":%0.2f,\"STDC\":%d,\"TDC\":%d,\"Status\":%d,\"Tem\":%0.2f,\"CSQ\":%d}}",(bat*10/10),(roll*100/100),(pitch*100/100),stdc,tdc,status,temp,csq);
	strncpy(Ptr_tx_data_buff,ostr,sizeof(Ptr_tx_data_buff));
	
	str_to_hexstr(ostr,Ptr_tx_data_buff);
	
	len=strlen(Ptr_tx_data_buff)/2;
	
	/*[ 0x00 0x03 ]      // TopicNameLen=3 
    [ 0x24 0x64 0x70 ] // TopicName=$dp 
    [ 0x00 0x01 ]      // PacketIdentifier=1 

    [ 0x03 ]           // DpType=3 TimeSet=0 
	*/
	
	snprintf(p,sizeof(p),"%02X%02X%02X%02X%02X%02X%02X%02X%04X",0x00, 0x03, 0x24, 0x64, 0x70, 0x00, 0x01, 0x03 ,len);
//	
//	strncat(ostr,Ptr_tx_data_buff,sizeof(ostr)-1);
//	strncpy(Ptr_tx_data_buff,ostr,sizeof(Ptr_tx_data_buff));
	
//	strncpy(ostr,p,sizeof(p));
	len=(strlen(Ptr_tx_data_buff)+strlen(p))/2;
	
	if(len<=127)
	{
		snprintf(ostr,sizeof(ostr),"%d,%d,%02X%02X",socket_type,(len+2),0x32,len); // MQTT type=3  DupFlag=0 QosLevel=1 Retain=0 
	}
	else if(len>127&&len<16384)
	{
		value=len/128;
		value |=((len%128)|0X80)<<8;
		snprintf(ostr,sizeof(ostr),"%d,%d,%02X%04X",socket_type,(len+3),0x32,value); // MQTT type=3  DupFlag=0 QosLevel=1 Retain=0
	}
	
	strncat(ostr,p,sizeof(ostr)-1);
	
//	strcat(ostr,Ptr_tx_data_buff);
//	strncpy(Ptr_tx_data_buff,ostr,sizeof(Ptr_tx_data_buff));
//  PPRINTF("%d %d\r",strlen(ostr),strlen(Ptr_tx_data_buff));
  for(uint16_t i=strlen(ostr),j=0;j<strlen(Ptr_tx_data_buff);i++,j++)
	{
		ostr[i]=Ptr_tx_data_buff[j];
	}
	
	for(uint16_t i=0;i<strlen(ostr);i++)
	{
		Ptr_tx_data_buff[i]=ostr[i];
	}
	
//	PPRINTF("%d %d\r",strlen(ostr),strlen(Ptr_tx_data_buff));
////	PPRINTF("struct=%s\r",ostr);
////	PPRINTF("struct=%s\r",Ptr_tx_data_buff);
//	for(uint16_t i=0;i<strlen(Ptr_tx_data_buff);i++)
//	PPRINTF("%c",Ptr_tx_data_buff[i]);
//	PRINTF("\r");
}

//uint8_t prepare_to_send(float bat,float roll,float pitch,float yaw,uint16_t stdc,uint16_t tdc,uint8_t status,float temp)
uint8_t prepare_to_send(float bat,float roll,float pitch,uint16_t stdc,uint16_t tdc,uint8_t status,float temp)
{		
	memset(ostr,0x00,254);		
	
	if(get_imsi()!=0)
	{
		return 1;
	}
	
	if(get_csq()!=0)
	{
		return 2;
	}
	
	if(get_socket()!=0)
	{
		return 3;
	}
	
	if(connect_network()!=0)
	{
		return 4;
	}
	
	if(connect_device()!=0)
	{
		return 5;
	}
	
//	if(send_sensor_data(bat,roll,pitch,yaw,stdc,tdc,status,temp,downlinkrssi)!=0)
	if(send_sensor_data(bat,roll,pitch,stdc,tdc,status,temp,downlinkrssi)!=0)
	{
		return 6;
	}
	
	if(close_socket()!=0)
	{
		return 7;
	}
	rx.DataSize=stringHexToByteArray(hexstring,rx.Buffer,64);
//		memcpy(hexstring,"\0",64);
	hexstring[0]='\0';
	rx.Buffer[rx.DataSize] = NULL;
	
	if(rx.DataSize>0)
	{
		NBMainCallbacks->NBDownLinkDataControl(&rx);
	}
	memset(rx.Buffer,0x00,64);
	rx.DataSize=0;
	
	return 0;
}

uint8_t get_imsi(void)
{
	uint8_t times=0;
	do
	{
		times++;
		if(NB_GetIMSI(ostr)==AT_OK)
		{
			if(strncmp(sim_id_record,ostr,15)!=0)
			{
				TimerStop( &TxTimer);
				return 1;
			}
				
			break;
		}
		
		HAL_Delay(200);
		if(times>3)
		{
			PPRINTF("Get IMSI error,Please check sim card\r");
			NB_SetNRB(NULL);
			return 1;
		}
	}while(times<4);
	
	return 0;
}

uint8_t get_csq(void)
{
	uint8_t times=0,ber=0;		
	do
	{
		times++;
		if(NB_GetCSQ(ostr)==AT_OK)
		{
			return_data=&ostr[5];//skip +CSQ:
			if(tiny_sscanf(return_data, "%d,%d", &(rssi),&(ber))!=2)
			{
				break;
			}

			downlinkrssi=rssi;
			if(rssi>35)
			{
				PPRINTF("Not known or not detectable\r");
//				return 2;
			}
			else
			{					
				PPRINTF("rssi=%d\r",rssi);
				break;
			}
		}
		
		HAL_Delay(200);
		if(times>3)
		{
			PPRINTF("Get CSQ error,Not known or not detectable\r");
			NB_SetNRB(NULL);
			return 2;
		}
	}while(times<4);
	
	return 0;
}

uint8_t get_socket(void)
{
	uint8_t times=0;
	do
	{
		strncpy(ostr,Ptr_socket,sizeof(ostr));
		times++;
		if(NB_SetNSOCR(ostr)==AT_OK)
		{
			socket_type=atoi(ostr);
			break;
		}
		else
		{
			HAL_Delay(200);
			snprintf(ostr,sizeof(ostr),"%s","1");
			NB_SetNSOCL(ostr);
		}
		
		HAL_Delay(200);
		if(times>3)
		{
			PPRINTF("create a socket error\r");
			NB_SetNRB(NULL);
			return 3;
		}
	}while(times<4);
	
	return 0;
}

uint8_t connect_network(void)
{
	uint8_t	times=0;
	do
	{
		snprintf(ostr,sizeof(ostr),"%d,",socket_type);
		strncat(ostr,Ptr_server_ID,sizeof(ostr)-1);
		times++;
		if(NB_SetNSOCO(ostr)==AT_OK)
		{
			break;
		}
		
		HAL_Delay(200);
		if(times>3)
		{
			PPRINTF("connect server error\r");
			NB_SetNRB(NULL);
			return 4;
		}
	}while(times<4);
	
	return 0;
}

uint8_t connect_device(void)
{
	uint8_t times=0;
	do
	{
		nb_connect_device_buff();
		strncpy(ostr,Ptr_device,sizeof(ostr));
		times++;
		if(NB_SetNSOSD(ostr)==AT_OK)
		{
			nb_RxData_through_cmd();
		}
		
		if(ACK_status==1)
		{
			break;
		}
		
		HAL_Delay(200);
		if(times>3)
		{
			PPRINTF("connect device error\r");
			NB_SetNRB(NULL);
			return 5;
		}
	}while(times<4);
	
	return 0;
}

//uint8_t send_sensor_data(float bat,float roll,float pitch,float yaw,uint16_t sdtc,uint16_t tdc,uint8_t status,float temp,uint8_t csq)
uint8_t send_sensor_data(float bat,float roll,float pitch,uint16_t sdtc,uint16_t tdc,uint8_t status,float temp,uint8_t csq)
{
	uint8_t times=0;
	do
	{
//		nb_send_sensor_data(bat,roll,pitch,yaw,sdtc,tdc,status,temp,csq);
		nb_send_sensor_data(bat,roll,pitch,sdtc,tdc,status,temp,csq);
		strncpy(ostr,Ptr_tx_data_buff,sizeof(ostr));
		times++;
		if(NB_SetNSOSD(ostr)==AT_OK)
		{
			nb_RxData_through_cmd();
		}
		
		if(ACK_status==1)
		{
			break;
		}
			
		HAL_Delay(200);
		if(times>3)
		{
			PPRINTF("send message error\r");
			NB_SetNRB(NULL);
			return 6;
		}
	}while(times<4);
	
	return 0;
}

uint8_t close_socket(void)
{
	uint8_t	times=0;
	do
	{
//		snprintf(ostr,sizeof(ostr),"%s","1");
		snprintf(ostr,sizeof(ostr),"%d,",socket_type);
		times++;
		if(NB_SetNSOCL(ostr)==AT_OK)
		{
			break;
		}
		
		HAL_Delay(200);
		if(times>3)
		{
			PPRINTF("close socket error\r");
			return 7;
		}
	}while(times<4);
	
	return 0;
}

uint8_t connect_apn(void)
{
	uint8_t times=0;
	do
	{
		snprintf(ostr,sizeof(ostr),"%d,",1);
		strcat(ostr,"\"IPV4V6\",\"");
		strcat(ostr,(char*)apn_id);		
		strcat(ostr,"\"");		
		times++;		

		if(NB_apn_set(ostr)==AT_OK)
		{	
			PPRINTF("Successfully set to the APN\r\n");
			break;
		}			

		HAL_Delay(200);
		if(times>3)
		{
			PPRINTF("Failed to Set APN\r\n");
		}
	}while(times<4);	
	
	return 0;
}

uint8_t connect_cops(void)
{
	uint8_t times=0;
	do
	{
			snprintf(ostr,sizeof(ostr),"%d,",1);
		strcat(ostr,"2,\"");
		strcat(ostr,(char*)cops_id);		
		strcat(ostr,"\"");		
		times++;		

		if(NB_cops_set(ostr)==AT_OK)
		{
			PPRINTF("Successfully set to the COPS\r\n");			
			break;
		}			

		HAL_Delay(200);
		if(times>3)
		{
			PPRINTF("Failed to Set COPS\r\n");
		}
	}while(times<4);	
	return 0;
}

void nb_config_Device_ID_get(void)
{
	char p[16]="\0";
	
	memset(p,0x00,16);
	
	for(int i=0;i<nb_config.Device_ID_size;i++)
	{
	  snprintf(p+strlen(p),nb_config.Device_ID_size,"%c",nb_config.Device_ID[i]);
	}	
	PPRINTF("%s\r\n",p);
}

void nb_config_Device_ID_set(uint8_t Device_ID[16],uint8_t datasize)
{
	memset(nb_config.Device_ID,0x00,16);
  memcpy1(nb_config.Device_ID, Device_ID, datasize);
	nb_config.Device_ID_size=datasize;
}

void nb_config_Product_ID_get(void)
{
	char p[16]="\0";
	
	memset(p,0x00,16);
	
	for(int i=0;i<nb_config.Product_ID_size;i++)
	{
	  snprintf(p+strlen(p),nb_config.Product_ID_size,"%c",nb_config.Product_ID[i]);
	}	
	PPRINTF("%s\r\n",p);
}

void nb_config_Product_ID_set(uint8_t Product_ID[16],uint8_t datasize)
{
	memset(nb_config.Product_ID,0x00,16);
  memcpy1(nb_config.Product_ID, Product_ID, datasize);
	nb_config.Product_ID_size=datasize;
}

void nb_config_AuthInfo_get(void)
{
	char p[32]="\0";
	
	memset(p,0x00,32);
	
	for(int i=0;i<nb_config.AuthInfo_size;i++)
	{
	  snprintf(p+strlen(p),nb_config.AuthInfo_size,"%c",nb_config.AuthInfo[i]);
	}	
	PPRINTF("%s\r\n",p);
}

void nb_config_AuthInfo_set(uint8_t AuthInfo[32],uint8_t datasize)
{
	memset(nb_config.AuthInfo,0x00,32);
  memcpy1(nb_config.AuthInfo, AuthInfo, datasize);
	nb_config.AuthInfo_size=datasize;
}

void nb_config_Server_IP_get(void)
{
	char p[32]="\0";
	
	memset(p,0x00,32);
	
	snprintf(p,sizeof(p),"%d.%d.%d.%d,%d",nb_config.Server_IP[0],nb_config.Server_IP[1],nb_config.Server_IP[2],nb_config.Server_IP[3],nb_config.Server_port);
	
	PPRINTF("%s\r\n",p);
}

void nb_config_Server_IP_set(uint8_t Server_IP[4],uint16_t port)
{
	memset(nb_config.Server_IP,0x00,4);
  memcpy1(nb_config.Server_IP, Server_IP, 4);
	
	nb_config.Server_port=port;
}

void nb_config_userapn_get(void)
{
	char p[32]="\0";
	
	memset(p,0x00,32);
	
	for(int i=0;i<nb_config.userapn_size;i++)
	{
	  snprintf(p+strlen(p),nb_config.userapn_size,"%c",nb_config.userapn[i]);
	}	
	PPRINTF("%s\r\n",p);
}

void nb_config_userapn_set(uint8_t userapn[32],uint8_t datasize)
{
	memset(nb_config.userapn,0x00,32);
  memcpy1(nb_config.userapn, userapn, datasize);
	nb_config.userapn_size=datasize;
}

void nb_config_usercops_get(void)
{
	char p[32]="\0";
	
	memset(p,0x00,32);
	
	for(int i=0;i<nb_config.usercops_size;i++)
	{
	  snprintf(p+strlen(p),nb_config.usercops_size,"%c",nb_config.usercops[i]);
	}	
	PPRINTF("%s\r\n",p);
}

void nb_config_usercops_set(uint8_t usercops[32],uint8_t datasize)
{
	memset(nb_config.usercops,0x00,32);
  memcpy1(nb_config.usercops, usercops, datasize);
	nb_config.usercops_size=datasize;
}

DeviceState_t lora_getDeviceState( void )
{
  return DeviceState;
}

void store_data(uint8_t size,uint8_t *data1,uint32_t data2)
{
	uint32_t data_32=0;
		switch(size)
		{
			case 1:s_key[key_count++]=data2;break;
			case 8:
             data_32|=data1[0]<<24;
	           data_32|=data1[1]<<16;
	           data_32|=data1[2]<<8;
	           data_32|=data1[3];
	           s_key[key_count++]=data_32;
	           data_32=0;
	           data_32|=data1[4]<<24;
	           data_32|=data1[5]<<16;
	           data_32|=data1[6]<<8;
	           data_32|=data1[7];
	           s_key[key_count++]=data_32;
	           data_32=0;break;
			case 16:
				     data_32|=data1[0]<<24;
	           data_32|=data1[1]<<16;
	           data_32|=data1[2]<<8;
	           data_32|=data1[3];
	           s_key[key_count++]=data_32;
	           data_32=0;
	           data_32|=data1[4]<<24;
	           data_32|=data1[5]<<16;
	           data_32|=data1[6]<<8;
	           data_32|=data1[7];
	           s_key[key_count++]=data_32;
	           data_32=0;
			       data_32|=data1[8]<<24;
	           data_32|=data1[9]<<16;
	           data_32|=data1[10]<<8;
	           data_32|=data1[11];
	           s_key[key_count++]=data_32;
	           data_32=0;
	           data_32|=data1[12]<<24;
	           data_32|=data1[13]<<16;
	           data_32|=data1[14]<<8;
	           data_32|=data1[15];
	           s_key[key_count++]=data_32;
	           data_32=0;break;
			case 32:
				     data_32|=data1[0]<<24;
	           data_32|=data1[1]<<16;
	           data_32|=data1[2]<<8;
	           data_32|=data1[3];
	           s_key[key_count++]=data_32;
	           data_32=0;
	           data_32|=data1[4]<<24;
	           data_32|=data1[5]<<16;
	           data_32|=data1[6]<<8;
	           data_32|=data1[7];
	           s_key[key_count++]=data_32;
	           data_32=0;
			       data_32|=data1[8]<<24;
	           data_32|=data1[9]<<16;
	           data_32|=data1[10]<<8;
	           data_32|=data1[11];
	           s_key[key_count++]=data_32;
	           data_32=0;
	           data_32|=data1[12]<<24;
	           data_32|=data1[13]<<16;
	           data_32|=data1[14]<<8;
	           data_32|=data1[15];
	           s_key[key_count++]=data_32;						 						 
						 data_32|=data1[16]<<24;
	           data_32|=data1[17]<<16;
	           data_32|=data1[18]<<8;
	           data_32|=data1[19];
	           s_key[key_count++]=data_32;
	           data_32=0;
	           data_32|=data1[20]<<24;
	           data_32|=data1[21]<<16;
	           data_32|=data1[22]<<8;
	           data_32|=data1[23];
	           s_key[key_count++]=data_32;
	           data_32=0;
			       data_32|=data1[24]<<24;
	           data_32|=data1[25]<<16;
	           data_32|=data1[26]<<8;
	           data_32|=data1[27];
	           s_key[key_count++]=data_32;
	           data_32=0;
	           data_32|=data1[28]<<24;
	           data_32|=data1[29]<<16;
	           data_32|=data1[30]<<8;
	           data_32|=data1[31];
	           s_key[key_count++]=data_32;
	           data_32=0;break;						 
		  default:break;
		}
}

void read_data(uint8_t size,uint8_t *data1,uint32_t data3,uint32_t data4,uint32_t data5,uint32_t data6,uint32_t data7,uint32_t data8,uint32_t data9,uint32_t data10)
{
	switch(size)
		{
		case 8:
			     data1[0]=(data3>>24)&0xFF;
		       data1[1]=(data3>>16)&0xFF;
		       data1[2]=(data3>>8)&0xFF;
		       data1[3]=(data3)&0xFF;
		       data1[4]=(data4>>24)&0xFF;
		       data1[5]=(data4>>16)&0xFF;
		       data1[6]=(data4>>8)&0xFF;
		       data1[7]=(data4)&0xFF;break;
		case 16:
			     data1[0]=(data3>>24)&0xFF;
		       data1[1]=(data3>>16)&0xFF;
		       data1[2]=(data3>>8)&0xFF;
		       data1[3]=(data3)&0xFF;
		       data1[4]=(data4>>24)&0xFF;
		       data1[5]=(data4>>16)&0xFF;
		       data1[6]=(data4>>8)&0xFF;
		       data1[7]=(data4)&0xFF;
		       data1[8]=(data5>>24)&0xFF;
		       data1[9]=(data5>>16)&0xFF;
		       data1[10]=(data5>>8)&0xFF;
		       data1[11]=(data5)&0xFF;
		       data1[12]=(data6>>24)&0xFF;
		       data1[13]=(data6>>16)&0xFF;
		       data1[14]=(data6>>8)&0xFF;
		       data1[15]=(data6)&0xFF;break;
		case 32:
			     data1[0]=(data3>>24)&0xFF;
		       data1[1]=(data3>>16)&0xFF;
		       data1[2]=(data3>>8)&0xFF;
		       data1[3]=(data3)&0xFF;
		       data1[4]=(data4>>24)&0xFF;
		       data1[5]=(data4>>16)&0xFF;
		       data1[6]=(data4>>8)&0xFF;
		       data1[7]=(data4)&0xFF;
		       data1[8]=(data5>>24)&0xFF;
		       data1[9]=(data5>>16)&0xFF;
		       data1[10]=(data5>>8)&0xFF;
		       data1[11]=(data5)&0xFF;
		       data1[12]=(data6>>24)&0xFF;
		       data1[13]=(data6>>16)&0xFF;
		       data1[14]=(data6>>8)&0xFF;
		       data1[15]=(data6)&0xFF;
		
			     data1[16]=(data7>>24)&0xFF;
		       data1[17]=(data7>>16)&0xFF;
		       data1[18]=(data7>>8)&0xFF;
		       data1[19]=(data7)&0xFF;
		       data1[20]=(data8>>24)&0xFF;
		       data1[21]=(data8>>16)&0xFF;
		       data1[22]=(data8>>8)&0xFF;
		       data1[23]=(data8)&0xFF;
		       data1[24]=(data9>>24)&0xFF;
		       data1[25]=(data9>>16)&0xFF;
		       data1[26]=(data9>>8)&0xFF;
		       data1[27]=(data9)&0xFF;
		       data1[28]=(data10>>24)&0xFF;
		       data1[29]=(data10>>16)&0xFF;
		       data1[30]=(data10>>8)&0xFF;
		       data1[31]=(data10)&0xFF;break;		
		default:break;					
		}
}

void EEPROM_Store_key(void)
{
	store_data(8,nb_config.DevEui,0);
	store_data(16,nb_config.Device_ID,0);
	store_data(16,nb_config.Product_ID,0);
	store_data(32,nb_config.AuthInfo,0);
	
	s_key[key_count++]=nb_config.Device_ID_size<<24|nb_config.Product_ID_size<<16|nb_config.AuthInfo_size<<8|nb_config.userapn_size;
	
	s_key[key_count++]=nb_config.Server_IP[0]<<24|nb_config.Server_IP[1]<<16|nb_config.Server_IP[2]<<8|nb_config.Server_IP[3];
	s_key[key_count++]=nb_config.usercops_size<<24|nb_config.Server_port;

	
	EEPROM_program(EEPROM_USER_START_ADDR_KEY,s_key,key_count);//store key

	key_count=0;
	
	store_data(32,nb_config.userapn,0);
	store_data(32,nb_config.usercops,0);
	
	EEPROM_program(EEPROM_APN_START_ADDR_CONFIG,s_key,key_count);
	key_count=0;	
	
}

void EEPROM_Store_Config(void)
{
	s_config[config_count++]=password_get;
	
	s_config[config_count++]=APP_TX_DUTYCYCLE;
	
	s_config[config_count++]=Angle_change_threshold;
	
	s_config[config_count++]=Store_DUTYCYCLE;
	
	s_config[config_count++]=exti_open_status;
	
//	s_config[config_count++]=time_mode;
	
	EEPROM_program(EEPROM_USER_START_ADDR_CONFIG,s_config,config_count);//store config
	
	config_count=0;
}

void EEPROM_Read_Config(void)
{
	uint32_t start_address=0,r_config[6],r_key[21],a_key[16];
	
	start_address=EEPROM_USER_START_ADDR_KEY;
	/* read key*/
	for(int i=0;i<21;i++)
	{
	  r_key[i]=*(__IO uint32_t *)start_address;
		start_address+=4;
	}

	start_address=EEPROM_APN_START_ADDR_CONFIG;
	/* read key*/
	for(int i=0;i<16;i++)
	{
	  a_key[i]=*(__IO uint32_t *)start_address;
		start_address+=4;
	}
	
	start_address=EEPROM_USER_START_ADDR_CONFIG;
	for(int i=0;i<6;i++)
	{
	  r_config[i]=*(__IO uint32_t *)start_address;
		start_address+=4;
	}
	
	read_data(16,nb_config.Device_ID,r_key[2],r_key[3],r_key[4],r_key[5],0,0,0,0);
	read_data(16,nb_config.Product_ID,r_key[6],r_key[7],r_key[8],r_key[9],0,0,0,0);
	read_data(32,nb_config.AuthInfo,r_key[10],r_key[11],r_key[12],r_key[13],r_key[14],r_key[15],r_key[16],r_key[17]);
	
	nb_config.Device_ID_size=r_key[18]>>24&0xFF;
	nb_config.Product_ID_size=r_key[18]>>16&0xFF;
	nb_config.AuthInfo_size=r_key[18]>>8&0xFF;
	nb_config.userapn_size=r_key[18]&0xFF;
	
	nb_config.Server_IP[0]=r_key[19]>>24&0xFF;
	nb_config.Server_IP[1]=r_key[19]>>16&0xFF;
	nb_config.Server_IP[2]=r_key[19]>>8&0xFF;
	nb_config.Server_IP[3]=r_key[19]&0xFF;
	nb_config.Server_port=r_key[20];
	nb_config.usercops_size=r_key[20]>>24&0xFF;
	
	read_data(32,nb_config.userapn,a_key[0],a_key[1],a_key[2],a_key[3],a_key[4],a_key[5],a_key[6],a_key[7]);
	read_data(32,nb_config.usercops,a_key[8],a_key[9],a_key[10],a_key[11],a_key[12],a_key[13],a_key[14],a_key[15]);		
	
	password_get=r_config[0];
	APP_TX_DUTYCYCLE=r_config[1];
	Angle_change_threshold=r_config[2];
	Store_DUTYCYCLE=r_config[3];
	
	exti_open_status=r_config[4];
//	time_mode=r_config[5];
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

