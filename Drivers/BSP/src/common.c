#include "common.h"
#include "nbInit.h"
#include "time.h"
#include <time.h>
static uint8_t sys_pwd[10]={0};
static char sensor_data[800]={0};
float hum_value=0.0;
float tem_value=0.0;
uint16_t ch4_value=0;
extern uint16_t CH4_alarm_value;
extern bool  CH4_Status;
extern bool  door_Status;
extern __IO bool ble_sleep_flags;
SYSTEM sys    = {.pwd=sys_pwd};
SENSOR sensor ={.data=sensor_data};
USER user={0};
uint16_t ch4_store=0;
extern uint8_t at_downlink_flag;
static char at_downlink_data[220]={0};
extern uint8_t rxbuf_u1;
extern TimerEvent_t greenflash_timer;
uint8_t debugss=0;
void product_information_print(void)
{
	printf("\r\nLiFY_CH4_01\r\n"
										"Image Version: "AT_VERSION_STRING "\r\n"
	                  "Protocol in Used: ");
		printf("MQTT\r\n");
		printf("Device Name=%s\r\n",user.client);
	  printf("Device ID=%s\r\n",user.deviceid);
	  printf("Product ID= %s\r\n",user.uname);
		printf("AuthInfo= %s\r\n",user.pwd);
		printf("Server IP & PORT= %s\r\n",user.add);
		printf("BAT= %.2fV\r\n",getVoltage()/1000.0);	
		printf("TDC, STDC= %d,%d\r\n",sys.tdc,sys.stdc);
if(debugss ==1)
	{
	  printf("dragino_6601_ota\r\n");
	}	
}

//void reboot_information_print(void)
//{
//	user_main_debug("reboot flag :0x%04X",RCC->CSR);					//Print register
////__HAL_RCC_GET_FLAG(RCC->CSR);
//	
//	/*Determine and print the reason for restart*/
//	if(RCC->CSR & ((uint32_t)1<<31))
//		user_main_printf("reboot error:Low-power!");						//Low power management
//	else if(RCC->CSR & ((uint32_t)1<<30))
//		user_main_printf("reboot error:Window watchdog!");			//Window watchdog
//	else if(RCC->CSR & ((uint32_t)1<<29))
//		user_main_printf("reboot error:Independent watchdog!");	//Independent watchdog
//	else if(RCC->CSR & ((uint32_t)1<<28))
//		user_main_printf("reboot error:Software!");							//Software reset
//	else if(RCC->CSR & ((uint32_t)1<<27))
//		user_main_printf("reboot error:POR/PDR!");							//por/pdr reset
//	else if(RCC->CSR & ((uint32_t)1<<26))
//		user_main_printf("reboot error:NRST!");									//NRST pin reset
//	else if(RCC->CSR & ((uint32_t)1<<25))
//		user_main_printf("reboot error:BOR!");									//Software writes to clear the RMVF bit
//	
//	__HAL_RCC_CLEAR_RESET_FLAGS(); 														//Clear flag
//}

void EX_GPIO_Init(uint8_t state)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	if(state == 0)
	{
		__HAL_RCC_GPIOA_CLK_ENABLE();
		__HAL_RCC_GPIOB_CLK_ENABLE();
		GPIO_InitStruct.Pin = GPIO_PIN_14;
		GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = GPIO_PIN_4;
		GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	}
	else if(state == 1)
	{
		__HAL_RCC_GPIOA_CLK_ENABLE();
		__HAL_RCC_GPIOB_CLK_ENABLE();
		GPIO_InitStruct.Pin = GPIO_PIN_14;
		GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = GPIO_PIN_4;
		GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);		
	}
	else if(state == 2)
	{
		__HAL_RCC_GPIOA_CLK_ENABLE();
		__HAL_RCC_GPIOB_CLK_ENABLE();
		GPIO_InitStruct.Pin = GPIO_PIN_14;
		GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = GPIO_PIN_4;
		GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);		
	}
	else if(state == 3)
  {
		__HAL_RCC_GPIOA_CLK_ENABLE();
		__HAL_RCC_GPIOB_CLK_ENABLE();
		GPIO_InitStruct.Pin = GPIO_PIN_14;
		GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = GPIO_PIN_4;
		GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);	
		
	}
	
	if(state!=0)
	{
		HAL_NVIC_SetPriority(EXTI4_15_IRQn, 2, 0);
		HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);
	}
}

void led_on_green(uint16_t time)
{
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_GREEN_STATUS,GPIO_PIN_SET);
	HAL_Delay(time);
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_GREEN_STATUS,GPIO_PIN_RESET);
}

void led_on_blue(uint16_t time)
{
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_BLUE_STATUS,GPIO_PIN_SET);
	HAL_Delay(time);
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_BLUE_STATUS,GPIO_PIN_RESET);
}

void led_on_blue_yellow(uint16_t time)
{
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_BLUE_STATUS,GPIO_PIN_SET);
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_YELLOW_STATUS,GPIO_PIN_SET);
	HAL_Delay(time);
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_BLUE_STATUS,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_YELLOW_STATUS,GPIO_PIN_RESET);
}

void led_on_yellow(uint16_t time)
{
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_YELLOW_STATUS,GPIO_PIN_SET);
	HAL_Delay(time);
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_YELLOW_STATUS,GPIO_PIN_RESET);
}

void led_on_red()
{
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_RED_STATUS,GPIO_PIN_SET);

}

void led_off_red()
{
	HAL_GPIO_WritePin(LED_RGB_PORT_STATUS,LED_RED_STATUS,GPIO_PIN_RESET);
}

void led_on_bat()
{
	uint16_t battery_status = getVoltage();
  if(battery_status >= 3200)
	{
	 HAL_GPIO_WritePin(LED_RGB_PORT_BAT,LED_GREEN_BAT,GPIO_PIN_SET);		
	 HAL_GPIO_WritePin(LED_RGB_PORT_BAT,LED_BLUE_BAT,GPIO_PIN_SET);	
	 HAL_GPIO_WritePin(LED_RGB_PORT_BAT,LED_YELLOW_BAT,GPIO_PIN_SET);	
	 HAL_GPIO_WritePin(LED_RGB_PORT_BAT,LED_RED_BAT,GPIO_PIN_SET);	
	}
	else if(battery_status >= 3000)
	{	
	 HAL_GPIO_WritePin(LED_RGB_PORT_BAT,LED_BLUE_BAT,GPIO_PIN_SET);	
	 HAL_GPIO_WritePin(LED_RGB_PORT_BAT,LED_YELLOW_BAT,GPIO_PIN_SET);	
	 HAL_GPIO_WritePin(LED_RGB_PORT_BAT,LED_RED_BAT,GPIO_PIN_SET);			
	}
	else if(battery_status >= 2800)
	{
	 HAL_GPIO_WritePin(LED_RGB_PORT_BAT,LED_YELLOW_BAT,GPIO_PIN_SET);	
	 HAL_GPIO_WritePin(LED_RGB_PORT_BAT,LED_RED_BAT,GPIO_PIN_SET);		
	}
	else
	{
	 HAL_GPIO_WritePin(LED_RGB_PORT_BAT,LED_RED_BAT,GPIO_PIN_SET);		
	}		
}

void led_off_bat()
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_8,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_13,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_9,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_10,GPIO_PIN_RESET);	
}

void get_sensor_data(void)
{
	HAL_IWDG_Refresh(&hiwdg);
	HAL_UART_Receive_IT(&huart5,(uint8_t*)&rxbuf_u1,RXSIZE);
	HAL_GPIO_WritePin(Power_5v_GPIO_Port,Power_5v_Pin,GPIO_PIN_RESET);//Enable 5v power supply
	HAL_Delay(sys.power_time);
	CH4_Init(MAX3485ESA_IoInit);
	CH4_getData();
	CH4_DeInit(MAX3485ESA_DeInit);
	HAL_GPIO_WritePin(Power_5v_GPIO_Port,Power_5v_Pin,GPIO_PIN_SET);//Disable 5v power supply
}

void txPayLoadDeal(SENSOR* Sensor)
{	
	if(ble_sleep_flags==1)
	{
		if((HAL_GPIO_ReadPin(DX_BT24_STATUS_PORT,DX_BT24_LINK_PIN)==1)||(HAL_GPIO_ReadPin(DX_BT24_STATUS_PORT,DX_BT24_WORK_PIN)==1))
		{
			HAL_Delay(50);					
			printf("AT+PWRM2\r\n");			
		}
	}	
	memset(Sensor->data,0,sizeof((char*)Sensor->data));
	Sensor->data_len = 0;
	Sensor->singal = nb.singal;
	Sensor->ch4_data = ch4_value;
	Sensor->batteryLevel_mV = getVoltage();
	
	strcat(Sensor->data,"{\"id\":123,");
	strcat(Sensor->data,"\"dp\":{");
  strcat(Sensor->data,"\"data\":[{");
	strcat(Sensor->data,"\"v\":{");		
	strcat(Sensor->data,"\"bat\":");
	sprintf(Sensor->data+strlen(Sensor->data),"%.2f",(float)(Sensor->batteryLevel_mV/1000.0));

	strcat(Sensor->data,",\"ch4\":");
	sprintf(Sensor->data+strlen(Sensor->data),"%d",Sensor->ch4_data);

	strcat(Sensor->data,",\"temperature\":");
	sprintf(Sensor->data+strlen(Sensor->data),"%.2f",Sensor->temSHT);

	strcat(Sensor->data,",\"humidity\":");
	sprintf(Sensor->data+strlen(Sensor->data),"%.2f",Sensor->humSHT);
	
	strcat(Sensor->data,",\"csq\":");
	sprintf(Sensor->data+strlen(Sensor->data),"%d",Sensor->singal);

	strcat(Sensor->data,",\"relay\":");
	sprintf(Sensor->data+strlen(Sensor->data),"%d",sys.power_time);
	
	strcat(Sensor->data,",\"tdc\":");
	sprintf(Sensor->data+strlen(Sensor->data),"%d",sys.tdc);

	strcat(Sensor->data,",\"stdc\":");
	sprintf(Sensor->data+strlen(Sensor->data),"%d",sys.stdc);

	strcat(Sensor->data,",\"status\":");
	sprintf(Sensor->data+strlen(Sensor->data),"\"%d\"",CH4_Status);	

	strcat(Sensor->data,",\"doorStatus\":");
//	sprintf(Sensor->data+strlen(Sensor->data),"\"%d\"",HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7));	
	sprintf(Sensor->data+strlen(Sensor->data),"\"%d\"",door_Status);	
	
	strcat(Sensor->data,",\"deviceName\":");
	sprintf(Sensor->data+strlen(Sensor->data),"\"%s\"",user.client);		

	strcat(Sensor->data,",\"deviceId\":");
	sprintf(Sensor->data+strlen(Sensor->data),"\"%s\"",user.deviceid);	
	
	strcat(Sensor->data,",\"createdAt\":");
			time_t rawtime;
			struct tm *info;
	    rawtime = sensor.time_stamp+28800;		
      info = localtime( &rawtime );			
      char mini[80];
			strftime(mini, 80, "%Y/%m/%d %H:%M:%S", info);
	sprintf(Sensor->data+strlen(Sensor->data),"\"%s\"",mini);		
	strcat(Sensor->data,",}}],}");	

		if(strlen(Sensor->data)%2==0)
			strcat(Sensor->data,(char*)"\n");
		
	strcat(Sensor->data,"}");				
	Sensor->data_len = strlen(Sensor->data)/2;

	Sensor->data[strlen(Sensor->data)]=0x1A;
	Sensor->data_len = Sensor->data_len*2+1;
	
	user_main_debug("Sensor->data:%s",Sensor->data);
	user_main_debug("Sensor->data_len:%d",Sensor->data_len);
	Sensor->exit_state = 0;
}

void txPayLoadDeal2(SENSOR* Sensor)
{	
	memset(Sensor->data,0,sizeof((char*)Sensor->data));
	Sensor->batteryLevel_mV = getVoltage();;
	sht31Data();
	get_sensor_data();
	CH4_Data_processing(0);

}

/**
	* @brief  Processing received data 
  * @param  Instruction parameter
  * @retval None
  */
void rxPayLoadDeal(char* payload)
{
		if(at_downlink_flag==1)
	{
		at_downlink_flag=0;
		memset(at_downlink_data,0,220);		
	  char* pos_start  = strchr((char*)payload,'{');
	  char* pos_end    = strchr(pos_start,'}');	
	  memcpy(at_downlink_data,&nb.usart.data[pos_start-((char*)nb.usart.data)+1],(pos_end-pos_start-1));		
		memset(user.add,0,sizeof(user.add));
	  memcpy(user.add,at_downlink_data,strlen(at_downlink_data));			
		config_Set();	
	}
	else
	{
	uint8_t dataCom[10]={0};
	rtrim((char*)payload);
	StrToHex((char*)dataCom,payload,strlen(payload));
	uint8_t dataCom_len = strlen(payload)/2;
	user_main_debug("dataCom_len:%d",dataCom_len);
	
	switch(dataCom[0])
	{
		case 0x01:
			if(dataCom_len == 4)
			{
				int tdc=( dataCom[1]<<16 | dataCom[2]<<8 | dataCom[3] );
				if(tdc-(sys.power_time/1000)-60>=60)
				{
					sys.tdc = tdc;
					config_Set();
				}
			}
			break;
		case 0x02:
			if(dataCom_len == 4)
			{
				int stdc=( dataCom[1]<<16 | dataCom[2]<<8 | dataCom[3] );
				if(stdc-(sys.power_time/1000)-60>=60)
				{
					sys.stdc = stdc;
					config_Set();
				}
			}
			break;
		case 0x03:
			if(dataCom_len == 7)
			{
				int tdc=( dataCom[1]<<16 | dataCom[2]<<8 | dataCom[3] );
				int stdc=( dataCom[4]<<16 | dataCom[5]<<8 | dataCom[6] );
					if((tdc-(sys.power_time/1000)-60>=60) && (stdc-(sys.power_time/1000)-60>=60))
				{
					sys.tdc = tdc;
					sys.stdc = stdc;
					config_Set();
				}
			}
			break;
		case 0x04:
			if(dataCom_len == 3)
			{
				uint16_t ch4_temp=( dataCom[1]<<8 | dataCom[2] );
				CH4_alarm_value=ch4_temp;
				config_Set();
			}
			break;
		case 0x05:
			if(dataCom_len == 3)
			{
				uint16_t power_time=( dataCom[1]<<8 | dataCom[2] );
				sys.power_time = power_time;
				config_Set();
			}			
			break;			
		default:
			printf("Downstream parameter error\n");
			break;
	}
 }	
}

/**
	* @brief  Processing version number 
  * @param  NULL
  * @retval None
  */
uint16_t string_touint(void)
{
	char *p;	
	uint8_t chanum=0;	
	uint16_t versi;
	char version[8]="";
	p=AT_VERSION_STRING;
	
	while(*p++!='\0')
	{
		if(*p>='0'&&*p<='9')
		{
			version[chanum++]=*p;
		}		 
	}
	versi=atoi(version);
	return versi;
}

void new_firmware_update(void)
{
	uint16_t update_flags,r_config;
	r_config=*(__IO uint16_t *)EEPROM_USER_START_ADD;
  if(r_config!=string_touint())
	{
		update_flags = string_touint();
		HAL_FLASHEx_DATAEEPROM_Unlock();
		HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_HALFWORD,EEPROM_USER_START_ADD,update_flags);//store hardversion
		HAL_FLASHEx_DATAEEPROM_Lock();
		at_fdr_run(NULL);
	}
}
void StrToHex(char *pbDest, char *pszSrc, int nLen)
{
	char h1, h2;
	char s1, s2;
	for (int i = 0; i < nLen; i++)
	{
		h1 = pszSrc[2 * i];
		h2 = pszSrc[2 * i + 1];
 
		s1 = toupper(h1) - 0x30;
		if (s1 > 9)
			s1 -= 7;
 
		s2 = toupper(h2) - 0x30;
		if (s2 > 9)
			s2 -= 7;
 
		pbDest[i] = s1 * 16 + s2;
	}
}

int hexToint(char *str)
{  
	int i;  
	int n = 0;  
	if (str[0] == '0' && (str[1]=='x' || str[1]=='X'))   
		i = 2;   
	else  
		i = 0;  
	for (; (str[i] >= '0' && str[i] <= '9') || (str[i] >= 'a' && str[i] <= 'z') || (str[i] >='A' && str[i] <= 'Z');++i)  
	{  
		if (tolower(str[i]) > '9')
			n = 16 * n + (10 + tolower(str[i]) - 'a');  
		else  
			n = 16 * n + (tolower(str[i]) - '0');  
	}
	return n;  
}

int countchar(char *str,char a)
{
    int n=0;
    int i = 0;
    while(*(str+i)!='\0')
    {
        if(*(str+i) == a)
            n++;
        i++;
    }
    return n;
}

uint8_t is_ipv4_addr(char *ip)
{
	if (ip == NULL || ip[0] == '\0' || strstr(ip,"NULL")!=NULL) 
		return 2;//Parameter error 
	
	char *p=strrchr(ip,',');	
	if(p==NULL)
		return 2;//Parameter error 
	
	char add_buf[50]={0};
	memcpy(add_buf,ip,p-(char*)user.add);
	
	for (uint8_t i = 0, count = 0; i < strlen(add_buf); i++) 
	{
		if ((add_buf[i] != '.') && (add_buf[i] < '0' || add_buf[i] > '9')) 
		{
			return 0;
		}
		if (add_buf[i] == '.')
		{
			count++;
			if (count > 3) 
			{
				return 0;
			}
		}
	}
	
	return 1;
}
char* Int2String(int num,char *str)
{
    int i = 0;
    if(num<0)
    {
        num = -num;
        str[i++] = '-';
    } 
    do
    {
        str[i++] = num%10+48;
        num /= 10;  
    }while(num);
    
    str[i] = '\0';
    
    int j = 0;
    if(str[0]=='-')
    {
        j = 1;
        ++i;
    }
    for(;j<i/2;j++)
    {
        str[j] = str[j] + str[i-1-j];
        str[i-1-j] = str[j] - str[i-1-j];
        str[j] = str[j] - str[i-1-j];
    } 
    return str; 
}