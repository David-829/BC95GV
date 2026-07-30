/*******************************************************************************
 * @file    at.h
 * @author  MCD Application Team
 * @version V1.0
 * @date    04-Dec-2019
 * @brief   Header for driver at.c module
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
#ifndef __AT_H__
#define __AT_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "hw_conf.h"
	
#define AT_VPRINTF(...)    at_cmd_vprintf(__VA_ARGS__)
uint16_t at_cmd_vprintf(const char *format, ...);
/* Exported types ------------------------------------------------------------*/
/*
 * AT Command Id errors. Note that they are in sync with ATError_description static array
 * in command.c
 */
typedef enum eATEerror
{
  AT_OK = 0,
  AT_ERROR,
  AT_PARAM_ERROR,
  AT_BUSY_ERROR,
  AT_PARAM_OVERFLOW,
	AT_PAYLOAD_SIZE_ERROR,
  AT_NO_NETWORK_JOINED,
	AT_INVALID_MODE,
  AT_RX_ERROR,
  AT_MAX,
	AT_END_ERROR,
	AT_ERROR_UNKNOW_COMMAND,
	AT_UART_LINK_ERROR,
} ATEerror_t;

/*type definition for return code analysis*/
typedef  char* ATEerrorStr_t;

typedef struct RetCode_s{
  ATEerrorStr_t RetCodeStr;
  int SizeRetCodeStr;
  ATEerror_t RetCode;
} ATE_RetCode_t;

/* Exported constants --------------------------------------------------------*/
/* External variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* AT printf */
#define AT_PRINTF     PRINTF
#define AT_VSSCANF(...)    tiny_sscanf(__VA_ARGS__)

/* AT Command strings. Commands start with AT */
#define ATZ           "Z"
#define AT_TDC        "+TDC"
#define AT_STDC       "+STDC"
#define AT_FDR        "+FDR"
#define AT_DEVID      "+DEVID"
#define AT_PROID      "+PROID"
#define AT_AUTHINFO   "+AUTHINFO"
#define AT_APN	 "+APN"
#define AT_QCOPS	 "+QCOPS"
#define AT_DISAT      "+DISAT"
#define AT_PWORD      "+PWORD"
#define AT_VER        "+VER"
#define AT_SERIP      "+SERIP"
#define AT_DATE       "+DATE"
#define AT_SLEEP      "+SLEEP"
#define AT_CTANGLE    "+CTANGLE"
#define AT_ICANGLE    "+ICANGLE"
#define AT_CICANGLE   "+CICANGLE"
#define AT_EXTI       "+EXTI"
#define AT_CFG        "+CFG"
#define AT_ITYP       "+ITYP"
#define AT_WTRT       "+WTRT"
#define AT_BAT        "+BAT"
//#define AT_TMODE      "+TMODE"
#define AT_TCUSTOMIZE "+TCUSTOMIZE"
#define AT_SIMLOCK    "+SIMLOCK"

#define DATA_RX_MAX_BUFF_SIZE    254       /*Max size of the received buffer*/
                                          /*to optimize we can match with device key sizeof*/
 
#define DATA_TX_MAX_BUFF_SIZE    350       /*Max size of the transmit buffer*/

typedef enum ATGroup
{
  AT_CTRL = 0,
  AT_SET,
  AT_GET,
} ATGroup_t;

typedef enum Marker_s
{
  CTRL_MARKER = 0,
  SET_MARKER,
  GET_MARKER,
} Marker_t;

typedef enum ATCmd
{
 AT,                 /* OK*/
 AT_NBNAD,
 AT_CIMI,
 AT_CSQ,
 AT_CGATT,
 AT_CEREG,
 AT_NSOCR,
 AT_NSOCO,
 AT_NSOSD,
 AT_NSOST,
 AT_NSORF,
	AT_NBAPN,		
	AT_NBCOPS,   //Subscribe to MQTT topics 	
 AT_NRB,
 AT_NSOCL,
 AT_CCLK,
 AT_CFUN,
 AT_NBAND,
 AT_END_AT
} ATCmd_t;

#define AT_HEADER       "AT"
#define AT_SET_MARKER   "="
#define AT_GET_MARKER   "?"
#define AT_NULL_MARKER  ""
#define AT_COLON        ":" 
#define AT_COMMA        ","
#define AT_TAIL         "\r\n"
#define AT_SEPARATOR    "" 
#define AT_FRAME_KEY  "%hhx,%hhx,%hhx,%hhx,%hhx,%hhx,%hhx,%hhx,%hhx,%hhx,%hhx,%hhx,%hhx,%hhx,%hhx,%hhx"
#define AT_FRAME_KEY_OFFSET  2

static char *CmdTab[] = { 
  "",
  "+NBNAD",
  "+CIMI",
  "+CSQ",
  "+CGATT",
  "+CEREG",
  "+NSOCR",
  "+NSOCO",
  "+NSOSD",
  "+NSOST",
  "+NSORF",
	"+CGDCONT",  
	"+COPS", 		
	"+NRB",
	"+NSOCL",
	"+CCLK",
	"+CFUN"
};

/* Exported functions ------------------------------------------------------- */

uint16_t at_cmd_format(ATCmd_t Cmd, void *ptr, Marker_t Marker);

ATEerror_t  Modem_AT_Cmd(ATGroup_t at_group, ATCmd_t Cmd, void *pdata );
	
HAL_StatusTypeDef at_cmd_send(uint16_t len);

ATEerror_t at_cmd_receive(void *pdata);
	
ATEerror_t at_cmd_responseAnalysing(const char *ReturnResp);
/**
 * @brief  Store the received data
 * @param  Application port
 * @param  Buffer of the received data
 * @param  Size of the received data
 * @retval None
 */
void set_at_receive(uint8_t AppPort, uint8_t* Buff, uint8_t BuffSize);

/**
 * @brief  Return AT_OK in all cases
 * @param  Param string of the AT command - unused
 * @retval AT_OK
 */
ATEerror_t at_return_ok(const char *param);

/**
 * @brief  Return AT_ERROR in all cases
 * @param  Param string of the AT command - unused
 * @retval AT_ERROR
 */
ATEerror_t at_return_error(const char *param);

/**
 * @brief  Trig a reset of the MCU
 * @param  Param string of the AT command - unused
 * @retval AT_OK
 */
ATEerror_t at_reset(const char *param);

ATEerror_t at_Device_ID_get(const char *param);

ATEerror_t at_Device_ID_set(const char *param);

ATEerror_t at_Product_ID_get(const char *param);

ATEerror_t at_Product_ID_set(const char *param);

ATEerror_t at_AuthInfo_get(const char *param);

ATEerror_t at_AuthInfo_set(const char *param);

ATEerror_t at_Server_IP_get(const char *param);

ATEerror_t at_Server_IP_set(const char *param);
ATEerror_t at_userapn_get(const char *param);
ATEerror_t at_userapn_set(const char *param);



ATEerror_t at_usercops_get(const char *param);
ATEerror_t at_usercops_set(const char *param);
/**
 * @brief  Flash erase
 * @param  Param string of the AT command - unused
 * @retval AT_OK
 */
ATEerror_t at_FDR(const char *param);

/**
 * @brief  Print the version of the AT_Slave FW
 * @param  String parameter
 * @retval AT_OK
 */
ATEerror_t at_version_get(const char *param);

/**
 * @brief  Flash erase
 * @param  Param string of the AT command - unused
 * @retval AT_OK
 */
ATEerror_t at_FDR(const char *param);

/**
 * @brief  
 * @param  String parameter
 * @retval AT_OK
 */
ATEerror_t at_TDC_get(const char *param);

/**
 * @brief  
 * @param  String parameter
 * @retval AT_OK
 */
ATEerror_t at_RJTDC_set(const char *param);

/**
 * @brief  
 * @param  String parameter
 * @retval AT_OK
 */
ATEerror_t at_RJTDC_get(const char *param);

/**
 * @brief  
 * @param  String parameter
 * @retval AT_OK
 */
ATEerror_t at_TDC_set(const char *param);

ATEerror_t at_DATE_get(const char *param);

ATEerror_t at_DATE_set(const char *param);

ATEerror_t at_CTANGLE_set(const char *param);
	
ATEerror_t at_CTANGLE_get(const char *param);
	
ATEerror_t at_ICANGLE_get(const char *param);

ATEerror_t at_CICANGLE(const char *param);

ATEerror_t at_STDC_get(const char *param);

ATEerror_t at_STDC_set(const char *param);

ATEerror_t at_EXTI_set(const char *param);
	
ATEerror_t at_EXTI_get(const char *param);

void at_PASSWORD_comp(const char *param);

ATEerror_t at_PASSWORD_set(const char *param);

ATEerror_t at_PASSWORD_get(const char *param);
	
ATEerror_t at_ATDISABLE(const char *param);

ATEerror_t at_ITYP_set(const char *param);

ATEerror_t at_WTRT(const char *param);

ATEerror_t at_BAT_get(const char *param);
	
ATEerror_t at_sleep(const char *param);

void module_run_timeout(void);

uint8_t downlink_control_WTRT(void);

ATEerror_t NB_SetNRB(char *Mode);

ATEerror_t NB_GetIMSI(char *Mode);

ATEerror_t NB_GetCSQ(char *Mode);

ATEerror_t NB_SetNSOCR(char *Mode);

ATEerror_t NB_SetNSOCO(char *Mode);

ATEerror_t NB_SetNSOSD(char *Mode);

ATEerror_t NB_SetNSOCL(char *Mode);

ATEerror_t NB_SetNSORF(char *Mode);////Read downlink message
ATEerror_t NB_apn_set(char *Mode);

ATEerror_t NB_cops_set(char *Mode);////Read downlink message

ATEerror_t NB_GetCGATT(char *Mode);

ATEerror_t NB_GetCCLK(char *Mode);

ATEerror_t NB_GetCFUN(char *Mode);

ATEerror_t NB_SetCFUN(char *Mode);

ATEerror_t NB_SetNBAND(char *Mode);

//ATEerror_t at_TMODE_get(const char *param);

//ATEerror_t at_TMODE_set(const char *param);

ATEerror_t at_TCUSTOMIZE_get(const char *param);

ATEerror_t at_TCUSTOMIZE_set(const char *param);

ATEerror_t at_SIMLOCK_get(const char *param);

ATEerror_t at_SIMLOCK_set(const char *param);
#ifdef __cplusplus
}
#endif

#endif /* __AT_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
