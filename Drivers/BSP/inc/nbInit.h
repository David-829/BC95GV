/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __NB_INIT_H__
#define __NB_INIT_H__

typedef enum
{
	fail = 0,
	success ,
	no_status
}NBState;

#include "common.h"

#ifdef __cplusplus
 extern "C" {
#endif
/* Includes ------------------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/
/* External variables --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */ 
/**
 * @brief  initialises the 
 *
 * @note
 * @retval None
 */
#define NEWLINE   	"\n"  										  /* Line break */

#define AT  				"AT"                     		/* state */
#define ATE  				"ATE"                     	/* Echo Mode */
#define CSQ   			"+CSQ"               				/* singel */
#define NRB					"+NRB"											/* restart */
#define CIMI				"+CIMI"											/* IMSI number */
#define NBAND				"+NBAND"										/* Frequency band */

#define CGATT				"+CGATT"										/* Connect to the network*/
#define CFUN				"+CFUN"											/* Set the UE function */
#define CEREG				"+CEREG"										/* Query whether the network has been activated. */
#define NSONMI			"+NSONMI"										/* Disable indication messages unsolicited result code. */
#define CSCON				"+CSCON"										/* Whether to connect to the network. */
#define CPSMS				"+CPSMS"										/* PSM Setting. */
#define CCLK				"+CCLK"										  /* GET time. */
#define CGPADDR 		"+CGPADDR"									/* GET IP. */
#define CGSN 				"+CGSN=1"										/* GET IMEI. */

#define NSOCL				"+NSOCL"										/* closed socked */
#define NSOCR				"+NSOCR"										/* Create SOCKET */
#define NSOCO				"+NSOCO"										/* Connect Command (TCP Only) */
#define NSOSD				"+NSOSD"										/* Send Command (TCP Only) */
#define NSOST				"+NSOST"										/* SendTo Command (UDP Only) */
#define NSOSTF			"+NSOSTF"										/* SendTo Command with Flags (UDP Only)*/
#define NSORF				"+NSORF" 										/* Read message*/
#define NSOSTR  		"+NSOSTR"                   /* TCP/UDP send instruction command */

#define QMTCFG  		"+QMTCFG"										/* MQTT configuration parameters */
#define QMTOPEN			"+QMTOPEN"				  				/* Create MQTT connection */
#define QMTCONN 		"+QMTCONN"                  /* Connect a client to MQTT server */
#define QMTPUB 			"+QMTPUB"                   /* Publish Messages */
#define QMTSUB 			"+QMTSUB"                   /* Subscribe to topics */
#define QMTRECV 		"+QMTRECV"									/* Receive Data */
#define QMTDISC 		"+QMTDISC"									/* Disconnect a client from MQTT server */

#define QCOAPCREATE "+QCOAPCREATE"							/* Create the CoAP context. */
#define QCOAPCFG 		"+QCOAPCFG"									/* Configure to show the CoAP option of sender. */
#define QCOAPOPTION "+QCOAPOPTION"							/* Configure CoAP Options */
#define QCOAPSEND   "+QCOAPSEND"								/* Send Data */
#define QCOAPDEL    "+QCOAPDEL"									/* Delete the CoAP context */
#define QCOAPURC		"+QCOAPURC"

typedef enum
{
	_AT,					 	//
	_ATE,						//Set Command Echo Mode
	_AT_IMEI,			 	//  (AT+CGSN=1)
	_AT_IMSI,      	//  (AT+CIMI)
	_AT_CFUN,			 	//AT+CFUN
	_AT_CPSMS,			//PSM
	_AT_NBAND,		 	//AT+NBAND
	_AT_CEREG,     	//
	_AT_CSQ,       	//Singal
/*COAP*/
	_AT_COAP_CONFIG,//CoAP Configuration Command
	_AT_COAP_OPEN,	//OPEN COAP PORT
	_AT_COAP_OPTION,//Configure CoAP Options
	_AT_COAP_SEND,  //SEND DATA
	_AT_COAP_READ,  //READ DATA	
	_AT_COAP_CLOSE, //CLOSE UDP PORT
/*UDP*/	
	_AT_UDP_OPEN,		//OPEN UDP PORT
	_AT_UDP_SEND,   //SEND DATA
	_AT_UDP_READ,   //READ DATA	
	_AT_UDP_CLOSE,  //CLOSE UDP PORT
/*MQTT*/	
	_AT_MQTT_Config,//MQTT configuration
	_AT_MQTT_OPEN,  //OPEN MQTT PORT
	_AT_MQTT_CONN,  //Connect a client to MQTT server
	_AT_MQTT_SUB,   //Subscribe to MQTT topics
	_AT_MQTT_PUB,   //Pubscribe MQTT topic
	_AT_MQTT_READ,  //READ DATA	
	_AT_MQTT_CLOSE, //CLOSE MQTT PORT
/*TCP*/	
	_AT_TCP_OPEN,		//OPEN TCP PORT
	_AT_TCP_CONN,		//Connect to server
	_AT_TCP_SEND,   //SEND DATA
	_AT_TCP_READ,   //READ DATA	
	_AT_TCP_CLOSE,  //CLOSE TCP PORT	
	
	_AT_NRB,			  //restart
	_AT_ERROR,
  _AT_IDLE,
	
	_AT_UPLOAD_START,
	_AT_UPLOAD_END,
}ATCmdNum;

typedef struct
{
	uint8_t  socket;							 				 //The port number
	uint16_t singal;
	uint8_t  net_flag;						 				 //Network access flag
	uint8_t  recieve_flag;				 				 //Serial reception completion flag
	uint16_t rxlen ;							 				 //Receive data length
	char     recieve_data[512];	   			 	 //Receive data
	char     recieve_data_server[512];	   //Receive data from server
	char     imsi[20];						 				 //IMSI number
	char     imei[20];						 				 //IMEI number
}NB;

typedef enum   //BC95-G Status flag
{
	NB_IDIE = 0,
	NB_SEND,
	NB_RECIEVE,
	NB_BUSY,
	NB_ERROR,
	NB_ACCESS,
	NB_CMD_SUCC,
	NB_CMD_FAIL,
	NB_OPEN_SUCC,
	NB_OPEN_FAIL,
	NB_CONN_SUCC,
	NB_CONN_FAIL,
	NB_SEND_SUCC,
	NB_SEND_FAIL,
	NB_READ_NODATA,
	NB_READ_DATA,
	NB_CLOSE_SUCC,
	NB_CLOSE_FAIL,
	NB_CMD_OFF,
	NB_CMD_ON
}NB_TaskStatus;


extern NB nb;

NB_TaskStatus nb_null_run(const char* param);
NB_TaskStatus nb_at_run(const char* param);
NB_TaskStatus nb_cgsn_get(const char* param);
NB_TaskStatus nb_ate_run(const char* param);
NB_TaskStatus nb_cimi_get(const char* param);
NB_TaskStatus nb_cfun_set(const char* param);
NB_TaskStatus nb_cfun_get(const char* param);
NB_TaskStatus nb_cpsms_set(const char* param);
NB_TaskStatus nb_cpsms_get(const char* param);
NB_TaskStatus nb_nband_get(const char* param);
NB_TaskStatus nb_csq_get(const char* param);
NB_TaskStatus nb_nrb_run(const char* param);


struct NBTASK 
{
  char *ATSendStr;																/*< send command */
	const char *ATRecStrOK;                       	/*< Pre-correctly received data */
	const char *ATRecStrError;                      /*< Pre-correctly received data */
	const int cmd_num;															/*< CMD number*/
	int len_string;																	/*< length of the command string, not including the final \0 */
	uint16_t time_out;															/*< Instruction timeout,unit: ms*/
	uint8_t try_num;																/*< Number of attempts */
  NB_TaskStatus (*run)(const char* param);      			/*< Function entry */
	NB_TaskStatus (*set)(const char* param);      			/*< Function entry */
	NB_TaskStatus (*get)(const char* param);      			/*< Function entry */
	
	NB_TaskStatus  nb_cmd_status;
};

static struct NBTASK NBTask[] =
{
/**************** AT	****************/
	{		
    .ATSendStr 	 		= AT NEWLINE,
		.ATRecStrOK  		= "OK",
		.ATRecStrError  = NULL,
		.cmd_num        = _AT,
		.len_string 		= sizeof(AT  NEWLINE) - 1,
		.time_out 			= 200,
    .run 						= nb_null_run,
		.set						= nb_null_run,
		.get						= nb_null_run,
		.nb_cmd_status  = NB_IDIE,
  },
/**************** ATE	****************/
	{		
    .ATSendStr 	 		= ATE"0" NEWLINE,
		.ATRecStrOK  		= "OK",
		.ATRecStrError  = "ERROR",
		.cmd_num        = _ATE,
		.len_string 		= sizeof(ATE"0" NEWLINE) - 1,
		.time_out 			= 200,
    .run 						= nb_null_run,
		.set						= nb_null_run,
		.get						= nb_null_run,
		.nb_cmd_status  = NB_IDIE,
  },
/**************** CGSN	****************/
	{		
    .ATSendStr      = AT CGSN NEWLINE,
		.ATRecStrOK     = "OK",
		.ATRecStrError  = "ERROR",
		.cmd_num        = _AT_IMSI,
		.len_string 		= sizeof(AT CGSN NEWLINE) - 1,
		.time_out 			= 200,
    .run 						= nb_null_run,
		.set						= nb_null_run,
		.get						= nb_null_run,
		.nb_cmd_status  = NB_IDIE,
  },
/**************** CIMI	****************/
	{		
    .ATSendStr 			= AT CIMI NEWLINE,
		.ATRecStrOK  		= "OK",
		.ATRecStrError  = "ERROR",
		.cmd_num        = _AT_IMEI,
		.len_string 		= sizeof(AT CIMI NEWLINE) - 1,
		.time_out 			= 200,
    .run 						= nb_null_run,
		.set						= nb_null_run,
		.get						= nb_null_run,
		.nb_cmd_status  = NB_IDIE,
  },
/**************** CFUN	****************/
	{		
    .ATSendStr 			= AT CFUN,
		.ATRecStrOK  		= "OK",
		.ATRecStrError  = "ERROR",
		.cmd_num        = _AT_CFUN,
		.len_string 		= sizeof(AT CFUN) - 1,
		.time_out 			= 200,
    .run 						= nb_null_run,
		.set						= nb_null_run,
		.get						= nb_null_run,
		.nb_cmd_status  = NB_IDIE,
  },
/**************** CPSMS	****************/
	{		
    .ATSendStr 			= AT CPSMS"=1,,,01000001,00000000"NEWLINE,
		.ATRecStrOK  		= "OK",
		.ATRecStrError  = "ERROR",
		.cmd_num        = _AT_CPSMS,
		.len_string 		= sizeof(AT CPSMS"=1,,,01000001,00000000"NEWLINE) - 1,
		.time_out 			= 200,
    .run 						= nb_null_run,
		.set						= nb_null_run,
		.get						= nb_null_run,
		.nb_cmd_status  = NB_IDIE,
  },
/**************** NBAND	****************/
	{		
    .ATSendStr 			= AT NBAND "?" NEWLINE,
		.ATRecStrOK  		= "OK",
		.ATRecStrError  = "ERROR",
		.cmd_num        = _AT_NBAND,
		.len_string 		= sizeof(AT NBAND "?" NEWLINE) - 1,
		.time_out 			= 200,
    .run 						= nb_null_run,
		.set						= nb_null_run,
		.get						= nb_null_run,
		.nb_cmd_status  = NB_IDIE,
  },
/**************** CEREG	****************/
	{		
    .ATSendStr 			= AT CEREG "=?" NEWLINE,
		.ATRecStrOK  		= "OK",
		.ATRecStrError  = "ERROR",
		.cmd_num        = _AT_CEREG,
		.len_string 		= sizeof(AT CEREG  "=?" NEWLINE) - 1,
		.time_out 			= 200,
    .run 						= nb_null_run,
		.set						= nb_null_run,
		.get						= nb_null_run,
		.nb_cmd_status  = NB_IDIE,
  },
/**************** CSQ	****************/
	{		
    .ATSendStr 			= AT CSQ NEWLINE,
		.ATRecStrOK  		= "OK",
		.ATRecStrError  = "ERROR",
		.cmd_num        = _AT_CSQ,
		.len_string 		= sizeof(AT CSQ NEWLINE) - 1,
		.time_out 			= 200,
    .run 						= nb_null_run,
		.set						= nb_null_run,
		.get						= nb_null_run,
		.nb_cmd_status  = NB_IDIE,
  },
/**************** NRB	****************/
	{		
    .ATSendStr 			= AT NRB NEWLINE,
		.ATRecStrOK  		= "REBOOTING",
		.ATRecStrError  = "ERROR",
		.cmd_num        = _AT_NRB,
		.len_string 		= sizeof(AT NRB NEWLINE) - 1,
		.time_out 			= 200,
    .run 						= nb_null_run,
		.set						= nb_null_run,
		.get						= nb_null_run,
		.nb_cmd_status  = NB_IDIE,
  },
};

#ifdef __cplusplus
}
#endif

NB_TaskStatus nb_at_send(struct NBTASK *NB_Task);
ATCmdNum NBTASK(uint8_t *task);
#endif 
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
