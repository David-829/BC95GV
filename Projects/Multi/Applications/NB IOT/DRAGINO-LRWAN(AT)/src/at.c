/*******************************************************************************
 * @file    at.c
 * @author  MCD Application Team
 * @version V1.0
 * @date    04-Dec-2019
 * @brief   at command API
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
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "at.h"
#include "utilities.h"
#include "nb.h"

#include "vcom.h"
#include "tiny_sscanf.h"
#include "version.h"
#include "hw_msp.h"
#include "flash_eraseprogram.h"
#include "timeServer.h"

#include <stdarg.h>
#include "tiny_vsnprintf.h"
#include "tiny_sscanf.h"
#include "low_power_manager.h"
#include "gpio_exti.h"
#include "systime.h"
#include "hw_rtc.h"

/* External variables --------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/**
 * @brief Max size of the data that can be received
 */
#define MAX_RECEIVED_DATA 255

extern UART_HandleTypeDef UartHandle1;
extern UART_HandleTypeDef UartHandle2;
extern __IO uint8_t aRxBuffer_lpuart1[1];

extern uint32_t APP_TX_DUTYCYCLE;
extern uint8_t Angle_change_threshold;
extern uint32_t Store_DUTYCYCLE;

extern float roll_old,pitch_old;
extern float roll,pitch;
uint8_t parse_flag=0;
extern uint32_t password_get;
extern uint16_t WT31_run_time;

extern uint8_t exti_open_status;
extern int exti_de;
extern TimerEvent_t TxTimer;
static TimerEvent_t ATcommandsTimer;
static void OnTimerATcommandsEvent( void );

extern bool nb_reboot_status;

extern uint16_t batteryLevel_mV;

bool sleep_status;
char pstr[32]="\0";

//extern uint8_t time_mode;

//static uint8_t PtrValueFromDevice[32]  ;  /*to get back the device address in */
//                                          /*11:22:33:44 format before*/
//                                          /*to be translated into uint32_t type*/

//static uint8_t PtrTempValueFromDevice[16]  ;  /*to get back the device address in */
//                                          /*11:22:33;44:55:66:77 format before*/
//                                          /*to be translated into and array of */
//                                          /*8 uint8_t*/

//static uint8_t PtrTempValueFromDeviceKey[47]  ;  /* in relation with the response size*/

static ATE_RetCode_t ATE_RetCode[] = {
  {"OK",sizeof("OK"),AT_OK},
  {"AT_ERROR\r\n",sizeof(AT_ERROR),AT_ERROR},               /* AT_ERROR */
  {"AT_PARAM_ERROR\r\n",sizeof("AT_PARAM_ERROR\r\n"),AT_PARAM_ERROR},         /* AT_PARAM_ERROR */
  {"AT_BUSY_ERROR\r\n",sizeof("AT_BUSY_ERROR\r\n"),AT_BUSY_ERROR},          /* AT_BUSY_ERROR */
  {"AT_PARAM_OVERFLOW\r\n",sizeof("AT_PARAM_OVERFLOW\r\n"),AT_PARAM_OVERFLOW},      /* AT_PARAM_OVERFLOW */
	{"AT_PAYLOAD_SIZE_ERROR\r\n",sizeof("AT_PAYLOAD_SIZE_ERROR\r\n"),AT_PAYLOAD_SIZE_ERROR},
  {"AT_NO_NETWORK_JOINED\r\n",sizeof("AT_NO_NETWORK_JOINED\r\n"),AT_NO_NETWORK_JOINED},   /* AT_NO_NET_JOINED */
	{"AT_INVALID_MODE\r\n",sizeof("AT_INVALID_MODE\r\n"),AT_INVALID_MODE},
  {"AT_RX_ERROR\r\n",sizeof("AT_RX_ERROR\r\n"),AT_RX_ERROR},            /* AT_RX_ERROR */
  {"unknown error\r",sizeof("unknown error\r"),AT_END_ERROR}};

extern uint32_t APP_TX_DUTYCYCLE;
	
extern bool Attached;
	
extern uint32_t REJOIN_TX_DUTYCYCLE;

char LoRa_AT_Cmd_Buff[DATA_TX_MAX_BUFF_SIZE];    /* Buffer used for AT cmd transmission */

static uint16_t Offset = 0;   /*write position needed for send command*/  

static char response[DATA_RX_MAX_BUFF_SIZE];  /*has to be the largest of the response*/
                                              /*not only for return code but also for*/
                                              /*return value: exemple KEY*/
																							
/* Private macro -------------------------------------------------------------*/

static void print_d(int value);

//static void print_16_02x(uint8_t *pt);

//static void print_uint32_as_02x(uint32_t value);

//static void print_8_02x(uint8_t *pt);

ATEerror_t NB_SetNRB(char *Mode)
{
ATEerror_t Status;
   Attached=0;
	nb_reboot_status=1;
   Modem_AT_Cmd(AT_CTRL, AT_NRB, NULL );

  return(Status);
}

ATEerror_t NB_GetIMSI(char *Mode)
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_CTRL, AT_CIMI, Mode );

  return(Status);
}

ATEerror_t NB_GetCSQ(char *Mode)
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_CTRL, AT_CSQ, Mode );
	
  return(Status);
}

ATEerror_t NB_SetNSOCR(char *Mode)//create a socket
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_SET, AT_NSOCR, Mode );

  return(Status);
}

ATEerror_t NB_SetNSOCO(char *Mode)//connect to the server
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_SET, AT_NSOCO, Mode );

  return(Status);
}

ATEerror_t NB_SetNSOSD(char *Mode)//Send the messages,TCP only
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_SET, AT_NSOSD, Mode );

  return(Status);
}

ATEerror_t NB_SetNSOCL(char *Mode)////Close the socket
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_SET, AT_NSOCL, Mode );

  return(Status);
}

ATEerror_t NB_SetNSORF(char *Mode)////Read downlink message
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_SET, AT_NSORF, Mode );

  return(Status);
}


ATEerror_t NB_apn_set(char *Mode)
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_SET, AT_NBAPN, Mode );

  return(Status);
}

ATEerror_t NB_cops_set(char *Mode)
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_SET, AT_NBCOPS, Mode );

  return(Status);
}

ATEerror_t NB_GetCGATT(char *Mode)////Query whether the network has been activated
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_GET, AT_CGATT, Mode );

  return(Status);
}

ATEerror_t NB_GetCCLK(char *Mode)////Return Current Date and Time from network
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_GET, AT_CCLK, Mode );

  return(Status);
}

ATEerror_t NB_GetCFUN(char *Mode)//
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_GET, AT_CFUN, Mode );

  return(Status);
}

ATEerror_t NB_SetCFUN(char *Mode)//
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_SET, AT_CFUN, Mode );

  return(Status);
}

ATEerror_t NB_SetNBAND(char *Mode)//
{
ATEerror_t Status;

  Status = Modem_AT_Cmd(AT_SET, AT_NBAND, Mode );

  return(Status);
}


/******************************************************************************
  * @brief This function sends an AT cmd to the slave device
  * @param len: length of the AT cmd to be sent
  * @retval HAL return code
******************************************************************************/
HAL_StatusTypeDef at_cmd_send(uint16_t len)
{
  HAL_StatusTypeDef RetCode;
	BACKUP_PRIMASK();
	
	DISABLE_IRQ( );
  /*transmit the command from master to slave*/
  RetCode = HAL_UART_Transmit(&UartHandle1, (uint8_t*)LoRa_AT_Cmd_Buff, len, 0xFFFF);
	RESTORE_PRIMASK();
  return ( RetCode);  
}

/******************************************************************************
 * @brief  Handle the AT cmd following their Groupp type
 * @param  at_group AT group [control, set , get)
 *         Cmd AT command
 *         pdata pointer to the IN/OUT buffer
 * @retval module status
 *****************************************************************************/
ATEerror_t  Modem_AT_Cmd(ATGroup_t at_group, ATCmd_t Cmd, void *pdata )

{
ATEerror_t Status = AT_END_ERROR;
HAL_StatusTypeDef HAL_Status;
uint16_t Len;  

  /*reset At_cmd buffer for each transmission*/
  memset(LoRa_AT_Cmd_Buff, 0x00, sizeof LoRa_AT_Cmd_Buff); 

  switch (at_group)
  {
  case AT_CTRL:
  {
    Len = at_cmd_format( Cmd, NULL, CTRL_MARKER); 
    HAL_Status = at_cmd_send(Len);
    if(HAL_Status != HAL_OK)
    {  
        return (AT_UART_LINK_ERROR); /*problem on UART transmission*/
    }    
    if((Cmd != AT) && (Cmd != AT_NRB))
    {
        Status = at_cmd_receive(pdata);   
    }
    else if(Cmd==AT)
        Status = at_cmd_receive(NULL);
	
    break;
  }  
  case AT_SET:
  {
      Len = at_cmd_format(Cmd, pdata, SET_MARKER); 
      HAL_Status = at_cmd_send(Len);
      if(HAL_Status != HAL_OK)
        return (AT_UART_LINK_ERROR); /*problem on UART transmission*/

			if(Cmd==AT_NSOCR || Cmd==AT_NSOSD || Cmd==AT_NSORF|| Cmd==AT_NBAPN|| Cmd==AT_NBCOPS)
			{
        Status = at_cmd_receive(pdata);
			}
			else
				Status = at_cmd_receive(NULL);

    break;
  }  
  case AT_GET:
  {
      Len = at_cmd_format(Cmd, pdata, GET_MARKER);       
      HAL_Status = at_cmd_send(Len);
      if(HAL_Status != HAL_OK)
        return (AT_UART_LINK_ERROR); /*problem on UART transmission*/      
      Status = at_cmd_receive(pdata);
    break;
  }  
	
	  default:  
    
    break;
    
  } /*end switch(at_group)*/
  return Status;
}

/******************************************************************************
  * @brief This function receives response from the slave device
  * @param pdata: pointeur to the value returned by the slave
  * @retval return code coming from slave
******************************************************************************/ 
ATEerror_t at_cmd_receive(void *pdata)
{
uint8_t  ResponseComplete = 0;
uint8_t i = 0;

ATEerror_t RetCode=AT_ERROR;
uint8_t NoReturnCode =1;   /*to discriminate the Get return code from return value*/
uint32_t timeout=0;

  /*cleanup the response buffer*/
  memset(response, 0x00, 254); 
//  LPM_SetStopMode(LPM_UART_RX_Id , LPM_Disable );
	
	HAL_UART_Receive_IT(&UartHandle1, (uint8_t *)aRxBuffer_lpuart1,1);

  while (!ResponseComplete)
  {    
			timeout++;
			
			if(timeout>15000000)
			{
				response[i] = '\0';
				timeout=0;
				RetCode=AT_ERROR;
//				PPRINTF("receive NB message timeout\r");
			  break;
			}
			
      if (HW_UART_Modem_IsNewCharReceived_Lpuart1() == SET)   
			{
		  IsNewCharReceived_Lpuart1_Reset();
      /*process the response*/    
      response[i] = HW_UART_Modem_GetNewChar_Lpuart1();
      
#if 0 /* echo On    */
  PPRINTF("%c", response[i]);
#endif
		
      /*wait up to carriage return OR the line feed marker*/
       if ((response[i] =='\r')||(response[i] == '\n'))
       {
				 response[i] = '\0';
				 if(i!=0)
				 {
						if(pdata == NULL) /*return code following a SET cmd or simple AT cmd*/
						{ 
							if (i>1)  /*return code following a SET cmd or simple AT cmd- we skip the first <cr><ln>*/
							{
								i= 0;
								ResponseComplete = 1;
								RetCode = at_cmd_responseAnalysing(&response[0]);
								break;
							}  
						}
						else    /* returned value following a GET cmd */
						{
							if (i!=0 && NoReturnCode)
							{						
								strcpy(pdata,response);					
//								PPRINTF("rev=%s\r",pdata);
							
								if(strncmp(response,"ERROR",5)==0)
								{
									RetCode=AT_ERROR;
									ResponseComplete = 1;
								}
								
								if(strncmp(response,"OK",2)==0)
								{
									RetCode=AT_OK;
									ResponseComplete = 1;
								}
								
								memset(response, 0x00, 16);
								i= 0;             /*to compensate the next index iteration and restart in [0]*/
								NoReturnCode = 0;  /*return code for the Get cmd*/
							}
							else
							{
								if (i!=0)
								{ 
									/*second statement to get back the return code*/
									i= 0;
									ResponseComplete = 1;   /*when value + return code have been trapped*/
									RetCode = at_cmd_responseAnalysing(&response[0]);
									memset(response, 0x00, 16);
									break;        
								}   
							}
						}
					}						
			 }   
			 else	if (i ==  (DATA_RX_MAX_BUFF_SIZE-1)) /* frame overflow */           
			 {  
				 i = 0; 
				 return (AT_PARAM_OVERFLOW);
			 } 
			 else
				 i++;				 
		 }
  } 
      return ( RetCode);                            /*version of HAL .. there was not Rx field state*/
}

/******************************************************************************
  * @brief This function does analysis of the response received by the device
  * @param response: pointer to the received response
  * @retval ATEerror_t error type 
******************************************************************************/
ATEerror_t at_cmd_responseAnalysing(const char *ReturnResp)
{
ATEerror_t status;
int i;

    status = AT_END_ERROR;

    for (i = 0; i < AT_END_ERROR; i++)
    {   
      if (strncmp(ReturnResp, ATE_RetCode[i].RetCodeStr, (ATE_RetCode[i].SizeRetCodeStr-1)) == 0)
      {
        /* command has been found found*/
        status = ATE_RetCode[i].RetCode;
        return (status);
      }          
    }
      return (status);
}

/******************************************************************************
 * @brief  format the cmd in order to be send
 * @param  Cmd AT command
 *         ptr generic pointer to the IN/OUT buffer
 *         Marker to discriminate the Set from the Get
 * @retval length of the formated frame to be send
 *****************************************************************************/
uint16_t at_cmd_format(ATCmd_t Cmd, void *ptr, Marker_t Marker)
{
uint16_t len;      /*length of the formated command*/

uint8_t *PtrValue; /*for IN/OUT buffer*/ 
        
  switch (Cmd){
  case AT: 
  case AT_NRB:		
	    /*supported*/
  { 
    /*Format = FORMAT_VOID_PARAM;*/
    len = AT_VPRINTF("%s%s%s",AT_HEADER,CmdTab[Cmd],AT_TAIL);  
    break;
  }
  
  case AT_CSQ:	
	case AT_CIMI:
	{  
    len = AT_VPRINTF("%s%s%s%s",AT_HEADER,CmdTab[Cmd],AT_SEPARATOR,AT_TAIL);         
    break; 
	}
	
	case AT_NSOCR:
  case AT_NSOCO:	
  case AT_NSOSD:
  case AT_NSOCL:
  case AT_NSORF:
  case AT_NBAPN:	
  case AT_NBCOPS:	
  case AT_CGATT:
  case AT_CCLK:
  case AT_CFUN:	
  case AT_NBAND:		
  { 
	  if(Marker == SET_MARKER)
    {
		  PtrValue=ptr;
      len = AT_VPRINTF("%s%s%s%s%s",AT_HEADER,CmdTab[Cmd],AT_SET_MARKER,PtrValue,AT_TAIL); 
		}
    else
		{
			len = AT_VPRINTF("%s%s%s%s",AT_HEADER,CmdTab[Cmd],AT_GET_MARKER,AT_TAIL);
		}			
    break;
  }
   default:
		 PRINTF("format not yet supported\r\n");
     break ;	
 }
	
   return len;
}

/******************************************************************************
  * @brief format the AT frame to be sent to the modem (slave)
  * @param pointer to the format string
  * @retval len of the string to be sent
******************************************************************************/
uint16_t at_cmd_vprintf(const char *format, ...)
{
va_list args;
uint16_t len;
   
  va_start(args, format);
  
  len = tiny_vsnprintf_like(LoRa_AT_Cmd_Buff+Offset, sizeof(LoRa_AT_Cmd_Buff)-Offset, format, args);
  
  va_end(args);
  
  return len;
}

ATEerror_t at_return_ok(const char *param)
{
  return AT_OK;
}

ATEerror_t at_return_error(const char *param)
{
  return AT_ERROR;
}

ATEerror_t at_reset(const char *param)
{
  NVIC_SystemReset();
  return AT_OK;
}

ATEerror_t at_Device_ID_get(const char *param)
{
  nb_config_Device_ID_get();
  return AT_OK;
}

ATEerror_t at_Device_ID_set(const char *param)
{
	uint8_t buffer[16],datasize;
	str_to_hexstr(param,pstr);
	
	datasize=stringHexToByteArray(pstr, buffer, 16);
	
	if(datasize==0)
	{
		return AT_PARAM_ERROR;
	}
	else 
		nb_config_Device_ID_set(buffer,datasize);
	
  return AT_OK;
}

ATEerror_t at_Product_ID_get(const char *param)
{
  nb_config_Product_ID_get();
  return AT_OK;
}

ATEerror_t at_Product_ID_set(const char *param)
{
	uint8_t buffer[16],datasize;
	str_to_hexstr(param,pstr);
	
	datasize=stringHexToByteArray(pstr, buffer, 16);
	
	if(datasize==0)
	{
		return AT_PARAM_ERROR;
	}
	else 
		nb_config_Product_ID_set(buffer,datasize);
	
  return AT_OK;
}

ATEerror_t at_AuthInfo_get(const char *param)
{
  nb_config_AuthInfo_get();
  return AT_OK;
}

ATEerror_t at_AuthInfo_set(const char *param)
{
	uint8_t buffer[32],datasize;
	str_to_hexstr(param,pstr);
	
	datasize=stringHexToByteArray(pstr, buffer, 32);
	
	if(datasize==0)
	{
		return AT_PARAM_ERROR;
	}
	else 
		nb_config_AuthInfo_set(buffer,datasize);
	
  return AT_OK;
}

ATEerror_t at_Server_IP_get(const char *param)
{
  nb_config_Server_IP_get();
  return AT_OK;
}

ATEerror_t at_Server_IP_set(const char *param)
{	
	uint8_t a1,a2,a3,a4,buffer[4];
	uint16_t port;
	
	if (tiny_sscanf(param, "%lu.%lu.%lu.%lu,%lu",
                  &a1, &a2, &a3, &a4,&port) != 5)
  {
    return AT_PARAM_ERROR;
  }	

	buffer[0]=a1;
	buffer[1]=a2;
	buffer[2]=a3;
	buffer[3]=a4;	
	
  nb_config_Server_IP_set(buffer,port);
	return AT_OK;
}

ATEerror_t at_userapn_get(const char *param)
{
  nb_config_userapn_get();
  return AT_OK;
}

ATEerror_t at_userapn_set(const char *param)
{
	uint8_t buffer[32],datasize;
	str_to_hexstr(param,pstr);
	
	datasize=stringHexToByteArray(pstr, buffer, 32);
	
	if(datasize==0)
	{
		return AT_PARAM_ERROR;
	}
	else 
		nb_config_userapn_set(buffer,datasize);
	
  return AT_OK;
}

ATEerror_t at_usercops_get(const char *param)
{
  nb_config_usercops_get();
  return AT_OK;
}

ATEerror_t at_usercops_set(const char *param)
{
	uint8_t buffer[32],datasize;
	str_to_hexstr(param,pstr);
	
	datasize=stringHexToByteArray(pstr, buffer, 32);
	
	if(datasize==0)
	{
		return AT_PARAM_ERROR;
	}
	else 
		nb_config_usercops_set(buffer,datasize);
	
  return AT_OK;
}



ATEerror_t at_version_get(const char *param)
{
  AT_PRINTF(AT_VERSION_STRING" ");
	
  return AT_OK;
}

ATEerror_t at_FDR(const char *param)
{
	EEPROM_erase_one_address(DATA_EEPROM_BASE);
	EEPROM_erase_nb_config();
	AT_PRINTF("OK\n\r");
	
	NVIC_SystemReset();
  return AT_OK;
}

ATEerror_t at_DATE_set(const char *param)
{
	uint8_t year,month,day,hour,min,second;
	uint32_t timestamp;
	SysTime_t sysTime = { 0 };
	
  if (tiny_sscanf(param, "%d %d %d %d %d %d",
                  &year, &month, &day, &hour,
                  &min, &second) != 6)
  {
    return AT_PARAM_ERROR;
  }
	
	struct tm localtime;
	localtime.tm_year=year+100;
	localtime.tm_mon=month-1;
	localtime.tm_mday=day;
	localtime.tm_hour=hour;
	localtime.tm_min=min;
	localtime.tm_sec=second;
	timestamp=SysTimeMkTime(&localtime);
	
	if(timestamp>1611878400)//20210129 00:00:00
	{
		sysTime.Seconds=timestamp;
		SysTimeSet( sysTime );	
	}
	else
	{
		PRINTF("value needs to be greater than 20210129 00:00:00\n\r");
		return AT_PARAM_ERROR;
	}
	
	return AT_OK;
}

ATEerror_t at_DATE_get(const char *param)
{
	struct tm localtime;
	SysTime_t sysTimeCurrent = { 0 };
	
	sysTimeCurrent=SysTimeGet();	
	SysTimeLocalTime( sysTimeCurrent.Seconds, &localtime );
	
	AT_PRINTF("%d/%d/%d %02d:%02d:%02d\r\n",localtime.tm_year-100,localtime.tm_mon,localtime.tm_mday,localtime.tm_hour,localtime.tm_min,localtime.tm_sec);
	
	return AT_OK;
}

ATEerror_t at_sleep(const char *param)
{
	GPIO_EXTI_IoDeInit();
	
	sleep_status=1;
	
	PRINTF("SLEEP\n\r");
  return AT_OK;
}

ATEerror_t at_TDC_set(const char *param)
{ 
	uint32_t dutycycle;
	
	dutycycle=APP_TX_DUTYCYCLE;
	
	if (tiny_sscanf(param, "%lu", &APP_TX_DUTYCYCLE) != 1)
  {
    return AT_PARAM_ERROR;
  }
	
	if(APP_TX_DUTYCYCLE<180000)
	{
		APP_TX_DUTYCYCLE=dutycycle;
		PPRINTF("value must be high than or equal to 3min");
		return AT_PARAM_ERROR;
	}
	
	if(APP_TX_DUTYCYCLE%Store_DUTYCYCLE!=0)
	{
		APP_TX_DUTYCYCLE=dutycycle;
		PPRINTF("TDC setting error,STDC is %d ms now\r",Store_DUTYCYCLE);
	}
	
	return AT_OK;
}
ATEerror_t at_TDC_get(const char *param)
{ 
	print_d(APP_TX_DUTYCYCLE);
	return AT_OK;
}

ATEerror_t at_ATDISABLE(const char *param)
{ 
	parse_flag=0;
	
	return AT_OK;
}

ATEerror_t at_PASSWORD_set(const char *param)
{
	if (tiny_sscanf(param, "%lu", &password_get) != 1)
  {
		return AT_PARAM_ERROR;
	}
	
	return AT_OK;
}

ATEerror_t at_PASSWORD_get(const char *param)
{
	EEPROM_Read_Config();
	print_d(password_get);
	
	return AT_OK;
}

void at_PASSWORD_comp(const char *param)
{
	uint32_t password;
	
	EEPROM_Read_Config();
	
	if (tiny_sscanf(param, "%lu", &password) != 1)
  {
	}
	
	if(password==password_get)
	{
		parse_flag=1;
		
	  TimerInit( &ATcommandsTimer, OnTimerATcommandsEvent );
    TimerSetValue(  &ATcommandsTimer, 300000);//timeout=5 min
    TimerStart( &ATcommandsTimer );
		
		PRINTF("Correct Password\n\r");
	}
	else
		PRINTF("Incorrect Password\n\r");
}

void OnTimerATcommandsEvent(void)
{
	TimerStop( &ATcommandsTimer );
	parse_flag=0;
}

ATEerror_t at_STDC_set(const char *param)
{ 
	uint32_t dutycycle;
	
	dutycycle=Store_DUTYCYCLE;
	if (tiny_sscanf(param, "%lu", &Store_DUTYCYCLE) != 1)
  {
    return AT_PARAM_ERROR;
  }
	
	if(Store_DUTYCYCLE<180000)
	{
		Store_DUTYCYCLE=dutycycle;
		PPRINTF("value must be high than or equal to 3min");
		return AT_PARAM_ERROR;
	}
	
	if(APP_TX_DUTYCYCLE%Store_DUTYCYCLE!=0)
	{
		Store_DUTYCYCLE=dutycycle;
		PPRINTF("STDC setting error,TDC is %d ms now\r",APP_TX_DUTYCYCLE);
	}
	
	return AT_OK;
}
ATEerror_t at_STDC_get(const char *param)
{ 
	print_d(Store_DUTYCYCLE);
	return AT_OK;
}

ATEerror_t at_CTANGLE_set(const char *param)
{ 
	uint8_t angle;
	
	if (tiny_sscanf(param, "%d", &angle) != 1)
  {
		return AT_PARAM_ERROR;
	}
	Angle_change_threshold=angle;
	return AT_OK;
}
ATEerror_t at_CTANGLE_get(const char *param)
{ 
	print_d(Angle_change_threshold);
	return AT_OK;
}

ATEerror_t at_ICANGLE_get(const char *param)
{ 
	PPRINTF("Roll:%0.2f Pitch:%0.2f\n\r",roll_old,pitch_old);
	return AT_OK;
}

ATEerror_t at_CICANGLE(const char *param)
{ 
	short roll2,pitch2;
	uint32_t internal_angle;
	
	roll_old=roll;
	pitch_old=pitch;
	
	roll2=(int)(roll*100);pitch2=(int)(pitch*100);
	internal_angle=roll2<<16|(pitch2&0xffff);
	
	EEPROM_program(0x80800D4,&internal_angle,1);
	roll_old=roll;pitch_old=pitch;
	
	return AT_OK;
}

ATEerror_t at_EXTI_set(const char *param)
{ 
  switch (param[0])
  {
    case '0':
		{
      GPIO_EXTI_IoDeInit();
		  exti_open_status=0;
			exti_de=1;
      break;
		}
    case '1':
		{
      GPIO_ENABLE_IRQ();
		  exti_open_status=1;
			exti_de=0;
      break;
		}
    default:
      return AT_PARAM_ERROR;
  }

  return AT_OK;
}

ATEerror_t at_EXTI_get(const char *param)
{ 
	PPRINTF("%d\n\r",exti_open_status);
	return AT_OK;
}

ATEerror_t at_ITYP_set(const char *param)
{
	switch (param[0])
  {
    case '0':
      jy61_set_install_type(0);
      break;
    case '1':
      jy61_set_install_type(1);
      break;
    default:
      return AT_PARAM_ERROR;
  }
	
	return AT_OK;
}

ATEerror_t at_WTRT(const char *param)
{ 
		PPRINTF("WT module run\r");
		
		TimerStop(&TxTimer);
		
		__HAL_GPIO_EXTI_CLEAR_IT(GPIO_EXTI_PIN);
		HAL_NVIC_DisableIRQ(EXTI2_3_IRQn);
		
		wt_wake_up_run_time_through_AT();		
	
  return AT_OK;
}

uint8_t downlink_control_WTRT(void)
{
		PPRINTF("WT module run\r");
			
		TimerStop(&TxTimer);
		
		__HAL_GPIO_EXTI_CLEAR_IT(GPIO_EXTI_PIN);
		HAL_NVIC_DisableIRQ(EXTI2_3_IRQn);
		
		wt_wake_up_run_time_through_AT();		
		
		return 1;
}

ATEerror_t at_BAT_get(const char *param)
{ 
	uint16_t bat,ad_code;
	
	HW_GetBatteryLevel( );
	
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_0,GPIO_PIN_RESET);
	ad_code=HW_AdcReadChannel( ADC_READ_CHANNEL );
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_0,GPIO_PIN_SET);

	bat=ad_code*batteryLevel_mV*2/4095;
	
	PPRINTF("BAT voltage=%dmV\n\r",bat);
	return AT_OK;
}

void module_run_timeout(void)
{
		if(sleep_status==0)
		{		
		  TimerStart(&TxTimer);
	  }
		
		PPRINTF("WT module run timeout\r");
		
		if(exti_open_status==1)
		{
			GPIO_ENABLE_IRQ();
		}
}

//ATEerror_t at_TMODE_set(const char *param)
//{ 
//	uint8_t mode;
//	
//  if (tiny_sscanf(param, "%lu", &mode) != 1)
//  {
//    return AT_PARAM_ERROR;
//  }

//	if(mode<5)
//	{
//	  time_mode=mode;
//	}
//	else
//		return AT_PARAM_ERROR;
	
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
						
//  return AT_OK;
//}

//ATEerror_t at_TMODE_get(const char *param)
//{ 
//	PPRINTF("%d\n\r",time_mode);
//	return AT_OK;
//}

ATEerror_t at_TCUSTOMIZE_set(const char *param)
{ 
	uint32_t dutycycle_stdc,dutycycle_tdc;
	
	if (tiny_sscanf(param, "%lu,%lu", &dutycycle_stdc,&dutycycle_tdc) != 2)
  {
    return AT_PARAM_ERROR;
  }
	
	if(dutycycle_stdc<180000||dutycycle_tdc<180000)
	{		
		PPRINTF("value must be high than or equal to 3min\r\n");
		return AT_PARAM_ERROR;
	}
	
	if(dutycycle_tdc%dutycycle_stdc!=0)
	{
		PPRINTF("Parameters need to be set to integer multiples\r\n");
		return AT_PARAM_ERROR;
	}
	else
	{
		Store_DUTYCYCLE=dutycycle_stdc;
		APP_TX_DUTYCYCLE=dutycycle_tdc;
	}
	
	return AT_OK;
}
ATEerror_t at_TCUSTOMIZE_get(const char *param)
{ 
	PPRINTF("%d,%d\r\n",Store_DUTYCYCLE,APP_TX_DUTYCYCLE);
	return AT_OK;
}

ATEerror_t at_SIMLOCK_get(const char *param)
{
	uint32_t config[4];
	uint8_t sim_id[15];
	
	config[0]=*(__IO uint32_t *)EEPROM_USER_START_ADDR_SIM;
	config[1]=*(__IO uint32_t *)(EEPROM_USER_START_ADDR_SIM+4);
	config[2]=*(__IO uint32_t *)(EEPROM_USER_START_ADDR_SIM+8);
	config[3]=*(__IO uint32_t *)(EEPROM_USER_START_ADDR_SIM+12);
	
	sim_id[0]=config[0]>>24 & 0xFF;
	sim_id[1]=config[0]>>16 & 0xFF;
	sim_id[2]=config[0]>>8 & 0xFF;
	sim_id[3]=config[0] & 0xFF;
	
	sim_id[4]=config[1]>>24 & 0xFF;
	sim_id[5]=config[1]>>16 & 0xFF;
	sim_id[6]=config[1]>>8 & 0xFF;
	sim_id[7]=config[1] & 0xFF;
	
	sim_id[8]=config[2]>>24 & 0xFF;
	sim_id[9]=config[2]>>16 & 0xFF;
	sim_id[10]=config[2]>>8 & 0xFF;
	sim_id[11]=config[2] & 0xFF;	
	
	sim_id[12]=config[3]>>24 & 0xFF;
	sim_id[13]=config[3]>>16 & 0xFF;
	sim_id[14]=config[3]>>8 & 0xFF;	
	
	for(int i=0;i<15;i++)
	AT_PRINTF("%c",sim_id[i]);
	
	AT_PRINTF("\r\n");
	
	return AT_OK;
}

ATEerror_t at_SIMLOCK_set(const char *param)
{
	char ostr[200]="\0";
	uint8_t buff[15];
	uint32_t config[4];
	
	if (param[0]!='1')
  {
    return AT_PARAM_ERROR;
  }
	
	if(NB_GetIMSI(ostr)==AT_OK)
	{
		str_to_hexstr(ostr,pstr);
		
		stringHexToByteArray(pstr, buff, 15);
		
		config[0]=buff[0]<<24 | buff[1]<<16 | buff[2]<<8 | buff[3];
		config[1]=buff[4]<<24 | buff[5]<<16 | buff[6]<<8 | buff[7];
		config[2]=buff[8]<<24 | buff[9]<<16 | buff[10]<<8 | buff[11];
		config[3]=buff[12]<<24 | buff[13]<<16 | buff[14]<<8 ;
		
		EEPROM_program(EEPROM_USER_START_ADDR_SIM,config,4);//store key
		
		return AT_OK;
	}
	else
		return AT_ERROR;
}

static void print_d(int value)
{
  AT_PRINTF("%d\r\n", value);
}
