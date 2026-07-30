#include "common.h"
#include "nbInit.h"
#include "gpio.h"
static uint8_t sys_pwd[10]={0};
static char sensor_data[1000]={0};
extern int8_t tempMIN,tempMAX;
extern uint8_t phMIN,phMAX;
extern uint16_t lddsMIN,lddsMAX;
extern uint8_t rxbuf_u1;
extern int8_t soiltempMIN,soiltempMAX;
extern uint8_t soilhumMIN,soilhumMAX;
SYSTEM sys    = {.pwd=sys_pwd};
SENSOR sensor ={.data=sensor_data};
USER user={0};
uint8_t sensoralarm_flags=0;
uint8_t alarm_flags=0;
uint16_t soil_tem_store,ph_store=0;
uint16_t soil_tem_store,hum_store,etc_store,etc_con_store=0;
uint16_t ldds_store=0;
float ph_value=0.0;
int ldds_value=0;
float tem_value=0.0;
float hum_value=0.0;
extern uint8_t set_dis;
extern uint8_t set_acclev;
extern uint8_t set_speedlev;
extern uint16_t dis_delay1;
extern uint16_t dis_delay2;
extern uint8_t 	bc35tobc95_flags;
uint16_t GPIO_PIN_FLAGS_EN;
uint16_t GPIO_PIN_FLAGS_DIS;
void product_information_print(void)
{
#if NSE01
  printf("NSE01 NB-IOT Soil Moisture & EC Sensor\r\n");
	printf("Image Version: "AT_VERSION_STRING"\r\n");
#elif NDDS75
  printf("NDDS75 NB-IOT Distance Sensor\n\r");
	printf("Image Version: "AT_VERSION_STRING"\n\r");
#elif NDDS20
  printf("NDDS20 NB-IOT  Non Contact Liquid Level Sensor\n\r");
	printf("Image Version: "AT_VERSION_STRING"\n\r");
#elif NDDS45
  printf("NDDS45 NB-IOT  Distance Sensor\n\r");
	printf("Image Version: "AT_VERSION_STRING"\n\r");	
#elif NSPH01
  printf("NSPH01 NB-IOT  PH Sensor\n\r");
	printf("Image Version: "AT_VERSION_STRING"\n\r");	
#elif NMDS120
  printf("NMDS120 NB-IOT  Microwave Radar Distance Sensor\n\r");
	printf("Image Version: "AT_VERSION_STRING"\n\r");	
#else
    #error "Please define a product."
#endif
	printf("NB-IoT Stack : "stack	 "\r\n"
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
		__HAL_RCC_GPIOB_CLK_ENABLE();
		GPIO_InitStruct.Pin = GPIO_PIN_12;
		GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	}
	else if(state == 1)
	{
		__HAL_RCC_GPIOB_CLK_ENABLE();
		GPIO_InitStruct.Pin = GPIO_PIN_12;
		GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);	
	}
	else if(state == 2)
	{
		__HAL_RCC_GPIOB_CLK_ENABLE();
		GPIO_InitStruct.Pin = GPIO_PIN_12;
		GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);	
	}
	else if(state == 3)
  {
		__HAL_RCC_GPIOB_CLK_ENABLE();
		GPIO_InitStruct.Pin = GPIO_PIN_12;
		GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);		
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

void txPayLoadDeal(SENSOR* Sensor)
{	
	memset(Sensor->data,0,sizeof((char*)Sensor->data));
	Sensor->data_len = 0;
	Sensor->singal = nb.singal;
	Sensor->batteryLevel_mV = getVoltage();
	HAL_GPIO_WritePin(Power_5v_GPIO_Port, Power_5v_Pin, GPIO_PIN_FLAGS_EN);
	HAL_Delay(5000+sys.power_time);
	
#if NSE01
		SOIL_Init(uart1_Init,TXS0102_IoInit);
		SOIL_getData(&huart1,TXS0102_OUT_State);	
		Sensor->soil_water=SOIL_Data_processing(0);
		Sensor->soil_tem=SOIL_Data_processing(1);
		Sensor->soil_ecl=SOIL_Data_processing(2);		
	  SOIL_getData2(&huart1,TXS0102_OUT_State);
		Sensor->soil_dielectric_constant=SOIL_Data_processing(3);		
		SOIL_DeInit(uart1_IoDeInit,TXS0102_DeInit);

#elif (NDDS75 || NDDS20 || NDDS45)	
		ULT_Init(uart1_Init,TXS0102_IoInit);
		ULT_getData(&huart1,TXS0102_OUT_State);
		ULT_DeInit(uart1_IoDeInit,TXS0102_DeInit);
		Sensor->distance = ULT_Data_processing();	
#elif NSPH01	
		 PH_Init(MAX3485ESA_IoInit);
		 PH_getData();		
		 PH_DeInit(MAX3485ESA_DeInit);	
		 Sensor->ph=PH_Data_processing(0);
		 Sensor->soil_tem=PH_Data_processing(2);
#elif NMDS120	
		LMDS_Init(uart1_Init,TXS0102_IoInit);
		LMDS_getData();
		LMDS_DeInit(uart1_IoDeInit,TXS0102_DeInit);
		Sensor->distance = LMDS_Data_processing();			 
#endif

	
	HAL_GPIO_WritePin(Power_5v_GPIO_Port, Power_5v_Pin, GPIO_PIN_FLAGS_DIS);
	
	sprintf(Sensor->data+strlen(Sensor->data), "%c", 'f');
	
	for(int i=0;i<strlen((char*)user.deui);i++)
	sprintf(Sensor->data+strlen(Sensor->data), "%c",  user.deui[i]);
	
	sprintf(Sensor->data+strlen(Sensor->data), "%.4x",  string_touint());
	
	sprintf(Sensor->data+strlen(Sensor->data), "%.4x", Sensor->batteryLevel_mV);
	sprintf(Sensor->data+strlen(Sensor->data), "%.2x", Sensor->singal);
	sprintf(Sensor->data+strlen(Sensor->data), "%.2x", sys.mod-0x30);
	sprintf(Sensor->data+strlen(Sensor->data), "%.2x", Sensor->exit_flag);
#if NSE01
	sprintf(Sensor->data+strlen(Sensor->data), "%.4x", Sensor->soil_water);
	sprintf(Sensor->data+strlen(Sensor->data), "%.4x", Sensor->soil_tem);
	sprintf(Sensor->data+strlen(Sensor->data), "%.4x", Sensor->soil_ecl);
	sprintf(Sensor->data+strlen(Sensor->data), "%.4x", Sensor->soil_dielectric_constant);
	sprintf(Sensor->data+strlen(Sensor->data), "%.8x", sensor.time_stamp);	
	
		int num = sys.nbdata_seq;
		for(uint8_t i=0;i<sys.nbdata_noud;i++)
		{
			num--;
			if(num<0)
				num=32+num;
			uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+num*0x04);			
			uint32_t r_nb_data=*(__IO uint32_t *)(EEPROM_SHT_START_ADD+num*0x04);
			uint32_t r_nb_data2=*(__IO uint32_t *)(EEPROM_SOIL_START_ADD+num*0x04);
			sprintf(Sensor->data+strlen(Sensor->data), "%.4x", (r_nb_data>>16)&0xFFFF);
			sprintf(Sensor->data+strlen(Sensor->data), "%.4x", r_nb_data&0xFFFF);
			sprintf(Sensor->data+strlen(Sensor->data), "%.4x", (r_nb_data2>>16)&0xFFFF);
			sprintf(Sensor->data+strlen(Sensor->data), "%.4x", r_nb_data2&0xFFFF);
			sprintf(Sensor->data+strlen(Sensor->data), "%.8x", r_time);			
		}
#elif (NDDS75 || NDDS20 || NDDS45 ||NMDS120)	
	sprintf(Sensor->data+strlen(Sensor->data), "%.4x", Sensor->distance);
	sprintf(Sensor->data+strlen(Sensor->data), "%.8x", sensor.time_stamp);	
	
		int num = sys.nbdata_seq;
		for(uint8_t i=0;i<sys.nbdata_noud;i++)
		{
			num--;
			if(num<0)
				num=32+num;
			uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+num*0x04);			
			uint32_t r_nb_data=*(__IO uint32_t *)(EEPROM_SHT_START_ADD+num*0x04);
			sprintf(Sensor->data+strlen(Sensor->data), "%.4x", r_nb_data&0xFFFF);
			sprintf(Sensor->data+strlen(Sensor->data), "%.8x", r_time);			
		}
#elif NSPH01		
	sprintf(Sensor->data+strlen(Sensor->data), "%.4x", Sensor->ph);
	sprintf(Sensor->data+strlen(Sensor->data), "%.4x", Sensor->soil_tem);
	sprintf(Sensor->data+strlen(Sensor->data), "%.8x", sensor.time_stamp);
	
		int num = sys.nbdata_seq;
		for(uint8_t i=0;i<sys.nbdata_noud;i++)
		{
			num--;
			if(num<0)
				num=32+num;
			uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+num*0x04);			
			uint32_t r_nb_data=*(__IO uint32_t *)(EEPROM_SHT_START_ADD+num*0x04);
			sprintf(Sensor->data+strlen(Sensor->data), "%.4x", (r_nb_data>>16)&0xFFFF);
			sprintf(Sensor->data+strlen(Sensor->data), "%.4x", r_nb_data&0xFFFF);
			sprintf(Sensor->data+strlen(Sensor->data), "%.8x", r_time);			
		}
#endif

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
	Sensor->exit_flag = 0;
	sys.exit_flag = 0;	
}


void txPayLoadDeal2(SENSOR* Sensor)
{	
	memset(Sensor->data,0,sizeof((char*)Sensor->data));
	Sensor->batteryLevel_mV = getVoltage();
	HAL_GPIO_WritePin(Power_5v_GPIO_Port, Power_5v_Pin, GPIO_PIN_FLAGS_EN);
	HAL_Delay(5000+sys.power_time);
#if NSE01
		SOIL_Init(uart1_Init,TXS0102_IoInit);
		SOIL_getData(&huart1,TXS0102_OUT_State);		
		Sensor->soil_water=SOIL_Data_processing(0);
		Sensor->soil_tem=SOIL_Data_processing(1);
		Sensor->soil_ecl=SOIL_Data_processing(2);
		SOIL_getData2(&huart1,TXS0102_OUT_State);	
		Sensor->soil_dielectric_constant=SOIL_Data_processing(3);
		SOIL_DeInit(uart1_IoDeInit,TXS0102_DeInit);
#elif (NDDS75 || NDDS20 || NDDS45)	
		ULT_Init(uart1_Init,TXS0102_IoInit);
		ULT_getData(&huart1,TXS0102_OUT_State);
		ULT_DeInit(uart1_IoDeInit,TXS0102_DeInit);
		Sensor->distance = ULT_Data_processing();	
#elif NSPH01	
		 PH_Init(MAX3485ESA_IoInit);
		 PH_getData();		
		 PH_DeInit(MAX3485ESA_DeInit);	
		 Sensor->ph=PH_Data_processing(0);
		 Sensor->soil_tem=PH_Data_processing(2);	
#elif NMDS120	
		LMDS_Init(uart1_Init,TXS0102_IoInit);
		LMDS_getData();
		LMDS_DeInit(uart1_IoDeInit,TXS0102_DeInit);
		Sensor->distance = LMDS_Data_processing();
#endif
	HAL_GPIO_WritePin(Power_5v_GPIO_Port, Power_5v_Pin, GPIO_PIN_FLAGS_DIS);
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

void sensor_connect_detection(void)
{
	HAL_IWDG_Refresh(&hiwdg);
	power_check_board();
	MX_GPIO2_Init();
	HAL_UART_Receive_IT(&huart5,(uint8_t*)&rxbuf_u1,RXSIZE);
	HAL_GPIO_WritePin(Power_5v_GPIO_Port,Power_5v_Pin,GPIO_PIN_FLAGS_EN);//Enable 5v power supply
	HAL_Delay(2000);
#if NSE01
	SOIL_Init(uart1_Init,TXS0102_IoInit);
	if(SOIL_Connection_Test(&huart1,TXS0102_OUT_State) == 0)
	{
		user_main_printf("\r\nNO FOUND Sensor\r\n");
	}
	else
	{
			sensoralarm_flags=1;
		for(uint8_t i = 0;i<8;i++)
		{
			HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_8);
			HAL_Delay(100);
		}
	}
	SOIL_DeInit(uart1_IoDeInit,TXS0102_DeInit);
#elif (NDDS75 || NDDS20 || NDDS45)
	 uint8_t ldd_flag = 0;
	 ULT_Init(uart1_Init,TXS0102_IoInit);
	 if(ULT_Connection_Test(&huart1,TXS0102_OUT_State) == 0)
	 {
			user_main_printf("\r\nNO FOUND Sensor\r\n");
	 }
	 else
	 {
	 sensoralarm_flags=1;
		for(uint8_t i = 0;i<8;i++)
		{
			HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_8);
			HAL_Delay(100);
		}
		ldd_flag=1;
	 }
	ULT_DeInit(uart1_IoDeInit,TXS0102_DeInit);
#if NDDS20
	if(ldd_flag==1)
	{
		for(uint8_t i=0;i<3;i++)
		{
			HAL_Delay(10000);
		}
	}
#endif

#elif NMDS120
	 uint8_t ldd_flag = 0;
	 LMDS_Init(uart1_Init,TXS0102_IoInit);
	 if(LMDS_Connection_Test() == 0)
	 {
			user_main_printf("\r\nNO FOUND Sensor\r\n");
	 }
	 else
	 {
	 sensoralarm_flags=1;
		for(uint8_t i = 0;i<8;i++)
		{
			HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_8);
			HAL_Delay(100);
		}
		ldd_flag=1;
	 }
	LMDS_DeInit(uart1_IoDeInit,TXS0102_DeInit);	 
	 
	 
#elif NSPH01
	 uint8_t ldd_flag = 0;
	PH_Init(MAX3485ESA_IoInit);
	 if(PH_Connection_Test() == 0)
	 {
			user_main_printf("\r\nNO FOUND Sensor\r\n");
	 }
	 else
	 {
		 sensoralarm_flags=1;
		for(uint8_t i = 0;i<8;i++)
		{
			HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_8);
			HAL_Delay(100);
		}
		ldd_flag=1;
	 }
	PH_DeInit(MAX3485ESA_DeInit);
#endif

	HAL_GPIO_WritePin(Power_5v_GPIO_Port,Power_5v_Pin,GPIO_PIN_FLAGS_DIS);//Disable 5v power supply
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
	uint32_t poweric_address=0;
	char r_config2[1];
	poweric_address=EEPROM_USER_5VSTATU_FLAGS;
	r_config2[0]=*(__IO uint32_t *)poweric_address;
	r_config=*(__IO uint16_t *)EEPROM_USER_START_ADD;	
	
	if((r_config&0xff)==0x00&&((r_config2[0]&0xff)==0x00))
	{
		char stuta5v_flags='1';	
		HAL_FLASHEx_DATAEEPROM_Unlock();
		HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_HALFWORD,EEPROM_USER_5VSTATU_FLAGS,stuta5v_flags);//store stuta5v_flags
		HAL_FLASHEx_DATAEEPROM_Lock();
	}	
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
void watch_PH(void)
{
	if(((phMIN!=phMAX)||(tempMIN!=tempMAX))&&(sensoralarm_flags==1))
	{
		if((phMIN!=0)&&(phMAX!=0))
		{
			if(ph_value<=phMIN)
			{
				alarm_flags=1;	
			}
			else if(ph_value>=phMAX)
			{
				alarm_flags=1;	
			}
		}
		else if((phMIN!=0)&&(phMAX==0)&&(ph_value<=phMIN))
		{
			  alarm_flags=1;
		}
		else if((phMAX!=0)&&(phMIN==0)&&(ph_value>=phMAX))
		{
			  alarm_flags=1;
		}	

		if((tempMIN!=0)&&(tempMAX!=0))
		{
			if(tem_value <=tempMIN)
			{
				alarm_flags=1;	
			}
			else if(tem_value >=tempMAX)
			{
				alarm_flags=1;	
			}
		}
		else if((tempMIN!=0)&&(tempMAX==0)&&(tem_value <=tempMIN))
		{
			  alarm_flags=1;
		}
		else if((tempMAX!=0)&&(tempMIN==0)&&(tem_value >=tempMAX))
		{
			  alarm_flags=1;
		}			
	}		
}

void watch_LDDS(void)
{
	if((lddsMIN!=lddsMAX)&&(sensoralarm_flags==1))
	{
		if((lddsMIN!=0)&&(lddsMAX!=0))
		{
			if(ldds_value<=lddsMIN)
			{
				alarm_flags=1;	
			}
			else if(ldds_value>=lddsMAX)
			{
				alarm_flags=1;	
			}
		}
		else if((lddsMIN!=0)&&(lddsMAX==0)&&(ldds_value<=lddsMIN))
		{
			  alarm_flags=1;
		}
		else if((lddsMAX!=0)&&(lddsMIN==0)&&(ldds_value>=lddsMAX))
		{
			  alarm_flags=1;
		}			
	}		
}

void watch_SOIL(void)
{
	if(((soilhumMIN!=soilhumMAX)||(soiltempMIN!=soiltempMAX))&&(sensoralarm_flags==1))
	{
		if((soilhumMIN!=0)&&(soilhumMAX!=0))
		{
			if(hum_value<=soilhumMIN)
			{
				alarm_flags=1;	
			}
			else if(hum_value>=soilhumMAX)
			{
				alarm_flags=1;	
			}
		}
		else if((soilhumMIN!=0)&&(soilhumMAX==0)&&(hum_value<=soilhumMIN))
		{
			  alarm_flags=1;
		}
		else if((soilhumMAX!=0)&&(soilhumMIN==0)&&(hum_value>=soilhumMAX))
		{
			  alarm_flags=1;
		}	

		if((soiltempMIN!=0)&&(soiltempMAX!=0))
		{
			if(tem_value <=soiltempMIN)
			{
				alarm_flags=1;	
			}
			else if(tem_value >=soiltempMAX)
			{
				alarm_flags=1;	
			}
		}
		else if((soiltempMIN!=0)&&(soiltempMAX==0)&&(tem_value <=soiltempMIN))
		{
			  alarm_flags=1;
		}
		else if((soiltempMAX!=0)&&(soiltempMIN==0)&&(tem_value >=soiltempMAX))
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
void nbDataINIT(void)
{
	sys.nbdata_seq = 0;
	for(uint8_t i=0;i<32;i++)
	{
		uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+i*0x04);
		if(r_time==0)
		{
			sys.nbdata_seq = i;
			return;
		}
	}
	
	for(uint8_t i=0;i<32;i++)
	{
		uint32_t r_time_1=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+i*0x04);
		uint32_t r_time_2=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+(i+1)*0x04);
		if(r_time_1 >= r_time_2)
		{
			sys.nbdata_seq = i+1;
			return;
		}
	}
}

void nbDataWrite(void)
{	
#if (NDDS75 || NDDS45 || NDDS20 || NMDS120)
	if(sys.nbdata_seq>=32)
		sys.nbdata_seq = 0;
	uint32_t w_nb_data=ldds_store;	
	user_main_debug("w_nb_data:%x",w_nb_data);
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_SHT_START_ADD +sys.nbdata_seq * 0x04,w_nb_data);
	HAL_FLASHEx_DATAEEPROM_Lock();
	
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_TIME_START_ADD+sys.nbdata_seq * 0x04,sensor.time_stamp);
	HAL_FLASHEx_DATAEEPROM_Lock();
	
	sys.nbdata_seq++;	
#elif NSPH01
	if(sys.nbdata_seq>=32)
		sys.nbdata_seq = 0;
	uint32_t w_nb_data=soil_tem_store<<16 | ph_store;	
	user_main_debug("w_nb_data:%x",w_nb_data);
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_SHT_START_ADD +sys.nbdata_seq * 0x04,w_nb_data);
	HAL_FLASHEx_DATAEEPROM_Lock();
	
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_TIME_START_ADD+sys.nbdata_seq * 0x04,sensor.time_stamp);
	HAL_FLASHEx_DATAEEPROM_Lock();
	
	sys.nbdata_seq++;	
#elif NSE01
	if(sys.nbdata_seq>=32)
		sys.nbdata_seq = 0;
	uint32_t w_nb_data=soil_tem_store<<16 | hum_store;	
	uint32_t w_nb_data2=etc_store<<16 | etc_con_store;	
	user_main_debug("w_nb_data:%x",w_nb_data);
	user_main_debug("w_nb_data2:%x",w_nb_data2);
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_SHT_START_ADD +sys.nbdata_seq * 0x04,w_nb_data);
	HAL_FLASHEx_DATAEEPROM_Lock();
	
	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_TIME_START_ADD+sys.nbdata_seq * 0x04,sensor.time_stamp);
	HAL_FLASHEx_DATAEEPROM_Lock();

	HAL_FLASHEx_DATAEEPROM_Unlock();
	HAL_FLASHEx_DATAEEPROM_Program(FLASH_TYPEPROGRAMDATA_WORD,EEPROM_SOIL_START_ADD +sys.nbdata_seq * 0x04,w_nb_data2);
	HAL_FLASHEx_DATAEEPROM_Lock();

	sys.nbdata_seq++;	
#endif
}

void nbDataClear(void)
{	
	sys.nbdata_seq=0;
	HAL_FLASHEx_DATAEEPROM_Unlock();
	for(uint8_t i=0;i<32;i++)
	{
		HAL_FLASHEx_DATAEEPROM_Erase(EEPROM_SHT_START_ADD + i * 0x04);
		HAL_FLASHEx_DATAEEPROM_Erase(EEPROM_TIME_START_ADD+ i * 0x04);
		HAL_FLASHEx_DATAEEPROM_Erase(EEPROM_SOIL_START_ADD+ i * 0x04);			
	}
	HAL_FLASHEx_DATAEEPROM_Lock();
}

void nbDataPrint(void)
{	
#if (NDDS75 || NDDS45 || NDDS20 || NMDS120)
	uint8_t num = sys.nbdata_seq;
	for(uint8_t i=0;i<32;i++)
	{
		if(num>=32)
			num = 0;
		uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+num*0x04);
		
		if(r_time!=0)
		{		
			int distance=0;
			uint32_t r_nb_data=*(__IO uint32_t *)(EEPROM_SHT_START_ADD+num*0x04);
			user_main_debug("r_nb_data:%x",r_nb_data);
			distance = r_nb_data&0xFFFF;
			printf("%d  ",distance);
			GetTime(r_time);			
		}
		num++;
	}
#elif NSPH01
	uint8_t num = sys.nbdata_seq;
	for(uint8_t i=0;i<32;i++)
	{
		if(num>=32)
			num = 0;
		uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+num*0x04);
		
		if(r_time!=0)
		{		
			float ph=0;
	    int16_t tem=0;
			uint32_t r_nb_data=*(__IO uint32_t *)(EEPROM_SHT_START_ADD+num*0x04);
			user_main_debug("r_nb_data:%x",r_nb_data);
			tem = ((r_nb_data>>16)&0xFFFF);
			ph = (r_nb_data&0xFFFF)/100.0;
			printf("%.2f %.2f	 ",(float)tem/10.0,ph);
			GetTime(r_time);			
		}
		num++;
	}	
#elif NSE01
	uint8_t num = sys.nbdata_seq;
	for(uint8_t i=0;i<32;i++)
	{
		if(num>=32)
			num = 0;
		uint32_t r_time=*(__IO uint32_t *)(EEPROM_TIME_START_ADD+num*0x04);
		
		if(r_time!=0)
		{		
			float hum=0,etc,etc_con;
			int16_t tem=0;
			uint32_t r_nb_data=*(__IO uint32_t *)(EEPROM_SHT_START_ADD+num*0x04);
			uint32_t r_nb_data2=*(__IO uint32_t *)(EEPROM_SOIL_START_ADD+num*0x04);
			user_main_debug("r_nb_data:%x",r_nb_data);
			user_main_debug("r_nb_data2:%x",r_nb_data2);
			tem = ((r_nb_data>>16)&0xFFFF);
			hum = (r_nb_data&0xFFFF)/100.0;
			etc = (r_nb_data2>>16);
			etc_con = (r_nb_data2&0xFFFF)/10.0;
				printf("%.2f  %.2f  %.1f  %.2f  ",(float)tem/100.0,hum,etc,etc_con);
			GetTime(r_time);			
		}
		num++;
	}	
#endif
}

void power_check_board (void)
{
	char check5vflags[1];
	uint32_t stuta_address=0;

	stuta_address=EEPROM_USER_5VSTATU_FLAGS;
	check5vflags[0]=*(__IO uint32_t *)stuta_address;
	if(check5vflags[0]=='1')
	{
		GPIO_PIN_FLAGS_EN=GPIO_PIN_RESET;
		GPIO_PIN_FLAGS_DIS=GPIO_PIN_SET;
	}
  else if(check5vflags[0]=='0')
	{
	 GPIO_PIN_FLAGS_EN=GPIO_PIN_SET;	
	 GPIO_PIN_FLAGS_DIS=GPIO_PIN_RESET;
	}		
}
