#include "nbInit.h"

static uint8_t net_acc_status_led = 0;
static char buff[200]={0};
static uint8_t	recieve_data[NB_RX_SIZE] = {0};	   	 			//Receive data
static uint8_t 	set_band_flag=0;
static bool 	imsi_check_flag=false;
extern uint8_t join_network_num;				  
extern uint8_t join_network_flag;	
extern uint8_t join_network_time;
extern uint8_t join_network_timer;
extern uint8_t error_num;
extern uint8_t is_time_to_send;
extern uint8_t sleep_status;
extern uint8_t  rxbuf;
static uint8_t resend_flag = 0;
uint8_t read_flag = 0;
bool  upload_Status=false;
bool  succes_Status=false;
bool  door_Status=false;
extern bool  CH4_Status;
uint8_t reupload_time = 0;
extern void OnTxTimerEvent( void );
extern void OnSTxTimerEvent( void );
extern void OnGreenEvent( void );
extern void OnyellowEvent( void );
extern TimerEvent_t TxTimer;
extern TimerEvent_t STxTimer;
extern TimerEvent_t greenTimer;
extern TimerEvent_t yellowTimer;

NB nb = {.net_flag=no_status,.recieve_flag=0,.usart.len=0,.usart.data=recieve_data,
				 .imei={0},.imsi={0},.singal=0};

NB_TaskStatus nb_at_send(struct NBTASK *NB_Task)
{
	nb.usart.len = 0;
	memset(nb.usart.data,0,NB_RX_SIZE);	
	HAL_UART_Transmit_DMA(&hlpuart1,(uint8_t*)NB_Task->ATSendStr,NB_Task->len_string);
	
	uint32_t time = HAL_GetTick();
	while(HAL_GetTick() - time < NB_Task->time_out)
	{
		user_main_info("...");
	}
	
	user_main_info("recieve data:%s",nb.usart.data);
	
	if(strstr((char*)nb.usart.data,NB_Task->ATRecStrOK) != NULL)
		NB_Task->nb_cmd_status =  NB_CMD_SUCC;
	else if(strstr((char*)nb.usart.data,NB_Task->ATRecStrError) != NULL)
		NB_Task->nb_cmd_status =  NB_CMD_FAIL;
	else
		NB_Task->nb_cmd_status =  NB_ERROR;
	
	return NB_Task->nb_cmd_status;
}

/**
	* @brief  Empty function
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_null_run(const char* param)
{
	return NB_CMD_FAIL;
}

/**
	* @brief  AT :Get module response
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_at_run(const char* param)
{
	NBTask[_AT].try_num = 3;
	while(NBTask[_AT].try_num--)
	{
		if(nb_at_send(&NBTask[_AT]) == NB_CMD_SUCC )
		{
			break;
		}
	}
	
	return NBTask[_AT].nb_cmd_status;
}
/**
	* @brief  Echo mode OFF
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_ate_run(const char* param)
{
	NBTask[_ATE].try_num = 3;
	while(NBTask[_ATE].try_num--)
	{
		if(nb_at_send(&NBTask[_ATE]) == NB_CMD_SUCC )
		{
			break;
		}
	}
	
	return NBTask[_ATE].nb_cmd_status;
}
/**
	* @brief  AT_CGSN :Get IMEI number
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_cgsn_get(const char* param)
{
	NBTask[_AT_IMEI].try_num = 3;
	while(NBTask[_AT_IMEI].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_IMEI])== NB_CMD_SUCC)
		{
			memset(nb.imei,0,sizeof((nb.imei)));
			char *pch = strchr((char*)nb.usart.data,':');
			char *pch1 = strchr((char*)nb.usart.data,'O');
			if(pch != NULL && pch1!=NULL)
				strncpy((char*)nb.imei, pch +1,pch1 - pch -5);
			break;
		}
	}
	return NBTask[_AT_IMEI].nb_cmd_status;
}

/**
	* @brief  AT_CIMI :Get IMSI number
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_cimi_get(const char* param)
{
	NBTask[_AT_IMSI].try_num = 3;
	while(NBTask[_AT_IMSI].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_IMSI])== NB_CMD_SUCC)
		{
			memset(nb.imei,0,sizeof((nb.imei)));
			char *pch = strchr((char*)nb.usart.data,'\n');
			char *pch1 = strchr((char*)nb.usart.data,'O');
			if(pch != NULL && pch1!=NULL)
				strncpy((char*)nb.imsi, pch +1,pch1 - pch -5);
			break;
		}
	}
	return NBTask[_AT_IMSI].nb_cmd_status;
}

/**
	* @brief  AT_CFUN : run/get/set UE Functionality
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_cfun_run(const char* param)
{
	NBTask[_AT_CFUN].try_num = 10;
	NBTask[_AT_CFUN].set(param);
	
	while(NBTask[_AT_CFUN].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_CFUN]) == NB_CMD_SUCC )
		{
			break;
		}
	}
	
	return NBTask[_AT_CFUN].nb_cmd_status;
}


NB_TaskStatus nb_cfun_get(const char* param)
{
	return NBTask[_AT_CFUN].nb_cmd_status;
}

NB_TaskStatus nb_cfun_set(const char* param)
{
	memset(buff,0,sizeof(buff));
	strcat(buff,AT CFUN "=0" NEWLINE);

	NBTask[_AT_CFUN].ATSendStr  = buff;
	NBTask[_AT_CFUN].len_string = strlen(NBTask[_AT_CFUN].ATSendStr);
	user_main_debug("NBTask[_AT_CFUN].ATSendStr:%s",NBTask[_AT_CFUN].ATSendStr);
	
	return nb_at_send(&NBTask[_AT_CFUN]);
}

/**
	* @brief  AT_CFUNOFF : close UE Functionality
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_cfunoff_run(const char* param)
{
	NBTask[_AT_CFUNOFF].try_num = 10;
	NBTask[_AT_CFUNOFF].set(param);
	
	while(NBTask[_AT_CFUNOFF].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_CFUNOFF]) == NB_CMD_SUCC )
		{
			break;
		}
	}
	
	return NBTask[_AT_CFUNOFF].nb_cmd_status;
}

NB_TaskStatus nb_cfunoff_get(const char* param)
{
	return NBTask[_AT_CFUNOFF].nb_cmd_status;
}

NB_TaskStatus nb_cfunoff_set(const char* param)
{
	memset(buff,0,sizeof(buff));
	strcat(buff,AT CFUNOFF "=0" NEWLINE);

	NBTask[_AT_CFUNOFF].ATSendStr  = buff;
	NBTask[_AT_CFUNOFF].len_string = strlen(NBTask[_AT_CFUNOFF].ATSendStr);
	user_main_debug("NBTask[_AT_CFUNOFF].ATSendStr:%s",NBTask[_AT_CFUNOFF].ATSendStr);

	return nb_at_send(&NBTask[_AT_CFUNOFF]);
}

/**
	* @brief  AT_NCONFIG :  Configure UE Behaviour
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_nconfig_run(const char* param)
{
	NBTask[_AT_NCONFIG].try_num = 4;
	while(NBTask[_AT_NCONFIG].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_NCONFIG])== NB_CMD_SUCC)
		{
			NBTask[_AT_NCONFIG].nb_cmd_status = NB_CMD_SUCC;
			break;
		}
		else
			NBTask[_AT_NCONFIG].nb_cmd_status = NB_CMD_FAIL;
	}

	return NBTask[_AT_NCONFIG].nb_cmd_status;
}

/**
	* @brief  AT_NBAND : Run/Set/Get frequency band
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_nband_run(const char* param)
{
	NBTask[_AT_NBAND].try_num = 3;
	NBTask[_AT_NBAND].set(NULL);
	
	while(NBTask[_AT_NBAND].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_NBAND])== NB_CMD_SUCC)
		{
			NBTask[_AT_NBAND].nb_cmd_status = NBTask[_AT_NBAND].get(NULL);
			break;
		}
	}
	
	return NBTask[_AT_NBAND].nb_cmd_status;
}

NB_TaskStatus nb_nband_set(const char* param)
{
	memset(buff,0,sizeof(buff));
	if(set_band_flag == 1)
	{		
		strcat(buff,AT NBAND "=1,3,5,8,20,28" NEWLINE);
	}
	else 
	{
		strcat(buff,AT NBAND "?" NEWLINE);
	}
	
	NBTask[_AT_NBAND].ATSendStr  = buff;
	NBTask[_AT_NBAND].len_string = strlen(NBTask[_AT_NBAND].ATSendStr);
	
	user_main_debug("NBTask[_AT_NBAND].ATSendStr:%s",NBTask[_AT_NBAND].ATSendStr);
	return NBTask[_AT_NBAND].nb_cmd_status;
}

NB_TaskStatus nb_nband_get(const char* param)
{
	if(set_band_flag != 1)
	{
		printf("Currently set frequency band");
		char *pch = strchr((char*)nb.usart.data,':');
		if(pch!=NULL)
		{
			while(*pch != '\n')
				printf("%c",*pch++);
			printf("\n");
		}
		if(sys.nband_flag=='1')
		{
			if(strstr((char*)nb.usart.data,"1,3,5,8,20,28") == NULL)
			{
				set_band_flag = 1;
				NBTask[_AT_NBAND].nb_cmd_status = NB_NBAND_NOSET;
			}
		}
	}
	else if(set_band_flag == 1 && NBTask[_AT_NBAND].nb_cmd_status == NB_CMD_SUCC)
		NBTask[_AT_NBAND].nb_cmd_status = NB_NBAND_SET;
	
	return NBTask[_AT_NBAND].nb_cmd_status;
}

/**
	* @brief  AT_CGMM: Request Manufacturer Model
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_cgmm_run(const char* param)
{
	NBTask[_AT_CGMM].try_num = 3;
	while(NBTask[_AT_CGMM].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_CGMM])== NB_CMD_SUCC)
		{
			NBTask[_AT_CGMM].nb_cmd_status = nb_cgmm_get(param);
			break;
		}
		else
			NBTask[_AT_CGMM].nb_cmd_status = NB_CMD_FAIL;
	}
	return NBTask[_AT_CGMM].nb_cmd_status;
}

NB_TaskStatus nb_cgmm_get(const char* param)
{

	char *p1 = strstr((char*)nb.usart.data,"BC95-GV");


	NBTask[_AT_CGMM].nb_cmd_status = NB_95_SUCC;	
	
	
	if(p1==NULL)
	{	
	NBTask[_AT_CGMM].nb_cmd_status = NB_CMD_FAIL;
	}
	return NBTask[_AT_CGMM].nb_cmd_status;
}


/**
	* @brief  AT_CCLK : Get Time
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_cclk_run(const char* param)
{
	sensor.time_stamp = 0;
	NBTask[_AT_CCLK].try_num = 3;
	while(NBTask[_AT_CCLK].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_CCLK])== NB_CMD_SUCC)
		{
			NBTask[_AT_CCLK].nb_cmd_status = nb_cclk_get(param);
			break;
		}
		else
			NBTask[_AT_CCLK].nb_cmd_status = NB_CMD_FAIL;
	}
	return NBTask[_AT_CCLK].nb_cmd_status;
}

NB_TaskStatus nb_cclk_get(const char* param)
{
	char *p = strstr((char*)nb.usart.data,CCLK);
	if( p==NULL)
		NBTask[_AT_CCLK].nb_cmd_status = NB_NO_TIME;
	else
	{
		char date[20]={0};
		strcat(date,"20");
		memcpy(&date[2],&p[6],17);
		sensor.time_stamp = GetTick(date);
		user_main_debug("time_stamp:%d",sensor.time_stamp);
	}
	return NBTask[_AT_CCLK].nb_cmd_status;
}

/**
	* @brief  AT_CCLK2 : Get Time
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_cclk2_run(const char* param)
{
	sensor.time_stamp = 0;
	NBTask[_AT_CCLK2].try_num = 3;
	while(NBTask[_AT_CCLK2].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_CCLK2])== NB_CMD_SUCC)
		{
			NBTask[_AT_CCLK2].nb_cmd_status = nb_cclk2_get(param);
			break;
		}
		else
			NBTask[_AT_CCLK2].nb_cmd_status = NB_CMD_FAIL;
	}
	return NBTask[_AT_CCLK2].nb_cmd_status;
}

NB_TaskStatus nb_cclk2_get(const char* param)
{
	char *p = strstr((char*)nb.usart.data,CCLK2);
	if( p==NULL)
		NBTask[_AT_CCLK2].nb_cmd_status = NB_NO_TIME;
	else
	{
		char date[20]={0};
		strcat(date,"20");
		memcpy(&date[2],&p[6],17);
		sensor.time_stamp = GetTick(date);
		user_main_debug("time_stamp:%d",sensor.time_stamp);
	}
	return NBTask[_AT_CCLK2].nb_cmd_status;
}


/**
	* @brief  AT+CGDCONT : Define a PDP Context
  * @param  Instruction parameter
  * @retval None
  */
NB_TaskStatus nb_cgdcont_run(const char* param)
{
	NBTask[_AT_CGDCONT].try_num = 2;
	NBTask[_AT_CGDCONT].set(param);
	while(NBTask[_AT_CGDCONT].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_CGDCONT]) == NB_CMD_SUCC )
		{
			break;
		}
	}
	return NBTask[_AT_CGDCONT].nb_cmd_status;
}

NB_TaskStatus nb_cgdcont_set(const char* param)
{
	memset(buff,0,sizeof(buff));
	sprintf(buff,AT CGDCONT "=1,\"IPV4V6\",\"%s\"" NEWLINE,user.apn);
	
	NBTask[_AT_CGDCONT].ATSendStr = buff;
	NBTask[_AT_CGDCONT].len_string = strlen(NBTask[_AT_CGDCONT].ATSendStr);
	user_main_debug("NBTask[_AT_CGDCONT].ATSendStr:%s",NBTask[_AT_CGDCONT].ATSendStr);
	return NBTask[_AT_CGDCONT].nb_cmd_status;
}

NB_TaskStatus nb_cgdcont_get(const char* param)
{
	return NBTask[_AT_CGDCONT].nb_cmd_status;
}
/**
	* @brief  AT+CPSMS : Power Saving ModeSetting
  * @param  Instruction parameter
  * @retval None
  */
NB_TaskStatus nb_cpsms_run(const char* param)
{
	NBTask[_AT_CPSMS].set(param);
	NBTask[_AT_CPSMS].try_num = 3;
	while(NBTask[_AT_CPSMS].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_CPSMS])== NB_CMD_SUCC)
		{
			NBTask[_AT_CPSMS].nb_cmd_status = NB_CMD_SUCC;
			break;
		}
		else
			NBTask[_AT_CPSMS].nb_cmd_status = NB_CMD_FAIL;
	}
	return NBTask[_AT_CPSMS].nb_cmd_status;
}

NB_TaskStatus nb_cpsms_get(const char* param)
{
	return NBTask[_AT_CPSMS].nb_cmd_status;
}

NB_TaskStatus nb_cpsms_set(const char* param)
{
	memset(buff,0,sizeof(buff));
	strcat(buff,AT CPSMS"=1,,,");
	strcat(buff,(char*)"01000001");
	strcat(buff,(char*)",00000000\n");
	
	NBTask[_AT_CPSMS].ATSendStr  = buff;
	NBTask[_AT_CPSMS].len_string = strlen(NBTask[_AT_CPSMS].ATSendStr);
	user_main_debug("NBTask[_AT_CPSMS].ATSendStr:%s",NBTask[_AT_CPSMS].ATSendStr);
	
	return NBTask[_AT_CPSMS].nb_cmd_status;
}

/**
	* @brief  AT+CSQ : Get signal strength
  * @param  Instruction parameter
  * @retval None
  */
NB_TaskStatus nb_csq_get(const char* param)
{
	if(nb_at_send(&NBTask[_AT_CSQ])== NB_CMD_SUCC)
	{
		char singalBuff[5]={0}; 	
		char *pch1 = strchr((char*)nb.usart.data,':');
		char *pch2 = strchr((char*)nb.usart.data,',');
		for(int i =0;i<(pch2 - pch1)-1;i++)
			sprintf(singalBuff+strlen(singalBuff), "%c", nb.usart.data[7+i]);
		nb.singal = atoi(singalBuff);
			
		if(nb.singal == 99 || nb.singal == 0)
			NBTask[_AT_CSQ].nb_cmd_status = NB_CMD_OFF;

	}

	return NBTask[_AT_CSQ].nb_cmd_status;
}
/**
	* @brief  AT+QDNSCFG : DNS Server 
  * @param  Instruction parameter
  * @retval None
  */
NB_TaskStatus nb_qdnscfg_run(const char* param)
{
	NBTask[_AT_QDNSCFG].set(param);
	NBTask[_AT_QDNSCFG].try_num = 3;
	while(NBTask[_AT_QDNSCFG].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_QDNSCFG])== NB_CMD_SUCC)
		{
			NBTask[_AT_QDNSCFG].nb_cmd_status = NB_CMD_SUCC;
			break;
		}
		else
			NBTask[_AT_QDNSCFG].nb_cmd_status = NB_CMD_FAIL;
	}
	return NBTask[_AT_QDNSCFG].nb_cmd_status;
}
NB_TaskStatus nb_qdnscfg_set(const char* param)
{
	memset(buff,0,sizeof(buff));
	
	strcat(buff,AT QIDNSCFG "=");
	strcat(buff,(char*)user.dns_add);
	strcat(buff,NEWLINE);
	
	NBTask[_AT_QDNSCFG].ATSendStr  = buff;
	NBTask[_AT_QDNSCFG].len_string = strlen(NBTask[_AT_QDNSCFG].ATSendStr);
	user_main_debug("NBTask[_AT_QDNSCFG].ATSendStr:%s",NBTask[_AT_QDNSCFG].ATSendStr);
	
	return NBTask[_AT_QDNSCFG].nb_cmd_status;
}
/**
	* @brief  AT+QDNS : DNS resolve domain name 
  * @param  Instruction parameter
  * @retval None
  */
NB_TaskStatus nb_qdns_run(const char* param)
{
	NBTask[_AT_QDNS].set(param);
	NBTask[_AT_QDNS].try_num = 4;
	while(NBTask[_AT_QDNS].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_QDNS])== NB_CMD_SUCC)
		{
			NBTask[_AT_QDNS].nb_cmd_status = NB_CMD_SUCC;
			break;
		}
		else
			NBTask[_AT_QDNS].nb_cmd_status = NB_CMD_FAIL;
	}
	return NBTask[_AT_QDNS].nb_cmd_status;
}
NB_TaskStatus nb_qdns_set(const char* param)
{
	memset(buff,0,sizeof(buff));
	char *p=strrchr((char*)user.add,',');
	if(p!=NULL)
	{
		strcat(buff,AT QDNS "=0,");
		memcpy(buff+strlen(buff),user.add,p-(char*)user.add);
		strcat(buff,NEWLINE);
	}
	
	NBTask[_AT_QDNS].ATSendStr  = buff;
	NBTask[_AT_QDNS].len_string = strlen(NBTask[_AT_QDNS].ATSendStr);
	user_main_debug("NBTask[_AT_QDNS].ATSendStr:%s",NBTask[_AT_QDNS].ATSendStr);
	
	return NBTask[_AT_QDNS].nb_cmd_status;
}
NB_TaskStatus nb_qdns_get(const char* param)
{
	char *p1=strstr((char*)nb.usart.data,QDNS);	
	char *q1=strrchr((char*)user.add,',');
	if(p1==NULL || q1==NULL)
	{
		user_main_printf("Domain name resolution failed");
		NBTask[_AT_QDNS].nb_cmd_status = NB_CMD_FAIL;
	}
	else
	{
		p1 = strchr(p1,':');
		char *p2=strchr(p1,'\n');
		memset(user.add_ip,0,sizeof(user.add_ip));
		memcpy(user.add_ip+strlen((char*)user.add_ip),p1+1,p2-p1-2);
		memcpy(user.add_ip+strlen((char*)user.add_ip),q1,strlen(q1));
		user_main_printf("Domain IP:%s",user.add_ip);
		NBTask[_AT_QDNS].nb_cmd_status = NB_CMD_SUCC;
	}	

	return NBTask[_AT_QDNS].nb_cmd_status;
}
/**
	* @brief  AT+NRB : Send MQTT data
  * @param  Instruction parameter
  * @retval None
  */
NB_TaskStatus nb_nrb_run(const char* param)
{
	NBTask[_AT_NRB].try_num = 3;
	while(NBTask[_AT_NRB].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_NRB]) == NB_CMD_SUCC )
		{
			NBTask[_AT_NRB].nb_cmd_status = NB_CMD_SUCC;
			break;
		}
		else
			NBTask[_AT_NRB].nb_cmd_status = NB_CMD_FAIL;
	}
	return NBTask[_AT_NRB].nb_cmd_status;
}

/**
	* @brief  AT+NRB2 : RESET
  * @param  Instruction parameter
  * @retval None
  */
NB_TaskStatus nb_nrb2_run(const char* param)
{
	NBTask[_AT_NRB2].try_num = 3;
	while(NBTask[_AT_NRB2].try_num--)
	{
		if(nb_at_send(&NBTask[_AT_NRB2]) == NB_CMD_SUCC )
		{
			NBTask[_AT_NRB2].nb_cmd_status = NB_CMD_SUCC;
			break;
		}
		else
			NBTask[_AT_NRB2].nb_cmd_status = NB_CMD_FAIL;
	}
	return NBTask[_AT_NRB2].nb_cmd_status;
}

/**
	* @brief  NB task
  * @param  Task instruction code
  * @retval ATCmdNum
  */
ATCmdNum NBTASK(uint8_t *task)
{
	ATCmdNum at_state = _AT_IDLE;
	NB_TaskStatus uri_state = NB_IDIE;
	switch(*task)
	{
//case _AT:{
//				if(NBTask[_AT].run(NULL) == NB_CMD_SUCC)
//				{
//					*task = _AT_NRB2;
//					user_main_printf("NBIOT has responded.");
//				}
//				else
//				{
//					at_state = _AT_ERROR;			
//					user_main_printf("NBIOT did not respond.");			
//				}
//			}
//			break;	
case _AT_NRB2:{
				if(NBTask[_AT_NRB2].run(NULL) == NB_CMD_SUCC)
				{
					*task = _ATE;
				}
				else
				{
					at_state = _AT_ERROR;			
					user_main_printf("No response when shutting down");	
				}			
			}				
			break;		
case _ATE:{
				if(NBTask[_ATE].run(NULL) == NB_CMD_SUCC)
				{
					*task = _AT_IMEI;
//					user_main_printf("Echo mode turned off successfully.");
				}
				else
				{
					at_state = _AT_ERROR;			
					user_main_printf("Echo mode turned off failed.");			
				}
			}
			break;			
case _AT_IMEI:{
				if(NBTask[_AT_IMEI].get(NULL) == NB_CMD_SUCC)
				{
					*task = _AT_IMSI;
					user_main_printf("IMEI:%s.",nb.imei);
					
					if(strstr((char*)user.deui,"NULL") != NULL)
					{
						memset(user.deui,0,sizeof(user.deui));
						memcpy(user.deui,nb.imei,15);						
					}
				}
				else 
				{
					at_state = _AT_ERROR;
					user_main_printf("Failed to read IMEI number.");
				}
							  MX_USART2_UART_Init();
		    HAL_UART_Receive_IT(&huart2,(uint8_t*)&rxbuf,RXSIZE);	
			}
			break;			
case _AT_IMSI:{
				if(NBTask[_AT_IMSI].get(NULL) == NB_CMD_SUCC)
				{
					if(imsi_check_flag==false)
					*task=_AT_NBAND;
					else
					*task=_AT_GETDATA;
					
					user_main_printf("IMSI:%s.",nb.imsi);
				
						memset(user.imsi2,0,sizeof(user.imsi2));
						memcpy(user.imsi2,nb.imsi,15);			
	          if(strlen((char*)user.imsi) == 0)
	         {
		         sprintf((char*)user.imsi, "%s", nb.imsi);
						 config_Set();
	         }
           else
					 {
						  if(strcmp((char*)nb.imsi,(char*)user.imsi)== 0)
							{
							}
							else
							{
								user_main_printf("Current IMSI number is:%s.",nb.imsi);
								user_main_printf("IMSI number does not match.");
								user_main_printf("The IMSI number record is:%s.",user.imsi);
								user_main_printf("Device no longer uplinks.");
								*task=_AT_IDLE;
								if(CH4_Status==true)
			         {
			           TimerInit( &STxTimer, OnSTxTimerEvent );
                 TimerSetValue( &STxTimer,  (sys.stdc*1000-sys.power_time)); 
                 TimerStart( &STxTimer);	
			         }
			          else
			         {
					       TimerInit( &TxTimer, OnTxTimerEvent );
                 TimerSetValue( &TxTimer,  (sys.tdc*1000-sys.power_time)); 
                 TimerStart( &TxTimer);	
			         }
							}
					  }							
				}
				else 
				{
					at_state = _AT_ERROR;
					user_main_printf("Failed to read IMSI number.");
				}
			}
			break;	
case _AT_NBAND:{
				NB_TaskStatus nband_state = NBTask[_AT_NBAND].run(NULL);
				if(nband_state == NB_CMD_SUCC)
					*task=_AT_CGDCONT;
				else if(nband_state == NB_NBAND_NOSET)
					*task=_AT_CFUN;
				else if(nband_state == NB_NBAND_SET)
				{
					*task=_AT_NRB;
					user_main_printf("The full frequency band is set successfully,and the module is being restarted...");
				}
				else 
				{
					*task=_AT_IDLE;
					at_state = _AT_ERROR;
				}
			}
			break;		
case _AT_CGDCONT:{
				if(strstr((char*)user.apn,"NULL") == NULL)
				{
					if(NBTask[_AT_CGDCONT].run(NULL) != NB_CMD_SUCC)
					{
						at_state = _AT_ERROR;
						user_main_printf("Failed to set APN");
					}
					else
					{
						user_main_printf("Set APN successfully");
						*task=_AT_NCONFIG;
					}
				}
				else
				{
					*task=_AT_NCONFIG;
				}
			}
			break;			
case _AT_CFUN:{
				if(NBTask[_AT_CFUN].run(NULL) != NB_CMD_SUCC)
				{
					at_state = _AT_ERROR;
					user_main_printf("Opening all features.");
				}
				*task=_AT_NBAND;
			}
			break;
case _AT_CFUNOFF:{
				if(NBTask[_AT_CFUNOFF].run(NULL) == NB_CMD_SUCC)
				{
				  *task = _AT_IDLE;
					if(sleep_status==0)
					{
				    TimerInit( &TxTimer, OnTxTimerEvent );
            TimerSetValue( &TxTimer,  (sys.tdc*1000-sys.power_time)); 
            TimerStart( &TxTimer);						
					}						
					user_main_printf("Turn off the module receiving and sending RF function.");
				}
				else
				{
					at_state = _AT_ERROR;
					*task = _AT_IDLE;
				}
				 TimerStop( &yellowTimer);	
		     HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_GREEN_STATUS,GPIO_PIN_RESET);
         led_off_bat();				
			}
			break;
case _AT_NCONFIG:{
				if(NBTask[_AT_NCONFIG].run(NULL) == NB_CMD_SUCC)
				{
					*task=_AT_GETDATA;
					user_main_printf("Set automatic network access successfully.");
				}
				else
				{
					at_state = _AT_ERROR;
					*task=_AT_GETDATA;
					user_main_printf("Failed to set up automatic network access.");
				}
			}
			break;
			
case _AT_CSQ:{
				NBTask[_AT_CSQ].get((char*)NBTask[_AT_CSQ].cmd_num);
				user_main_printf("Signal Strength:%d",nb.singal);
				if(NBTask[_AT_CSQ].nb_cmd_status == NB_CMD_SUCC)
				{
				 TimerStop( &yellowTimer);	
		     HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_YELLOW_STATUS,GPIO_PIN_RESET);
					*task=(net_acc_status_led == 0)?_AT_CPSMS:_AT_CCLK;				
					nb.net_flag = success;
					if(net_acc_status_led == 0)
					{
						imsi_check_flag=true;
						net_acc_status_led = 1;
					}

					join_network_timer=0;
					join_network_time=0;
					is_time_to_send=0;
				}
				else
				{
					*task = _AT_IDLE;	
				  join_network_flag=1;
					nb.net_flag = fail;
				 TimerInit( &yellowTimer, OnyellowEvent );
         TimerSetValue( &yellowTimer,  200); 
         TimerStart( &yellowTimer);
				}
			}
			break;			
case _AT_CPSMS:{
				if(NBTask[_AT_CPSMS].run(NULL) == NB_CMD_SUCC)
					user_main_printf("PSM mode configured ");
				else 
					user_main_printf("PSM mode configuration failed ");			
				*task=_AT_CCLK2;
			}
			break;
case _AT_CCLK2:{
				if(NBTask[_AT_CCLK2].run(NULL) != NB_CMD_SUCC)
				{
					at_state = _AT_ERROR;
					user_main_printf("Failed to get time");
				}		
				*task=_AT_QDNSCFG;
			}
			break;			
			
case _AT_QDNSCFG:{
				if(NBTask[_AT_QDNSCFG].run(NULL) == NB_CMD_SUCC)
					user_main_printf("DNS configuration is successful");
				else 
					user_main_printf("DNS configuration failed");	
				HAL_Delay(3000);						
				*task=_AT_UPLOAD_START;
			}
			break;
case _AT_GETDATA:{
         led_on_bat();
         TimerInit( &greenTimer, OnGreenEvent );
         TimerSetValue( &greenTimer,  200); 
         TimerStart( &greenTimer);
	       get_sensor_data();
	       CH4_Data_processing(0);
			   TimerStop( &greenTimer);	
		     HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_GREEN_STATUS,GPIO_PIN_RESET);
		     sht31Data();
	       door_Status=~(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7))&0x01;
				*task=_AT_CSQ;
			}
			break;
case _AT_CCLK:{
				if(NBTask[_AT_CCLK].run(NULL) != NB_CMD_SUCC)
				{
					at_state = _AT_ERROR;
					user_main_printf("Failed to get time");
				}		
				
				*task=_AT_UPLOAD_START;
			}
			break;
case _AT_UPLOAD_START:{
				nb.uplink_flag = send;
				nb.recieve_flag = NB_IDIE;
			*task=_AT_MQTT_Config;
			user_main_printf("*****Upload start:%d*****",sys.uplink_count++);
		  upload_Status=true;		
			TimerInit( &greenTimer, OnGreenEvent );
      TimerSetValue( &greenTimer,  200); 
      TimerStart( &greenTimer);												 
			txPayLoadDeal(&sensor);
			memset((char*)nb.usart.data,0,sizeof(nb.usart.data));
			}
			break;	
/***************************************************MQTT******************************************************************************/		
case _AT_MQTT_Config:
			if(strstr((char*)user.add,"NULL") != NULL || strstr((char*)user.client,"NULL") != NULL || strstr((char*)user.pubtopic,"NULL") != NULL || strstr((char*)user.subtopic,"NULL") != NULL )
			{
				*task=_AT_UPLOAD_END;
				user_main_printf("MQTT parameter configuration error");
				break;
			}

			if(NBTask[_AT_MQTT_Config].set(NULL) == NB_CMD_SUCC)
			{
				*task=_AT_MQTT_OPEN;			
				user_main_info("_AT_MQTT_Config successfully");
			}
			else
			{
				at_state = _AT_ERROR;
				*task = _AT_UPLOAD_END;
				user_main_printf("MQTT configuration failed");
			}
			break;

case _AT_MQTT_OPEN:
			if(NBTask[_AT_MQTT_OPEN].run(NULL) == NB_CMD_SUCC)
			{
				*task=_AT_IDLE;
			}
			else 
			{
				at_state = _AT_ERROR;
				*task = _AT_MQTT_CLOSE;
				user_main_printf("Failed to open the MQTT client network");
			}
			break;

case _AT_MQTT_CONN:
			if(NBTask[_AT_MQTT_CONN].run(NULL) == NB_CMD_SUCC)
			{
				*task=_AT_IDLE;			
			}
			else 
			{
				at_state = _AT_ERROR;
				*task = _AT_MQTT_CLOSE;
				user_main_printf("Failed to connect to server");
			}
			break;
			
case _AT_MQTT_SUB:
			if(NBTask[_AT_MQTT_SUB].run(NULL) == NB_CMD_SUCC)
			{
				*task=_AT_IDLE;					
			}
			else 
			{
				at_state = _AT_ERROR;
				*task = _AT_MQTT_CLOSE;
				user_main_printf("Failed to subscribe to topic");
			}
			break;
			
case _AT_MQTT_PUB:
			if(NBTask[_AT_MQTT_PUB].run(NULL) == NB_CMD_SUCC)
			{
				*task=_AT_MQTT_SEND;			
			}
			else 
			{
				at_state = _AT_ERROR;
				*task = _AT_MQTT_CLOSE;
				user_main_printf("Failed to Set PUB");
				break;
			}
			
case _AT_MQTT_SEND:
			if(NBTask[_AT_MQTT_SEND].run(NULL) == NB_CMD_SUCC)
			{
				*task=_AT_IDLE;
			}
			else 
			{
				at_state = _AT_ERROR;
				*task = _AT_MQTT_CLOSE;
				user_main_printf("Failed to upload data");
			}
			break;
case _AT_MQTT_READ:
	    succes_Status=true;
      reupload_time=0;
			HAL_Delay(sys.rxdl);
			*task = _AT_MQTT_CLOSE;
			break;
			
case _AT_MQTT_CLOSE:
			if(NBTask[_AT_MQTT_CLOSE].run(NULL) == NB_CMD_SUCC)
			{
				*task=_AT_MQTT_URI;				
			}
			else
			{
				at_state = _AT_ERROR;
				*task=_AT_UPLOAD_FAIL;
				user_main_printf("Failed to close the port");
			}
			break;
			
case _AT_MQTT_URI:
			uri_state = NBTask[_AT_MQTT_URI].run(NULL);
			switch((uint8_t)uri_state)
			{
				case NB_OPEN_SUCC:
							*task=_AT_MQTT_CONN;
							user_main_printf("Opened the MQTT client network successfully");
						break;
				case NB_CONN_SUCC:
							*task=_AT_MQTT_PUB;
							user_main_printf("Successfully connected to the server");
						break;
				case NB_SUB_SUCC:
							*task=_AT_MQTT_READ;
							user_main_printf("Subscribe to topic successfully");	
						break;
				case NB_PUB_SUCC:
							*task=_AT_MQTT_SUB;
							user_main_printf("Upload data successfully");	
						break;
				case NB_CLOSE_SUCC:
							*task = _AT_UPLOAD_SUCC;
							user_main_printf("Close the port successfully");
						break;
				case NB_ERROR:
							at_state = _AT_ERROR;
							*task = _AT_UPLOAD_FAIL;
				    break;
				default:
							*task = _AT_IDLE;
						break;
			}
			
			break;
/******************************************************************************************************************************************/			
case _AT_UPLOAD_END:
			user_main_printf("*****End of upload*****\r\n");	
			memset((char*)nb.usart.data,0,sizeof(nb.usart.data));
			nb.uplink_flag = no_status;
      error_num=0;
      upload_Status=false;
			TimerStop( &greenTimer);
		  HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_GREEN_STATUS,GPIO_PIN_RESET);
      if(succes_Status==true)
			{
			   if(nb.singal>10)
					 led_on_blue(2000);
				 else
					led_on_blue_yellow(2000);
			}
			else if(succes_Status==false && reupload_time<6)
			{
				*task = _AT_UPLOAD_START;
			  reupload_time++;
			}
			
			if(reupload_time==6)
			led_on_yellow(2000);
			
		 if(succes_Status==true ||reupload_time==6)
		{	
			if(CH4_Status==true)
			{
					led_off_red();
				  led_off_bat();
			    TimerInit( &STxTimer, OnSTxTimerEvent );
          TimerSetValue( &STxTimer,  (sys.stdc*1000-sys.power_time)); 
          TimerStart( &STxTimer);	
					user_main_printf("Sensor will be awake after %d seconds",sys.stdc);
			}
			else
			{
			    led_off_bat();
				  if(door_Status==0)
					{
					  TimerInit( &TxTimer, OnTxTimerEvent );
            TimerSetValue( &TxTimer,  (sys.tdc*1000-sys.power_time)); 
            TimerStart( &TxTimer);	
					  user_main_printf("Sensor will be awake after %d seconds",sys.tdc);						
					}
					else
					{
			      TimerInit( &STxTimer, OnSTxTimerEvent );
            TimerSetValue( &STxTimer,  (sys.stdc*1000-sys.power_time)); 
            TimerStart( &STxTimer);		
					  user_main_printf("Sensor will be awake after %d seconds",sys.stdc);						
					}
			}
			reupload_time=0;
			*task = _AT_IDLE;
		}
	    succes_Status=false;
			
			break;

case _AT_UPLOAD_SUCC:
			*task = _AT_UPLOAD_END;
			user_main_printf("Send complete");
			break;

case _AT_UPLOAD_FAIL:
			user_main_printf("Failed to send");			
			*task = _AT_UPLOAD_END;
			break;

case _AT_NRB:{
				if(NBTask[_AT_NRB].run(NULL) != NB_CMD_SUCC)
				{
					at_state = _AT_ERROR;
					user_main_printf("No response when shutting down");
				}
				*task=(set_band_flag==0)?_AT_IDLE:_AT_NBAND;
				nb.net_flag = no_status;
				net_acc_status_led = 0;
				nb.uplink_flag = no_status;	
								set_band_flag = 0;				
        TimerInit( &TxTimer, OnTxTimerEvent );
        TimerSetValue( &TxTimer,  (sys.tdc*1000-sys.power_time)); 
        TimerStart( &TxTimer);	
			  upload_Status=false;
				imsi_check_flag=false;
			  TimerStop( &greenTimer);
		    HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_GREEN_STATUS,GPIO_PIN_RESET);				
				break;
			}
case _AT_URI:{
			*task = _AT_MQTT_URI;
			}
			break;
case _AT_FLAG_INIT:{
				nb.uplink_flag = no_status;
				nb.net_flag = no_status;
				net_acc_status_led = 0;
				set_band_flag = 0;
				*task = _AT_NRB2;
				 upload_Status=false;
	      imsi_check_flag=false;
			}
			break;

case _AT_IDLE:

			break;			
		//....
default:
			user_main_info("No NB Task.");
			*task=_AT_IDLE;
			break;
	}
	return at_state;
}
