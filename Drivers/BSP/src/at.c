#include "at.h"

static uint8_t  keep = 0;
static uint32_t general_parameters[32]={0};
uint32_t imsi_parameters[5]={0};
static uint32_t servaddr_parameters[32]={0};
static uint32_t mqtt_parameters_client[32]={0};
static uint32_t mqtt_parameters_uname[32]={0};
static uint32_t mqtt_parameters_pwd[50]={0};
static uint32_t mqtt_parameters_pubtopic[32]={0};
static uint32_t mqtt_parameters_subtopic[32]={0};
static uint32_t coap_parameters[32]={0};
uint16_t CH4_alarm_value;
uint8_t getsensorvalue_flag=0;
uint8_t imsi_reset_flag=0;
extern TimerEvent_t TxTimer;
extern TimerEvent_t STxTimer;
extern TimerEvent_t CheckBLETimesTimer;
extern TimerEvent_t greenTimer;
extern TimerEvent_t greenflash_timer;
extern bool sleep_status;
bool at_sleep_status=false;
extern __IO bool ble_sleep_flags;
extern __IO bool ble_sleep_command;

ATEerror_t ATInsPro(char* atdata)
{
	uint8_t i = 0;
	rtrim(atdata);
	if(strcmp(atdata,AT) == 0)
		return AT_OK;
	else if(strcmp(atdata,AT"?") == 0)
	{
		return at_que(atdata);
	}
	
	while(strstr(atdata,ATCommand[i].string) == NULL)
	{
		i++;
		if(i>(sizeof(ATCommand) / sizeof(struct ATCommand_s))-1)
		{
			return AT_ERROR;
		}
	}

	if(strstr(atdata,"=?"))
	{	
		 return ATCommand[i].get(atdata);
	}
	else if(strstr(atdata,"="))
	{
		ATEerror_t AT_State = ATCommand[i].set(atdata);
		if(AT_State == AT_OK)
			config_Set();
		else
			return AT_State;
	}
	else if(strstr(atdata,"?"))
	{
		user_main_printf("%s",ATCommand[i].help_string);
	}
	else 
	{
		ATCommand[i].run(atdata);
	}
	return AT_OK;
}

/************** 			AT			 **************/
ATEerror_t at_return_error(const char *param)
{
  return AT_ERROR;
}

ATEerror_t at_que(const char *param)
{
	user_main_printf("\r\nAT+<CMD>?        : Help on <CMD>\r\n"
              "AT+<CMD>         : Run <CMD>\r\n"
              "AT+<CMD>=<value> : Set the value\r\n"
              "AT+<CMD>=?       : Get the value\r\n");
	for (int i = 0; i < (sizeof(ATCommand) / sizeof(struct ATCommand_s)); i++)
	{
		printf("%s\r\n",ATCommand[i].help_string);
	}	
	
  return AT_OK;
}

/************** 			ATZ			 **************/
ATEerror_t at_reset_run(const char *param)
{
	NVIC_SystemReset();
  return AT_OK;
}

/************** 			AT+VER			 **************/
ATEerror_t at_model_get(const char *param)
{
	if(keep)
		printf("AT+VER=");
	printf("%s\r\n",AT_VERSION_STRING);
	return AT_OK;
}

/************** 			AT+SLEEP			 **************/
ATEerror_t at_sleep_run(const char *param)
{
	TimerStop(&TxTimer);
	TimerStop(&STxTimer);
	TimerStop(&CheckBLETimesTimer);
	TimerStop(&greenTimer);
	TimerStop(&greenflash_timer);
  sleep_status=1;
	at_sleep_status=true;
	ble_sleep_command=0;
	ble_sleep_flags=1;	
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_RED_STATUS,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_GREEN_STATUS,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_BLUE_STATUS,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_YELLOW_STATUS,GPIO_PIN_RESET);
	led_off_bat();
  HAL_Delay(50);	 			
  printf("AT+PWRM2\r\n");
	HAL_Delay(100);	 
	printf("SLEEP\r\n");	
  return AT_OK;
}

/************** 			AT+PWORD			 **************/
ATEerror_t at_pword_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 >9)
	{		
		return AT_PARAM_ERROR;
	}
	
	if((strlen(param) - (pos-param)-1==1) && pos[1]=='0')
	{
		sys.pwd_flag=2;
	}
	else
	{
		sys.pwd_flag=1;
	}
	
	memset(sys.pwd,0,9);
	memcpy(sys.pwd,&pos[1],strlen(param) - (pos-param)-1);
	
  return AT_OK;
}

ATEerror_t at_pword_get(const char *param)
{	
	if(keep)
		printf("AT+PWORD=");

	printf("%s\r\n",(char*)sys.pwd);
	return AT_OK;
}

/************** 			AT+IMEI		 **************/
ATEerror_t at_deui_get(const char *param)
{
	if(keep)
		printf(AT IMEI"=");
	printf("%s\r\n",user.deui);
  return AT_OK;
}

ATEerror_t at_deui_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 !=15 || hexDetection((char*)(param+(pos-param)+1)) == 0)
	{
		return AT_PARAM_ERROR;
	}
	
	memset(user.deui,0,sizeof(user.deui));
	memcpy(user.deui,(param+(pos-param)+1),strlen((param+(pos-param)+1)));	
	
  return AT_OK;
}


/************** 			AT+IMSI		 **************/
ATEerror_t at_imsi_get(const char *param)
{
	if(keep)
		printf(AT IMSI"=");
	printf("%s\r\n",user.imsi2);
  return AT_OK;
}

/************** 			AT+FDR		 **************/
ATEerror_t at_fdr_run(const char *param)
{
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_USER_START_FDR_FLAG,0x01);//store fdr_flag
	HAL_FLASHEx_DATAEEPROM_Lock();
	FLASH_erase(FLASH_USER_START_ADDR_CONFIG,(FLASH_USER_END_ADDR - FLASH_USER_START_ADDR_CONFIG) / FLASH_PAGE_SIZE);
	NVIC_SystemReset();
  return AT_OK;
}

/************** 			AT+CFG		 **************/
ATEerror_t at_cfg_run(const char *param)
{
	keep = 1;
	for (int i = 0; i < (sizeof(ATCommand) / sizeof(struct ATCommand_s)); i++)
	{
		ATCommand[i].get(param);
	}	
	keep = 0;
	
  return AT_OK;
}

/************** 			AT+SERIP		 **************/
ATEerror_t at_servaddr_get(const char *param)
{
	if(keep)
		printf("AT+SERIP=");
	printf("%s\r\n",user.add);
	
  return AT_OK;
}

ATEerror_t at_servaddr_set(const char *param)
{
	if(strchr(param,':') != NULL) 
	{
		return AT_PARAM_ERROR;
	}
	
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 >69)
	{
		return AT_PARAM_ERROR;
	}
	
	memset(user.add,0,sizeof(user.add));
	memcpy(user.add,(param+(pos-param)+1),strlen((param+(pos-param)+1)));	
	
  return AT_OK;
}
/************** 			AT+DEVID		 **************/
ATEerror_t at_devid_get(const char *param)
{
	if(keep)
		printf(AT DEVID"=");

	printf("%s\r\n",user.deviceid);
  return AT_OK;
}

ATEerror_t at_devid_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 >16)
	{
		return AT_PARAM_ERROR;
	}
	
	memset(user.deviceid,0,sizeof(user.deviceid));
	memcpy(user.deviceid,(param+(pos-param)+1),strlen((param+(pos-param)+1)));
	
  return AT_OK;
}
/************** 			AT+DEVNAME		 **************/
ATEerror_t at_client_get(const char *param)
{
	if(keep)
		printf(AT DEVNAME"=");

	printf("%s\r\n",user.client);
  return AT_OK;
}

ATEerror_t at_client_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 >128)
	{
		return AT_PARAM_ERROR;
	}
	
	memset(user.client,0,sizeof(user.client));
	memcpy(user.client,(param+(pos-param)+1),strlen((param+(pos-param)+1)));
	sprintf((char*)user.pubtopic, "$sys/%s/%s/dp/post/json",user.uname,user.client );
	sprintf((char*)user.subtopic, "$sys/%s/%s/cmd/#",user.uname,user.client);
	
  return AT_OK;
}
/************** 			AT+PROID		 **************/
ATEerror_t at_uname_get(const char *param)
{
	if(keep)
		printf(AT PROID"=");

	printf("%s\r\n",user.uname);
	
  return AT_OK;
}

ATEerror_t at_uname_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 >128)
	{
		return AT_PARAM_ERROR;
	}
	
	memset(user.uname,0,sizeof(user.uname));
	memcpy(user.uname,(param+(pos-param)+1),strlen((param+(pos-param)+1)));
	sprintf((char*)user.pubtopic, "$sys/%s/%s/dp/post/json",user.uname,user.client );
	sprintf((char*)user.subtopic, "$sys/%s/%s/cmd/#",user.uname,user.client);
	
  return AT_OK;
}
/************** 			AT+AUTHINFO		 **************/
ATEerror_t at_pwd_get(const char *param)
{
	if(keep)
		printf("AT+AUTHINFO=");

	printf("%s\r\n",user.pwd);
  return AT_OK;
}

ATEerror_t at_pwd_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 >200)
	{
		return AT_PARAM_ERROR;
	}
	
	memset(user.pwd,0,sizeof(user.pwd));
	memcpy(user.pwd,(param+(pos-param)+1),strlen((param+(pos-param)+1)));
  return AT_OK;
}
/************** 			AT+PUBTOPIC		 **************/
ATEerror_t at_pubtopic_get(const char *param)
{
	if(keep)
		printf(AT PUBTOPIC"=");

	printf("%s\r\n",user.pubtopic);
  return AT_OK;
}

ATEerror_t at_pubtopic_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 >128)
	{
		return AT_PARAM_ERROR;
	}
	
	memset(user.pubtopic,0,sizeof(user.pubtopic));
	memcpy(user.pubtopic,(param+(pos-param)+1),strlen((param+(pos-param)+1)));
  return AT_OK;
}
/************** 			AT+SUBTOPIC		 **************/
ATEerror_t at_subtopic_get(const char *param)
{
	if(keep)
		printf(AT SUBTOPIC"=");

	printf("%s\r\n",user.subtopic);
  return AT_OK;
}

ATEerror_t at_subtopic_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 >128)
	{
		return AT_PARAM_ERROR;
	}
	
	memset(user.subtopic,0,sizeof(user.subtopic));
	memcpy(user.subtopic,(param+(pos-param)+1),strlen((param+(pos-param)+1)));
  return AT_OK;
}
/************** 			AT+TDC		 **************/
ATEerror_t at_tdc_get(const char *param)
{
	if(keep)
		printf("AT+TDC=");
	printf("%d\r\n",sys.tdc);
  return AT_OK;
}

ATEerror_t at_tdc_set(const char *param)
{
	char* pos = strchr(param,'=');
	int32_t tdc = atoi((param+(pos-param)+1));
	if(tdc-(sys.power_time/1000)-60<60)
	{
		printf("(AT+TDC/AT+STDC)每(AT+RELAY)每60s≡60s\n\r");
		return AT_PARAM_ERROR;
	}
	sys.tdc = tdc;
  return AT_OK;
}

/************** 			AT+STDC		 **************/
ATEerror_t at_stdc_get(const char *param)
{
	if(keep)
		printf("AT+STDC=");
	printf("%d\r\n",sys.stdc);
  return AT_OK;
}

ATEerror_t at_stdc_set(const char *param)
{
	char* pos = strchr(param,'=');
	int32_t stdc = atoi((param+(pos-param)+1));
	if(stdc-(sys.power_time/1000)-60<60)
	{
		printf("(AT+TDC/AT+STDC)每(AT+RELAY)每60s≡60s\n\r");
		return AT_PARAM_ERROR;
	}
	sys.stdc = stdc;
  return AT_OK;
}

/************** 			AT+TCUSTOMIZE		 **************/
ATEerror_t at_tcus_get(const char *param)
{
	if(keep)
		printf("AT+TCUSTOMIZE=");
	printf("%d,%d\r\n",sys.tdc,sys.stdc);
  return AT_OK;
}

ATEerror_t at_tcus_set(const char *param)
{
 int32_t tdc_temp,stdc_temp;
 char str[10]={0};
 char* pos = strchr(param,'=');
 
 if(strchr(param,',')==NULL)
 {
 return AT_PARAM_ERROR; 
 }
 
 stdc_temp =  atoi(param+(strchr(pos,',')-param)+1);
 
 memcpy(str,param+(strchr(pos,'=')-param+1),strchr(pos,',')-pos);
 tdc_temp = atoi(str);

 if((tdc_temp-(sys.power_time/1000)-60<60)||(stdc_temp-(sys.power_time/1000)-60<60))
 {
	printf("(AT+TDC/AT+STDC)每(AT+RELAY)每60s≡60s\n\r");
  return AT_PARAM_ERROR;   
 }
else
{	
  sys.tdc=tdc_temp;
  sys.stdc=stdc_temp;
}
  return AT_OK;
}
/************** 			AT+INMOD		 **************/
ATEerror_t at_inmod_get(const char *param)
{
	if(keep)
		printf("AT+INTMOD=");
	printf("%c\r\n",sys.inmod);
	
  return AT_OK;
}

ATEerror_t at_inmod_set(const char *param)
{
	char* pos = strchr(param,'=');
	sys.inmod = param[(pos-param)+1];
	if(sys.inmod != '0' && sys.inmod != '1' && sys.inmod != '2' && sys.inmod != '3')
	{
		return AT_PARAM_ERROR;
	}
	EX_GPIO_Init(sys.inmod-0x30);
  return AT_OK;
}

/************** 			AT+RELAY		 **************/
ATEerror_t at_5vt_get(const char *param)
{
	if(keep)
		printf("AT+RELAY=");
	printf("%d\r\n",sys.power_time);
  return AT_OK;
}

ATEerror_t at_5vt_set(const char *param)
{
	char* pos = strchr(param,'=');
	uint16_t power_time = atoi((param+(pos-param)+1));
	if(power_time > 0xFFFF)
	{
		return AT_PARAM_ERROR;
	}
	sys.power_time = power_time;
  return AT_OK;
}
/************** 			AT+CFM		 **************/
ATEerror_t at_cfm_get(const char *param)
{
	if(keep)
		printf(AT CFM"=");
	printf("%c\r\n",sys.cfm);
  return AT_OK;
}

ATEerror_t at_cfm_set(const char *param)
{
	char* pos = strchr(param,'=');
	uint8_t cfm = param[(pos-param)+1];
	if(cfm != '0' && cfm != '1')
	{
		return AT_PARAM_ERROR;
	}
	
	sys.cfm = cfm;
	
  return AT_OK;
}
/************** 			AT+RXDL		 **************/
ATEerror_t at_rxdl_set(const char *param)
{
	char* pos = strchr(param,'=');
	uint16_t rxdl = atoi((param+(pos-param)+1));
	if(rxdl > 0xFFFF)
	{
		return AT_PARAM_ERROR;
	}
	sys.rxdl = rxdl;
  return AT_OK;
}
ATEerror_t at_rxdl_get(const char *param)
{
	if(keep)
		printf(AT RXDL"=");
	printf("%d\r\n",sys.rxdl);
  return AT_OK;
}

/************** 			AT+IMSIRST		**************/
ATEerror_t at_imsirst_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 !=15)
	{
		return AT_PARAM_ERROR;
	}
	
	memset(user.imsi,0,sizeof(user.imsi));
	memcpy(user.imsi,(param+(pos-param)+1),strlen((param+(pos-param)+1)));	

	imsi_reset_flag=1;
	
	return AT_OK;
}

/************** 			AT+LASTDATA		**************/
ATEerror_t at_ldata_get(const char *param)
{
	if(keep)
		printf(AT LASTDATA"=");
	printf("%s\r\n",(strlen(sensor.data)==0)?"NULL":sensor.data);
	return AT_OK;
}

/************** 			AT+FBAND		**************/
ATEerror_t at_fband_get(const char *param)
{
	if(keep)
		printf(AT FBAND"=");
	printf("%c\r\n",sys.nband_flag);
	return AT_OK;
}

ATEerror_t at_fband_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(pos[1]== '0' || pos[1]== '1')
		sys.nband_flag = pos[1];
	else
		return AT_PARAM_ERROR;
	
	return AT_OK;
}
/************** 			AT+DNSCFG		**************/
ATEerror_t at_dnscfg_get(const char *param)
{
	if(keep)
		printf(AT DNSCFG"=");
	printf("%s\r\n",user.dns_add);
	return AT_OK;
}

ATEerror_t at_dnscfg_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 >15)
	{
		return AT_PARAM_ERROR;
	}
	if(countchar(pos,',')!=1 || countchar(pos,'.')!=6)
	{
		return AT_PARAM_ERROR;
	}
	memset(user.dns_add,0,sizeof(user.dns_add));
	memcpy(user.dns_add,(param+(pos-param)+1),strlen((param+(pos-param)+1)));		
	return AT_OK;
}
/************** 			AT+APN		**************/
ATEerror_t at_apn_set(const char *param)
{
	char* pos = strchr(param,'=');
	if(strlen(param) - (pos-param)-1 >40)
	{
		return AT_PARAM_ERROR;
	}
	memset(user.apn,0,sizeof(user.apn));
	memcpy(user.apn,(param+(pos-param)+1),strlen((param+(pos-param)+1)));	
	return AT_OK;
}
ATEerror_t at_apn_get(const char *param)
{
	if(keep)
		printf(AT APN"=");
	printf("%s\r\n",user.apn);
	return AT_OK;
}

/************** 			AT+CH4THR		**************/
ATEerror_t at_ch4alarm_set(const char *param)
{
 uint16_t ch4_temp;
 char* pos = strchr(param,'=');
 ch4_temp  = atoi((param+(pos-param)+1));
 
 if((ch4_temp<0)||(ch4_temp>65535))
 {
  printf("CH4THR must be 0 to 65535\r\n");
  return AT_PARAM_ERROR;   
 }
 else
 {
  CH4_alarm_value=ch4_temp;
 }
 return AT_OK;  
}


ATEerror_t at_ch4alarm_get(const char *param)
{
	if(keep)
		printf(AT CH4THR"=");
	printf("%d\r\n",CH4_alarm_value);
	
	return AT_OK;	
}

/************** 			AT+GETSENSORVALUE		 **************/
ATEerror_t at_getsensorvalue_set(const char *param)
{
		char* pos = strchr(param,'=');
	uint8_t getsensorvalue = param[(pos-param)+1];
 
	if(getsensorvalue == '0' )
	{	
		txPayLoadDeal2(&sensor);
	}
	else if(getsensorvalue == '1')
	{	
		getsensorvalue_flag=1;
		//task_num = _AT_CSQ;
		//NBTASK(&task_num);	
	}
	else
	{
	return AT_PARAM_ERROR;
	}	
  return AT_OK;
}

/************** 			AT+CSQTIME		 **************/
ATEerror_t at_csqtime_get(const char *param)
{
	if(keep)
		printf("AT+CSQTIME=");
	printf("%d\r\n",sys.csq_time);
  return AT_OK;
}

ATEerror_t at_csqtime_set(const char *param)
{
	char* pos = strchr(param,'=');
	uint32_t tdc = atoi((param+(pos-param)+1));
	if(tdc > 10|| tdc<1)
	{
		return AT_PARAM_ERROR;
	}
	sys.csq_time = tdc;
  return AT_OK;
}

/************** 		Other		 **************/
char *rtrim(char* str)
{
	for(int i=0;i<strlen(str);i++)
	{
		if(str[i]=='\r' || str[i]=='\n')
			str[i] = 0;
	} 
	return str;
}

uint8_t hexDetection(char* str)
{
	for(int i=0;i<strlen(str);i++)
	{
		if(isxdigit(str[i]) == 0)
			return 0;
	}
	return 1;
}
/************** 			Read and write and storage		 **************/
void config_Set(void)
{
	memset(general_parameters,0,sizeof(general_parameters));
	
	general_parameters[0]=sys.pwd[0]<<24 | sys.pwd[1]<<16 	| sys.pwd[2]<<8 | sys.pwd[3];
	general_parameters[1]=sys.pwd[4]<<24 | sys.pwd[5]<<16 	| sys.pwd[6]<<8 | sys.pwd[7];
	general_parameters[2]=sys.pwd[8]<<24|  sys.tdc;
	general_parameters[3]=sys.inmod<<24  | sys.cfm<<8 	| sys.csq_time;
	general_parameters[4]=sys.rxdl<<16   | sys.power_time;
   general_parameters[5]= sys.nband_flag<<8 ;
	general_parameters[6]=sys.stdc;
	general_parameters[11]=CH4_alarm_value <<16;
//	general_parameters[12]=sys.dns_timer<<16 |sys.dns_time<<8;
	
	for(uint8_t i=0,j=0;i<strlen((char*)user.deui);i=i+4,j++)
			general_parameters[7+j]=user.deui[i+0]<<24 | user.deui[i+1]<<16 | user.deui[i+2]<<8 | user.deui[i+3];
	
	for(uint8_t i=0,j=0;i<strlen((char*)user.apn);i=i+4,j++)
			general_parameters[18+j]=user.apn[i+0]<<24 | user.apn[i+1]<<16 | user.apn[i+2]<<8 | user.apn[i+3];
	
	for(uint8_t i=0,j=0;i<strlen((char*)user.dns_add);i=i+4,j++)
			general_parameters[13+j]=user.dns_add[i+0]<<24 | user.dns_add[i+1]<<16 | user.dns_add[i+2]<<8 | user.dns_add[i+3];

	for(uint8_t i=0,j=0;i<strlen((char*)user.imsi);i=i+4,j++)
			general_parameters[28+j]=user.imsi[i+0]<<24 | user.imsi[i+1]<<16 | user.imsi[i+2]<<8 | user.imsi[i+3];
			
	for(uint8_t i=0,j=0;i<strlen((char*)user.add);i=i+4,j++)
			servaddr_parameters[0+j]=user.add[i+0]<<24 | user.add[i+1]<<16 | user.add[i+2]<<8 | user.add[i+3];

	for(uint8_t i=0,j=0;i<strlen((char*)user.deviceid);i=i+4,j++)
			coap_parameters[j]=user.deviceid[i+0]<<24 | user.deviceid[i+1]<<16 | user.deviceid[i+2]<<8 | user.deviceid[i+3];
			
	for(uint8_t i=0,j=0;i<strlen((char*)user.uname);i=i+4,j++)
			mqtt_parameters_uname[j]=user.uname[i+0]<<24 | user.uname[i+1]<<16 | user.uname[i+2]<<8 | user.uname[i+3];
	
	for(uint8_t i=0,j=0;i<strlen((char*)user.pwd);i=i+4,j++)
			mqtt_parameters_pwd[j]=user.pwd[i+0]<<24 | user.pwd[i+1]<<16 | user.pwd[i+2]<<8 | user.pwd[i+3];
	
	for(uint8_t i=0,j=0;i<strlen((char*)user.client);i=i+4,j++)
			mqtt_parameters_client[j]=user.client[i+0]<<24 | user.client[i+1]<<16 | user.client[i+2]<<8 | user.client[i+3];
	
	for(uint8_t i=0,j=0;i<strlen((char*)user.pubtopic);i=i+4,j++)
			mqtt_parameters_pubtopic[j]=user.pubtopic[i+0]<<24 | user.pubtopic[i+1]<<16 | user.pubtopic[i+2]<<8 | user.pubtopic[i+3];
	
	for(uint8_t i=0,j=0;i<strlen((char*)user.subtopic);i=i+4,j++)
			mqtt_parameters_subtopic[j]=user.subtopic[i+0]<<24 | user.subtopic[i+1]<<16 | user.subtopic[i+2]<<8 | user.subtopic[i+3];
	
	FLASH_erase(FLASH_USER_START_ADDR_CONFIG,(FLASH_USER_END_ADDR - FLASH_USER_START_ADDR_CONFIG) / FLASH_PAGE_SIZE);
	FLASH_program(FLASH_USER_START_ADDR_CONFIG,general_parameters, sizeof(general_parameters)/4);
	FLASH_program(FLASH_USER_START_SERVADDR_ADD,servaddr_parameters, sizeof(servaddr_parameters)/4);
	FLASH_program(FLASH_USER_START_COAP,coap_parameters, sizeof(coap_parameters)/4);
	FLASH_program(FLASH_USER_START_MQTT_CLIENT,mqtt_parameters_client, sizeof(mqtt_parameters_client)/4);
	FLASH_program(FLASH_USER_START_MQTT_UNAME,mqtt_parameters_uname, sizeof(mqtt_parameters_uname)/4);
	FLASH_program(FLASH_USER_START_MQTT_PWD,mqtt_parameters_pwd, sizeof(mqtt_parameters_pwd)/4);
	FLASH_program(FLASH_USER_START_MQTT_PUBTOPIC,mqtt_parameters_pubtopic, sizeof(mqtt_parameters_pubtopic)/4);
	FLASH_program(FLASH_USER_START_MQTT_SUBTOPIC,mqtt_parameters_subtopic, sizeof(mqtt_parameters_subtopic)/4);
}

void config_Get(void)
{
	uint32_t add = FLASH_USER_START_ADDR_CONFIG;
	for(uint8_t i=0,j=0;i<3;i++,j=j+4)
	{
		uint32_t temp  = FLASH_read(add+i*4);
		sys.pwd[j] 	 = (temp>>24) & 0x000000FF;
		sys.pwd[j+1] 	 = (temp>>16) & 0x000000FF;
		sys.pwd[j+2] 	 = (temp>>8)  & 0x000000FF;
		sys.pwd[j+3] 		 = (temp)     & 0x000000FF;
	}
	if(strlen((char*)sys.pwd) == 0)
	{
		memcpy(sys.pwd,"123456789",9);
		sys.pwd_flag = 0;
	}
	else if(strlen((char*)sys.pwd)==1 && strchr((char*)sys.pwd,'0'))
	{
		sys.pwd_flag = 2;
	}
	
	sys.mod = FLASH_read(add+8) >>24;
	if(sys.mod != model1)
		sys.mod = model1;
	
	sys.tdc = FLASH_read(add+8)  & 0x00FFFFFF;
	if(sys.tdc == 0)
		sys.tdc = 21600;
	
	sys.inmod = FLASH_read(add+12)>>24;
	if(sys.inmod != '0' && sys.inmod != '1' && sys.inmod != '2' && sys.inmod != '3')
		sys.inmod = '0';
	EX_GPIO_Init(sys.inmod-0x30);
	
	sys.cfm = FLASH_read(add+12)>>8 & 0x000000FF;	
	if(sys.cfm != '0' && sys.cfm != '1')
		sys.cfm = '0';
	
	sys.power_time = FLASH_read(add+16)    & 0x0000FFFF;	
	if(sys.power_time == 0)
		sys.power_time = 40000;
	
	sys.rxdl       = FLASH_read(add+16)>>16& 0x0000FFFF;
	
	sys.stdc = FLASH_read(add+24);
	if(sys.stdc == 0)
		sys.stdc = 900;
	
	CH4_alarm_value = FLASH_read(add+44)>>16  & 0x0000FFFF;

	sys.nband_flag=FLASH_read(add+20)>>8&0xFF;
	if(sys.nband_flag!='0' && sys.nband_flag!='1')
		sys.nband_flag = '1';
	
	sys.csq_time = FLASH_read(add+12) &0xFF;
	if(sys.csq_time==0)
		sys.csq_time = 5;

	

	
	add = add+28;
	for(uint8_t i=0,j=0;i<4;i++,j=j+4)
	{
		uint32_t temp  = FLASH_read(add+i*4);
		user.deui[j] 	 = (temp>>24) & 0x000000FF;
		user.deui[j+1] = (temp>>16) & 0x000000FF;
		user.deui[j+2] = (temp>>8)  & 0x000000FF;
		user.deui[j+3] = (temp)     & 0x000000FF;
	}
	if(strlen((char*)user.deui) == 0)
	{
		sprintf((char*)user.deui, "%s", "NULL");
	}		
	
	add = FLASH_USER_START_ADDR_CONFIG + 0x04*18;
	for(uint8_t i=0,j=0;i<10;i++,j=j+4)
	{
		uint32_t temp  = FLASH_read(add+i*4);
		user.apn[j] 	 = (temp>>24) & 0x000000FF;
		user.apn[j+1] = (temp>>16) & 0x000000FF;
		user.apn[j+2] = (temp>>8)  & 0x000000FF;
		user.apn[j+3] = (temp)     & 0x000000FF;
	}
	if(strlen((char*)user.apn) == 0)
	{
		sprintf((char*)user.apn, "%s", "NULL");
	}
	
	add = FLASH_USER_START_ADDR_CONFIG + 0x04*28;
	for(uint8_t i=0,j=0;i<4;i++,j=j+4)
	{
		uint32_t temp  = FLASH_read(add+i*4);
		user.imsi[j] 	 = (temp>>24) & 0x000000FF;
		user.imsi[j+1] = (temp>>16) & 0x000000FF;
		user.imsi[j+2] = (temp>>8)  & 0x000000FF;
		user.imsi[j+3] = (temp)     & 0x000000FF;
	}
	
		add = FLASH_USER_START_ADDR_CONFIG + 0x04*13;
	for(uint8_t i=0,j=0;i<4;i++,j=j+4)
	{
		uint32_t temp  = FLASH_read(add+i*4);
		user.dns_add[j] 	 = (temp>>24) & 0x000000FF;
		user.dns_add[j+1] = (temp>>16) & 0x000000FF;
		user.dns_add[j+2] = (temp>>8)  & 0x000000FF;
		user.dns_add[j+3] = (temp)     & 0x000000FF;
	}
	if(strlen((char*)user.dns_add) == 0)
	{
		sprintf((char*)user.dns_add, "%s", "8.8.8.8,8.8.4.4");
	}
	
	add = FLASH_USER_START_SERVADDR_ADD;
	for(uint8_t i=0,j=0;i<18;i++,j=j+4)
	{
		uint32_t temp = FLASH_read(add+i*4);
		user.add[j] 	= (temp>>24) & 0x000000FF;
		user.add[j+1] = (temp>>16) & 0x000000FF;
		user.add[j+2] = (temp>>8)  & 0x000000FF;
		user.add[j+3] = (temp)     & 0x000000FF;
	}
	if(strlen((char*)user.add) == 0)
	{
		sprintf((char*)user.add, "%s", "NULL");
	}

	add = FLASH_USER_START_COAP;
	for(uint8_t i=0,j=0;i<4;i++,j=j+4)
	{
		uint32_t temp = FLASH_read(add+i*4);
		user.deviceid[j] 	= (temp>>24) & 0x000000FF;
		user.deviceid[j+1] = (temp>>16) & 0x000000FF;
		user.deviceid[j+2] = (temp>>8)  & 0x000000FF;
		user.deviceid[j+3] = (temp)     & 0x000000FF;
	}
	if(strlen((char*)user.deviceid) == 0)
	{
		sprintf((char*)user.deviceid, "%s", "NULL");
	}
	
	//mqtt-uname
	add = FLASH_USER_START_MQTT_UNAME;
	for(uint8_t i=0,j=0;i<32;i++,j=j+4)
	{
		uint32_t temp   = FLASH_read(add+i*4);
		user.uname[j] 	= (temp>>24) & 0x000000FF;
		user.uname[j+1] = (temp>>16) & 0x000000FF;
		user.uname[j+2] = (temp>>8)  & 0x000000FF;
		user.uname[j+3] = (temp)     & 0x000000FF;
	}
	if(strlen((char*)user.uname) == 0)
	{
		sprintf((char*)user.uname, "%s", "NULL");
	}
	
	//mqtt-pwd
	add = FLASH_USER_START_MQTT_PWD;
	for(uint8_t i=0,j=0;i<50;i++,j=j+4)
	{
		uint32_t temp = FLASH_read(add+i*4);
		user.pwd[j] 	= (temp>>24) & 0x000000FF;
		user.pwd[j+1] = (temp>>16) & 0x000000FF;
		user.pwd[j+2] = (temp>>8)  & 0x000000FF;
		user.pwd[j+3] = (temp)     & 0x000000FF;
	}
	if(strlen((char*)user.pwd) == 0)
	{
		sprintf((char*)user.pwd, "%s", "NULL");
	}

	//mqtt-client
	add = FLASH_USER_START_MQTT_CLIENT;
	for(uint8_t i=0,j=0;i<32;i++,j=j+4)
	{
		uint32_t temp    = FLASH_read(add+i*4);		
		user.client[j] 	 = (temp>>24) & 0x000000FF;
		user.client[j+1] = (temp>>16) & 0x000000FF;
		user.client[j+2] = (temp>>8)  & 0x000000FF;
		user.client[j+3] = (temp)     & 0x000000FF;
	}
	if(strlen((char*)user.client) == 0)
	{
		sprintf((char*)user.client, "%s", "NULL");
	}
	//mqtt-pubtopic
	add = FLASH_USER_START_MQTT_PUBTOPIC;
	for(uint8_t i=0,j=0;i<32;i++,j=j+4)
	{
		uint32_t temp      = FLASH_read(add+i*4);		
		user.pubtopic[j] 	 = (temp>>24) & 0x000000FF;
		user.pubtopic[j+1] = (temp>>16) & 0x000000FF;
		user.pubtopic[j+2] = (temp>>8)  & 0x000000FF;
		user.pubtopic[j+3] = (temp)     & 0x000000FF;
	}
	sprintf((char*)user.pubtopic, "$sys/%s/%s/dp/post/json",user.uname,user.client );
	//mqtt-subtopic
	add = FLASH_USER_START_MQTT_SUBTOPIC;
	for(uint8_t i=0,j=0;i<32;i++,j=j+4)
	{
		uint32_t temp      = FLASH_read(add+i*4);		
		user.subtopic[j] 	 = (temp>>24) & 0x000000FF;
		user.subtopic[j+1] = (temp>>16) & 0x000000FF;
		user.subtopic[j+2] = (temp>>8)  & 0x000000FF;
		user.subtopic[j+3] = (temp)     & 0x000000FF;
	}
		sprintf((char*)user.subtopic, "$sys/%s/%s/cmd/#",user.uname,user.client);
}
