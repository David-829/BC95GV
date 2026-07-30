#include "common.h"
#include "nbInit.h"
#include "gpio.h"
#include "time.h"
#include <time.h>
static uint8_t sys_pwd[10]={0};
static char sensor_data[2500]={0};
uint8_t alarm_flags=0;
float hum_value=0.0;
float tem_value=0.0;
extern int8_t SHT31tempMIN,SHT31tempMAX;
extern uint8_t SHT31humMIN,SHT31humMAX;
uint8_t SHT31_flags=1;
SYSTEM sys    = {.pwd=sys_pwd};
SENSOR sensor ={.data=sensor_data};
USER user={0};
uint8_t sensoralarm_flags=0;
uint16_t tem_store,hum_store=0;
extern uint8_t 	bc35tobc95_flags;
void product_information_print(void)
{
	printf("\r\nDRAGINO N95S31 NB-IoT Temperature & Humidity SensorManual\r\n"
										"Image Version: "AT_VERSION_STRING "\r\n"
										"NB-IoT Stack : "stack	 "\r\n"
	                  "Protocol in Used: ");
	if(sys.protocol == COAP_PRO)
		printf("COAP\r\n");
	else if(sys.protocol == UDP_PRO)
		printf("UDP\r\n");
	else if(sys.protocol == MQTT_PRO)
		printf("MQTT\r\n");
	else if(sys.protocol == TCP_PRO)
		printf("TCP\r\n");
}

void reboot_information_print(void)
{
	user_main_debug("reboot flag :0x%04X",RCC->CSR);					//Print register
//__HAL_RCC_GET_FLAG(RCC->CSR);
	
	/*Determine and print the reason for restart*/
	if(RCC->CSR & ((uint32_t)1<<31))
		user_main_printf("reboot error:Low-power!");						//Low power management
	else if(RCC->CSR & ((uint32_t)1<<30))
		user_main_printf("reboot error:Window watchdog!");			//Window watchdog
	else if(RCC->CSR & ((uint32_t)1<<29))
		user_main_printf("reboot error:Independent watchdog!");	//Independent watchdog
	else if(RCC->CSR & ((uint32_t)1<<28))
		user_main_printf("reboot error:Software!");							//Software reset
	else if(RCC->CSR & ((uint32_t)1<<27))
		user_main_printf("reboot error:POR/PDR!");							//por/pdr reset
	else if(RCC->CSR & ((uint32_t)1<<26))
		user_main_printf("reboot error:NRST!");									//NRST pin reset
	else if(RCC->CSR & ((uint32_t)1<<25))
		user_main_printf("reboot error:BOR!");									//Software writes to clear the RMVF bit
	
	__HAL_RCC_CLEAR_RESET_FLAGS(); 														//Clear flag
}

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
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = GPIO_PIN_12;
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
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = GPIO_PIN_12;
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
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = GPIO_PIN_12;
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
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = GPIO_PIN_12;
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

void led_on(uint16_t time)
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_8,GPIO_PIN_SET);
	HAL_Delay(time);

	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_8,GPIO_PIN_RESET);
	HAL_Delay(100);
}

uint8_t i2c_device_detection(void)
{
#ifdef SHT2x	
	if(sht2x_Detect() == 1)
	{
		user_main_printf("Use Sensor is SHT2x");
			SHT31_flags=1;
		for(uint8_t i=0;i<8;i++)
		{
			HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
			HAL_Delay(100);
		}
		return 1;
	}
#elif SHT3x	
	if(sht3x_Detect() == 1)
	{
		user_main_printf("Use Sensor is SHT3x");
		SHT31_flags=2;
		for(uint8_t i=0;i<8;i++)
		{
			HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
			HAL_Delay(100);
		}
		return 1;
	}
#endif
	
	user_main_printf("No I2C device detected");
	return 0;
}

void txPayLoadDeal(SENSOR* Sensor)
{	
	memset(Sensor->data,0,sizeof((char*)Sensor->data));
	Sensor->data_len = 0;
	Sensor->singal = nb.singal;
	Sensor->humSHT = 0;
	Sensor->temSHT = 0;
	Sensor->batteryLevel_mV = getVoltage();
	
	#ifdef SHT2x
			sht20Data();
#elif SHT3x
			sht31Data();
#endif
	
	strcat(Sensor->data,(char*)"{\"imei\":\"");
	for(int i=0;i<strlen((char*)user.deui);i++)
	sprintf(Sensor->data+strlen(Sensor->data), "%c",  user.deui[i]);
	strcat(Sensor->data,(char*)"\"");	
		sprintf(Sensor->data+strlen(Sensor->data), ",\n\r\"tem\":%.2f,\"hum\":%.2f,\"bat\":%.2f,\"signal\":%d",tem_value,hum_value,Sensor->batteryLevel_mV/1000.0,nb.singal);	
	
		int num = sys.sht_seq;
   	int16_t tem_log,hum_log;
		time_t rawtime;
		struct tm *info;
		strcat(Sensor->data,(char*)",\n\r\"data\": [");
		for(uint8_t i=0;i<sys.sht_noud;i++)
		{
			num--;
			if(num<0)
				num=32+num;
			uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+num*0x04);		
	    rawtime = r_time;	
      info = localtime( &rawtime );			
      char mini[80];
			memset(mini,0,sizeof(mini));
			strftime(mini, 80, "%Y-%m-%dT%H:%M:%SZ", info);
			sprintf(mini,"%s",mini);	
		  for(uint8_t k=0;k<sizeof(mini);k++)
     {			
		  if (mini[k] == ' ')
        mini[k] = '/';	
      else if (mini[k] == '\n')		
        mini[k] = '\0';				
	   }			
			uint32_t r_sht_data=*(__IO uint32_t *)(EEPROM_SHT_START_ADD+num*0x04);
				tem_log = ((r_sht_data>>16)&0xFFFF);
			  hum_log = (r_sht_data&0xFFFF);	
		 sprintf(Sensor->data+strlen(Sensor->data),"\n{\"ts\":\"%s\",\"tem\":%.2f,\"hum\":%.2f},",mini,(float)tem_log/10.0,(float)hum_log/10.0);	
		}		
		sprintf(Sensor->data+strlen(Sensor->data)-1,"]\n\r}");	
		if(strlen(Sensor->data)%2!=0)
			strcat(Sensor->data,(char*)"\n");		 
		
		
	Sensor->data_len = strlen(Sensor->data)/2;
	
	if(sys.protocol == COAP_PRO&&bc35tobc95_flags==0)
		{
		Sensor->data[strlen(Sensor->data)]=0x1A;
		Sensor->data_len = Sensor->data_len*2+1;
		}
	if(sys.protocol == MQTT_PRO)
	{
		Sensor->data[strlen(Sensor->data)]=0x1A;
		Sensor->data_len = Sensor->data_len*2+1;
	}
	
	user_main_debug("Sensor->data:%s",Sensor->data);
	user_main_debug("Sensor->data_len:%d",Sensor->data_len);
	Sensor->exit_state = 0;
	sys.exit_flag = 0;
}

void txPayLoadDeal2(SENSOR* Sensor)
{	
	memset(Sensor->data,0,sizeof((char*)Sensor->data));
	Sensor->batteryLevel_mV = getVoltage();
	
	Sensor->temDs18b20_1 = (int)(DS18B20_GetTemp_SkipRom(1)*10);
	Sensor->adc0 = ADCModel(ADC_CHANNEL_0);
		
#ifdef SHT2x
			sht20Data();
#elif SHT3x
			sht31Data();
#endif

}

/**
	* @brief  Processing received data 
  * @param  Instruction parameter
  * @retval None
  */
void rxPayLoadDeal(char* payload)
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
				if(tdc >= 60 && tdc <= 0xFFFFFF)
				{
					sys.tdc = tdc;
					config_Set();
				}
			}
			break;
		case 0x04:
			if(dataCom_len == 2 && dataCom[1] == 0xFF)
				NVIC_SystemReset();
			break;
		case 0x06:
			if(dataCom_len == 4 && (dataCom[3]<=3))
			{
				sys.inmod = dataCom[3]+0x30;
				EX_GPIO_Init(sys.inmod-0x30);
				config_Set();
			}			
			break;
		default:
			printf("Downstream parameter error\n");
			break;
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



void watch_SHT(void)
{
	if(((SHT31humMIN!=SHT31humMAX)||(SHT31tempMIN!=SHT31tempMAX))&&(SHT31_flags==2))
	{
		if((SHT31humMIN!=0)&&(SHT31humMAX!=0))
		{
			if(hum_value<=SHT31humMIN)
			{
				alarm_flags=1;	
			}
			else if(hum_value>=SHT31humMAX)
			{
				alarm_flags=1;	
			}
		}
		else if((SHT31humMIN!=0)&&(SHT31humMAX==0)&&(hum_value<=SHT31humMIN))
		{
			  alarm_flags=1;
		}
		else if((SHT31humMAX!=0)&&(SHT31humMIN==0)&&(hum_value>=SHT31humMAX))
		{
			  alarm_flags=1;
		}	

		if((SHT31tempMIN!=0)&&(SHT31tempMAX!=0))
		{
			if(tem_value <=SHT31tempMIN)
			{
				alarm_flags=1;	
			}
			else if(tem_value >=SHT31tempMAX)
			{
				alarm_flags=1;	
			}
		}
		else if((SHT31tempMIN!=0)&&(SHT31tempMAX==0)&&(tem_value <=SHT31tempMIN))
		{
			  alarm_flags=1;
		}
		else if((SHT31tempMAX!=0)&&(SHT31tempMIN==0)&&(tem_value >=SHT31tempMAX))
		{
			  alarm_flags=1;
		}			
	}		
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

uint8_t is_ipv6_addr(char *ip)
{
	if (ip == NULL || ip[0] == '\0' || strstr(ip,"NULL")!=NULL) 
		return 2;//Parameter error 
	
	char *p=strrchr(ip,',');	
	if(p==NULL)
		return 2;//Parameter error 
	
	char add_buf[60]={0};
	memcpy(add_buf,ip,p-(char*)user.add);	
	
	int len=strlen(add_buf);
	int count=0;
	for(int i=0;i<len;i++)
	{
	  if(add_buf[i]==':')
		{
		   count++;
			continue;
		}
		if((add_buf[i] >='0' && add_buf[i] <='9') || (add_buf[i] >='a' && add_buf[i] <='f') || (add_buf[i] >='A' && add_buf[i] <='F'))
			continue;
		else
			return 0;
	}
 if(count==7)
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
void shtDataINIT(void)
{
	sys.sht_seq = 0;
	for(uint8_t i=0;i<32;i++)
	{
		uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+i*0x04);
		if(r_time==0)
		{
			sys.sht_seq = i;
			return;
		}
	}
	
	for(uint8_t i=0;i<32;i++)
	{
		uint32_t r_time_1=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+i*0x04);
		uint32_t r_time_2=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+(i+1)*0x04);
		if(r_time_1 >= r_time_2)
		{
			sys.sht_seq = i+1;
			return;
		}
	}
}

void shtDataWrite(void)
{	
	if(sys.sht_seq>=32)
		sys.sht_seq = 0;
	uint32_t w_sht_data=tem_store<<16 | hum_store;	
	user_main_debug("w_sht_data:%x",w_sht_data);
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_SHT_START_ADD +sys.sht_seq * 0x04,w_sht_data);
	HAL_FLASHEx_DATAEEPROM_Lock();
	
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_TIME_START_ADD+sys.sht_seq * 0x04,sensor.time_stamp);
	HAL_FLASHEx_DATAEEPROM_Lock();
	
	sys.sht_seq++;	
}

void shtDataClear(void)
{	
	sys.sht_seq=0;
	HAL_FLASHEx_DATAEEPROM_Unlock();
	for(uint8_t i=0;i<32;i++)
	{
		HAL_FLASHEx_DATAEEPROM_Erase(EEPROM_SHT_START_ADD + i * 0x04);
		HAL_FLASHEx_DATAEEPROM_Erase(EEPROM_TIME_START_ADD+ i * 0x04);		
	}
	HAL_FLASHEx_DATAEEPROM_Lock();
}

void shtDataPrint(void)
{	
	uint8_t num = sys.sht_seq;
	for(uint8_t i=0;i<32;i++)
	{
		if(num>=32)
			num = 0;
		uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+num*0x04);
		
		if(r_time!=0)
		{		
			int16_t tem=0,hum=0;
			uint32_t r_sht_data=*(__IO uint32_t *)(EEPROM_SHT_START_ADD+num*0x04);
			user_main_debug("r_sht_data:%x",r_sht_data);
//			if(((r_sht_data>>16) & 0xF000) == 0xF000)
//				tem = ((r_sht_data>>16)&0xFFFF);
//			else
				tem = ((r_sht_data>>16)&0xFFFF);
			hum = (r_sht_data&0xFFFF);
			printf("%.2f    %.2f	 ",(float)tem/10.0,(float)hum/10.0);
			GetTime(r_time);			
		}
		num++;
	}
}