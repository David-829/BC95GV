#include "common.h"
#include "nbInit.h"

static uint8_t sys_pwd[10]={0};
static char sensor_data[1000]={0};
static uint32_t last_pulse_temp[2];
SYSTEM sys    = {.pwd=sys_pwd};
SENSOR sensor ={.data=sensor_data};
USER user={0};
uint8_t sensoralarm_flags=0;
uint16_t tem_store,hum_store=0;
uint8_t door_record_status=0;
extern uint8_t 	bc35tobc95_flags;
extern bool add_alarm_bit_to_buff[2];
extern uint32_t current_door_open_time[2],door_open_duration[2];
extern uint32_t door_times[2];  
extern uint8_t count_mode;
extern uint8_t trrig_channel;
extern bool TDC_clear_count_flag;
void product_information_print(void)
{
	printf("\r\nDRAGINO NDS03A NB-IoT Sensor\r\n"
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
	__HAL_RCC_GPIOB_CLK_ENABLE();
	
	GPIO_InitStruct.Pin = GPIO_PIN_14;
	if(state == 0)
	{
		GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
	}
	else if(state == 1)
	{
		GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
	}
	else if(state == 2)
	{
		GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
	}
	else if(state == 3)
  {
		GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
	}
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);	
	
	if(state!=0)
	{
		HAL_NVIC_SetPriority(EXTI4_15_IRQn, 2, 0);
		HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);
	}

	if(trrig_channel==2)
	{	
	 EX_GPIO_Init15(1);
	}
	else
	{
	 EX_GPIO_Init15(0);	
	}
}

void EX_GPIO_Init15(uint8_t state)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	__HAL_RCC_GPIOB_CLK_ENABLE();
	
	GPIO_InitStruct.Pin = GPIO_PIN_15;
	if(state == 0)
	{
		GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
	}
	else if(state == 1)
	{
		GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
	}
	else if(state == 2)
	{
		GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
	}
	else if(state == 3)
  {
		GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
	}
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);	
	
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

uint8_t check_sensor(void)
{
	uint8_t pin_sttaus;
	pin_sttaus=(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_14))&0x01;
	return pin_sttaus;
}

void txPayLoadDeal(SENSOR* Sensor)
{	
	memset(Sensor->data,0,sizeof((char*)Sensor->data));
	Sensor->data_len = 0;
	Sensor->singal = nb.singal;
	Sensor->batteryLevel_mV = getVoltage();
	Sensor->alarm_status=add_alarm_bit_to_buff[0];	
	Sensor->pb15_alarm_status=add_alarm_bit_to_buff[1];	
//  BSP_sensor_Read(&sensor);
	sprintf(Sensor->data+strlen(Sensor->data), "%c", 'f');
	for(int i=0;i<strlen((char*)user.deui);i++)
		sprintf(Sensor->data+strlen(Sensor->data), "%c",  user.deui[i]);

	sprintf(Sensor->data+strlen(Sensor->data), "%.4x",  string_touint());
	sprintf(Sensor->data+strlen(Sensor->data), "%.4x", Sensor->batteryLevel_mV);
	sprintf(Sensor->data+strlen(Sensor->data), "%.2x", Sensor->singal);
	sprintf(Sensor->data+strlen(Sensor->data), "%.2x", sys.mod-0x30);

	sprintf(Sensor->data+strlen(Sensor->data), "%.2x", Sensor->level_status);	
	sprintf(Sensor->data+strlen(Sensor->data), "%.2x", Sensor->alarm_status);
	sprintf(Sensor->data+strlen(Sensor->data), "%.6x", Sensor->pb14_door_open_num);
	sprintf(Sensor->data+strlen(Sensor->data), "%.6x", Sensor->pb14_last_open_time);
	if(trrig_channel==2)
	{
	sprintf(Sensor->data+strlen(Sensor->data), "%.2x", Sensor->pb15_level_status);	
	sprintf(Sensor->data+strlen(Sensor->data), "%.2x", Sensor->pb15_alarm_status);
	sprintf(Sensor->data+strlen(Sensor->data), "%.6x", Sensor->pb15_door_open_num);
	sprintf(Sensor->data+strlen(Sensor->data), "%.6x", Sensor->pb15_last_open_time);
	}
	sprintf(Sensor->data+strlen(Sensor->data), "%.8x", Sensor->time_stamp);


		int num = sys.count_seq;
		for(uint8_t i=0;i<sys.sht_noud;i++)
		{
			num--;
			if(num<0)
				num=32+num;
			uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+num*0x04);			
			uint32_t r_count_data=*(__IO uint32_t *)(EEPROM_COUNT_START_ADD+num*0x04);
			uint32_t r_open_data=*(__IO uint32_t *)(EEPROM_OPEN_START_ADD+num*0x04);
			
			sprintf(Sensor->data+strlen(Sensor->data), "%.2x", (r_count_data>>24)&0xFF);		
			sprintf(Sensor->data+strlen(Sensor->data), "%.6x", r_count_data&0xFFFFFF);
			sprintf(Sensor->data+strlen(Sensor->data), "%.6x", r_open_data&0xFFFFFF);	
	if(trrig_channel==2)
	{			
			uint32_t r_pb15count_data=*(__IO uint32_t *)(EEPROM_TIME_PB15_START_ADD+num*0x04);
			uint32_t r_pb15open_data=*(__IO uint32_t *)(EEPROM_OPEN_PB15_START_ADD+num*0x04);
		
			sprintf(Sensor->data+strlen(Sensor->data), "%.2x", (r_pb15count_data>>24)&0xFF);		
			sprintf(Sensor->data+strlen(Sensor->data), "%.6x", r_pb15count_data&0xFFFFFF);
			sprintf(Sensor->data+strlen(Sensor->data), "%.6x", r_pb15open_data&0xFFFFFF);		
	}	
			sprintf(Sensor->data+strlen(Sensor->data), "%.8x", r_time);			
		}
		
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
	
	if(add_alarm_bit_to_buff[0]==1)
	{
		add_alarm_bit_to_buff[0]=0;
	}
	if(add_alarm_bit_to_buff[1]==1)
	{
		add_alarm_bit_to_buff[1]=0;
	}	
	user_main_debug("Sensor->data:%s",Sensor->data);
	user_main_debug("Sensor->data_len:%d",Sensor->data_len);
	sys.exit_flag = 0;
}

void txPayLoadDeal2(SENSOR* Sensor)
{	
	memset(Sensor->data,0,sizeof((char*)Sensor->data));
	Sensor->batteryLevel_mV = getVoltage();
	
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

void BSP_sensor_Read(SENSOR* Sensor)
{
	Sensor->level_status = (~(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_14)))&0x01;	
	Sensor->pb15_level_status = (~(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_15)))&0x01;		
		if(count_mode==1)
		{
			if(door_times[0]>=last_pulse_temp[0])
			{
			 Sensor->pb14_door_open_num = door_times[0]-last_pulse_temp[0];
			}	
      else
			{
				Sensor->pb14_door_open_num = 16777215-last_pulse_temp[0] + door_times[0]; 		
			}	
			
			if(TDC_clear_count_flag==1)
			{
				last_pulse_temp[0]=door_times[0];
			}		
			if(sys.debug_flags==1)
			{			
				user_main_debug("PB14_Total_open_door_events:%u\r\n",Sensor->pb14_door_open_num);	
			}				
		}
		else
		{		
			Sensor->pb14_door_open_num = door_times[0];
			if(sys.debug_flags==1)
			{	
				user_main_debug("PB14_Total_open_door_events:%u\r\n",Sensor->pb14_door_open_num);
			}
		}
		
		if(trrig_channel==2)
		{
			if(count_mode==1)
			{
				if(door_times[1]>=last_pulse_temp[1])
				{
				 Sensor->pb15_door_open_num = door_times[1]-last_pulse_temp[1];
				}	
				else
				{
					Sensor->pb15_door_open_num = 16777215-last_pulse_temp[1] + door_times[1]; 		
				}	
				
				if(TDC_clear_count_flag==1)
				{			
					last_pulse_temp[1]=door_times[1];	
				}		
				if(sys.debug_flags==1)
				{			
					user_main_debug("PB15_Total_open_door_events:%u\r\n",Sensor->pb15_door_open_num);	
				}					
			}
			else
			{		
				Sensor->pb15_door_open_num = door_times[1];
				if(sys.debug_flags==1)
				{			
					user_main_debug("PB15_Total_open_door_events:%u\r\n",Sensor->pb15_door_open_num);
				}
			}		
		}
		if(TDC_clear_count_flag==1)
		{
			TDC_clear_count_flag=0;
		}

	Sensor->pb14_last_open_time = door_open_duration[0];
	if(sys.debug_flags==1)
	{		
		user_main_debug("PB14_Last_open_duration:%u\r\n",Sensor->pb14_last_open_time);	
	}		
	if(trrig_channel==2)
	{	
	Sensor->pb15_last_open_time = door_open_duration[1];
	if(sys.debug_flags==1)
	{		
		user_main_debug("PB15_Last_open_duration:%u\r\n",Sensor->pb15_last_open_time);	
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
void shtDataINIT(void)
{
	sys.count_seq = 0;
	for(uint8_t i=0;i<32;i++)
	{
		uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+i*0x04);
		if(r_time==0)
		{
			sys.count_seq = i;
			return;
		}
	}
	
	for(uint8_t i=0;i<32;i++)
	{
		uint32_t r_time_1=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+i*0x04);
		uint32_t r_time_2=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+(i+1)*0x04);
		if(r_time_1 >= r_time_2)
		{
			sys.count_seq = i+1;
			return;
		}
	}
}

void Data1Write(void)
{	
	if(sys.count_seq>=32)
		sys.count_seq = 0;
	uint32_t w_count_data=sensor.level_status<<24 | sensor.pb14_door_open_num;	
	uint32_t w_open_data=sensor.pb14_last_open_time;	
	user_main_debug("w_count_data:%x",w_count_data);
	user_main_debug("w_open_data:%x",w_open_data);
	
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_COUNT_START_ADD +sys.count_seq * 0x04,w_count_data);
	HAL_FLASHEx_DATAEEPROM_Lock();
	
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_TIME_START_ADD+sys.count_seq * 0x04,sensor.time_stamp);
	HAL_FLASHEx_DATAEEPROM_Lock();

	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_OPEN_START_ADD +sys.count_seq * 0x04,w_open_data);
	HAL_FLASHEx_DATAEEPROM_Lock();	
	if(trrig_channel==2)
	{
	uint32_t w_pb15count_data=sensor.pb15_level_status<<24 | sensor.pb15_door_open_num;	
	uint32_t w_pb15open_data=sensor.pb15_last_open_time;	
	user_main_debug("w_pb15count_data:%x",w_pb15count_data);
	user_main_debug("w_pb15open_data:%x",w_pb15open_data);		
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_TIME_PB15_START_ADD +sys.count_seq * 0x04,w_pb15count_data);
	HAL_FLASHEx_DATAEEPROM_Lock();
	
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_OPEN_PB15_START_ADD +sys.count_seq * 0x04,w_pb15open_data);
	HAL_FLASHEx_DATAEEPROM_Lock();			
	}	
	sys.count_seq++;	
}

void Data1Clear(void)
{	
	sys.count_seq=0;
	HAL_FLASHEx_DATAEEPROM_Unlock();
	for(uint8_t i=0;i<32;i++)
	{
		HAL_FLASHEx_DATAEEPROM_Erase(EEPROM_COUNT_START_ADD + i * 0x04);
		HAL_FLASHEx_DATAEEPROM_Erase(EEPROM_TIME_START_ADD+ i * 0x04);	
		HAL_FLASHEx_DATAEEPROM_Erase(EEPROM_OPEN_START_ADD+ i * 0x04);				

		HAL_FLASHEx_DATAEEPROM_Erase(EEPROM_TIME_PB15_START_ADD+ i * 0x04);	
		HAL_FLASHEx_DATAEEPROM_Erase(EEPROM_OPEN_PB15_START_ADD+ i * 0x04);						
	}
	HAL_FLASHEx_DATAEEPROM_Lock();
}

void Data1Print(void)
{	
	uint8_t num = sys.count_seq;
	for(uint8_t i=0;i<32;i++)
	{
		if(num>=32)
			num = 0;
		uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+num*0x04);
		
		if(r_time!=0)
		{		
			uint32_t level=0,count=0,open=0,pb15_level=0,pb15_count=0,pb15_open=0;
			uint32_t r_count_data=*(__IO uint32_t *)(EEPROM_COUNT_START_ADD+num*0x04);
			uint32_t r_open_data=*(__IO uint32_t *)(EEPROM_OPEN_START_ADD+num*0x04);
			uint32_t r_pb15count_data=*(__IO uint32_t *)(EEPROM_TIME_PB15_START_ADD+num*0x04);
			uint32_t r_pb15open_data=*(__IO uint32_t *)(EEPROM_OPEN_PB15_START_ADD+num*0x04);			
			user_main_debug("r_count_data:%x",r_count_data);
			user_main_debug("r_open_data:%x",r_open_data);
		  level = (r_count_data>>24)& 0xFF;
			count = (r_count_data&0xFFFFFF);
			open = (r_open_data&0xFFFFFF);			
			printf("pb14door_open_status:%d	pb14_door_open_num:%d   pb14_last_open_time:%d	",level,count,open);
			if(trrig_channel==2)
	 {
		  pb15_level = (r_pb15count_data>>24)& 0xFF;
			pb15_count = (r_pb15count_data&0xFFFFFF);
			pb15_open = (r_pb15open_data&0xFFFFFF);
			printf("\r\npb15door_open_status:%d	pb15_door_open_num:%d   pb15_last_open_time:%d	",pb15_level,pb15_count,pb15_open);
	 }
			GetTime(r_time);			
		}
		num++;
	}
}