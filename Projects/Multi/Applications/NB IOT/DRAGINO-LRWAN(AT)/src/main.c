/******************************************************************************
  * @file    main.c
  * @author  MCD Application Team
  * @version V1.0
  * @date    04-Dec-2019
  * @brief   this is the main!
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
#include "low_power_manager.h"
#include "nb.h"
#include "bsp.h"
#include "timeServer.h"
#include "vcom.h"
#include "version.h"
#include "command.h"
#include "at.h"
#include "vcom.h"
#include "fatfs.h"

#include "gpio_exti.h"

#include "flash_eraseprogram.h"
#include "tiny_sscanf.h"

#include "iwdg.h"
#include "systime.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define BCD_TO_HEX2(bcd) ((((bcd)>>4)*10)+((bcd)&0x0F))

uint16_t batteryLevel_mV;

sensor_t sen_date;

extern uint8_t ACK_status;
uint8_t exti_open_status=0;

/*!
 * Defines the application data transmission duty cycle. 5s, value in [ms].
 */
uint32_t APP_TX_DUTYCYCLE=300000;
uint32_t Store_DUTYCYCLE=300000;//Data collection time,value in [ms]
uint8_t Angle_change_threshold=10;
uint8_t AppData[32]={0};
uint8_t dataSize=0;

int exti_flag=0,exti_de=0,act_exti_flag=0;
uint32_t time_to_send_sum=0;
uint32_t time_to_store_sum=0;
uint32_t uplinkcounter=0;
uint8_t Store_TDC_flag=0,time_to_send_flag=0,APP_TDC_flag=0;
uint32_t ServerSetTDC;
uint8_t TDC_flag=0;

uint8_t is_time_to_store=0;
uint8_t is_time_to_query=0;
uint8_t first_time_set=0;
uint8_t query_times=0;
uint8_t no_joined_store_data_status=0;

char query_data[40]="\0";
char *return_date_time="\0";	
uint8_t rxbuff_wt[11]={0x00};

float roll,pitch,yaw;
short roll1,pitch1,yaw1;

float roll_old,pitch_old;
float shake_roll,shake_pitch,shake_yaw;

uint32_t internal_angle;
short roll2,pitch2,yaw2;

uint8_t nb_reboot_status=0;
uint8_t lora_send_initialized=1;
uint8_t exti_confirm_status=0;

uint8_t downlinkrssi;
uint8_t uplinkstatus;

uint8_t loop_status=0;
uint8_t loop_times_refresh_timer=0;

//uint8_t time_mode;

bool Attached=0;
FATFS fs;
FATFS *pfs;
FIL fil;
FRESULT fres;
DWORD fre_clust;
uint32_t total, free;

static void no_joined_store_data_to_SD(void);
void show_internal_comp_angle(void);
//void data_SD(uint8_t year,uint8_t month,uint8_t day,uint8_t hour,uint8_t min,uint8_t sec,float roll2,float pitch2,float yaw2,float temp,uint16_t bat_mv);
//void data_SD_start(uint8_t year,uint8_t month,uint8_t day,uint8_t hour,uint8_t min,uint8_t sec,float roll2,float pitch2,float yaw2,float temp,uint16_t bat_mv);
void data_SD(uint8_t year,uint8_t month,uint8_t day,uint8_t hour,uint8_t min,uint8_t sec,float roll2,float pitch2,float temp,uint16_t bat_mv);
void data_SD_start(uint8_t year,uint8_t month,uint8_t day,uint8_t hour,uint8_t min,uint8_t sec,float roll2,float pitch2,float temp,uint16_t bat_mv);
void data_SD_rssi(void);
//uint8_t store_sd_status;

char buff_store_to_SD[100]={"\0"};
char rssi_store_to_SD[15]={"\0"};

sensor_t sen_date;

int Num_TSE_Log=1;

#define size_TSE_log 1024*1024  //1Mb

char SDPath[15]={"TSE_log_001.txt"};

/* Private macro -------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/

/* LoRa endNode send request*/
static void Send( void );

static void read_angle(void);

void ACT_event(void);
void shake_event(void);
void show_internal_comp_angle(void);
void get_date_time(void);

static void NBDownLinkDataControl( sReceivedData_t *receivedata );

static NBMainCallback_t NBMainCallbacks ={NBDownLinkDataControl};

/* start the tx process*/
static void NBStartTx(TxEventType_t EventType);

/* start Query whether the network has been activated process*/
static void NBStartQueryNetworkActivated(TxEventType_t EventType);

static void StartNojoinedStore(TxEventType_t EventType);

static void NBStartNeul(TxEventType_t EventType);

static void no_joined_store_data_to_SD(void);

TimerEvent_t TxTimer;
TimerEvent_t QueryNetworkActivatedTimer;
TimerEvent_t NoJoinedTimer;
TimerEvent_t NeulTimer;
TimerEvent_t IWDGRefreshTimer;

/* tx timer callback function*/
static void OnTxTimerEvent( void );

static void OnQueryNetworkActivatedTimerEvent( void );

static void OnNeulTimerEvent( void );

static void OnNojoinedTimerEvent( void );
	
static void StartIWDGRefresh(TxEventType_t EventType);

void OnIWDGRefreshTimeoutEvent(void);

static uint8_t IsLeapYear(uint8_t iYear);

extern nb_configuration_t nb_config;
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Main program
  * @param  None
  * @retval None
  */
int main( void )
{
  /* STM32 HAL library initialization*/
  HAL_Init( );
  
  /* Configure the system clock*/
  SystemClock_Config( );
  
  /* Configure the debug mode*/
  DBG_Init( );
  
  /* Configure the hardware*/
  HW_Init( );
 
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */
   CMD_Init();
  
	GPIO_EXTI_IoInit();
	
	loop_status=1;
	
	PPRINTF("\r\nDRAGINO TSE NB Device\r\n");
  PPRINTF("Image Version: "AT_VERSION_STRING);
	
	iwdg_init();
	
	StartIWDGRefresh(TX_ON_EVENT);
	
	MX_FATFS_Init();
	HAL_GPIO_WritePin(SD_PWR_EN_PORT,SD_PWR_EN_PIN,GPIO_PIN_SET);
	HAL_Delay(100);
	
	if(f_mount(&fs, "", 0) != FR_OK)
	PRINTF("mount error\r");
	
	/* Check free space */
  if(f_getfree("", &fre_clust, &pfs) != FR_OK)
	PPRINTF("get free error\r");
  
  total = (uint32_t)((pfs->n_fatent - 2) * pfs->csize * 0.5)/1024;
  free = (uint32_t)(fre_clust * pfs->csize * 0.5)/1024;   
  PPRINTF("Total Size= %dM\r",total);
  PPRINTF("Free Size= %dM\r",free);  
  /* Free space is less than 1MB */
  if(free < 1)
	{			
	    PPRINTF("Free space is less than 1MB\r");
	}
	
			/* Unmount SDCARD */
  if(f_mount(NULL, "", 1) != FR_OK)
    PRINTF("mount error\r");
	
	while(1)
	{
		if(f_mount(&fs, "", 0) != FR_OK)
	  PRINTF("mount error\r");
		
    /* Open file to write */
    if(f_open(&fil, (TCHAR const*)SDPath, FA_OPEN_ALWAYS | FA_READ | FA_WRITE) != FR_OK)
		{
	    PPRINTF("open error\r");
		}
		
		f_lseek (&fil , fil.fsize);
		if(fil.fsize>size_TSE_log)
		{
			Num_TSE_Log++;
			SDPath[8]=(Num_TSE_Log/100)+0x30;
			SDPath[9]=(Num_TSE_Log/10)%10+0x30;
			SDPath[10]=Num_TSE_Log%10+0x30;
		}
		else
		{
			if(f_close(&fil) != FR_OK) 
	    PPRINTF("close error\r");
			break;
		}
	}
	
//	PPRINTF("%s\r",SDPath);
	
		/* Unmount SDCARD */
  if(f_mount(NULL, "", 1) != FR_OK)
    PRINTF("mount error\r");
	
	read_angle();
	BSP_sensor_Read( &sen_date );
	
	PPRINTF("Time: %d/%d/%d %02d:%02d:%02d\n\r",sen_date.year,sen_date.mon,sen_date.day,sen_date.hour,sen_date.min,sen_date.sec);

	if(f_mount(&fs, "", 0) != FR_OK)
	PRINTF("mount error\r");
	
	if(f_open(&fil, (TCHAR const*)SDPath, FA_OPEN_ALWAYS | FA_READ | FA_WRITE) != FR_OK)
	  PPRINTF("open error\r");
	
	f_lseek (&fil , fil.fsize);
//  data_SD_start(sen_date.year,sen_date.mon,sen_date.day,sen_date.hour,sen_date.min,sen_date.sec,roll,pitch,yaw,sen_date.temp_ds,sen_date.bat);
	data_SD_start(sen_date.year,sen_date.mon,sen_date.day,sen_date.hour,sen_date.min,sen_date.sec,roll,pitch,sen_date.temp_ds,sen_date.bat);
	f_puts(buff_store_to_SD, &fil);
	
	if(f_close(&fil) != FR_OK) 
	  PPRINTF("close error\r");
	
		/* Unmount SDCARD */
  if(f_mount(NULL, "", 1) != FR_OK)
    PRINTF("mount error\r");
	
	
	HAL_GPIO_WritePin(SD_PWR_EN_PORT,SD_PWR_EN_PIN,GPIO_PIN_RESET);
	
	PPRINTF("Angle\n\r");
//	PPRINTF("Roll=%0.2f Pitch=%0.2f Yaw=%0.2f\n\r",roll,pitch,yaw);
	PPRINTF("Roll=%0.2f Pitch=%0.2f\n\r",roll,pitch);
	show_internal_comp_angle();
	
		  /*Disbale Stand-by mode*/
  LPM_SetOffMode(LPM_APPLI_Id , LPM_Disable );
	
  nb_init(&NBMainCallbacks);
	
	NBStartNeul(TX_ON_EVENT);
	
	loop_status=0;
	loop_times_refresh_timer=0;
	
	TimerInit( &TxTimer, OnTxTimerEvent );
	TimerInit( &QueryNetworkActivatedTimer, OnQueryNetworkActivatedTimerEvent );
	TimerInit( &NoJoinedTimer, OnNojoinedTimerEvent );
	
  while( 1 )
  {		
		/* Handle UART commands */
    CMD_Process();
		
		ACT_event();
		
		shake_event();
		
		if(is_time_to_query==1)
		{
			query_times++;
			is_time_to_query=0;
			HAL_Delay(100);

			if(first_time_set==1)
			{
        first_time_set=0;				
				if(strlen((char*)nb_config.userapn)!=0 && (strstr((char*)nb_config.userapn,"NULL") == NULL)	)
				{			
					connect_apn();
					HAL_Delay(500);	
				}		
				if(strlen((char*)nb_config.usercops)!=0  && (strstr((char*)nb_config.usercops,"NULL") == NULL)	)
				{			
					connect_cops();			
					HAL_Delay(500);		
				}
			}
			
			if(NB_GetCSQ(query_data)==AT_OK)
			{
				PPRINTF("%s ",query_data);
			}
			
			PPRINTF("Query whether the network is activated? %d\r\n",query_times);
			
			if(NB_GetCGATT(query_data)==AT_OK)
			{
				if(strncmp("+CGATT:1",query_data,8)==0)
				{
					first_time_set=0;
					query_times=0;
					Attached=1;
					PPRINTF("Attached\r\n");
					TimerStop( &QueryNetworkActivatedTimer);
					TimerStop( &TxTimer);
					TimerStop(&NoJoinedTimer);
					TimerStop(&NeulTimer);
					
					get_date_time();
					
					if(exti_open_status==1)
						GPIO_ENABLE_IRQ();
					else
						GPIO_EXTI_IoDeInit();
						
					if(exti_confirm_status==0)
					{
						NBStartTx(TX_ON_TIMER);
					}
					else
						Send();					
				}
		  }
			
			if(query_times>=12)
			{
				query_times=0;
				TimerStop( &TxTimer);
				TimerStop(&NoJoinedTimer);
				TimerStop( &QueryNetworkActivatedTimer);
				StartNojoinedStore(TX_ON_EVENT);				
				
				uint8_t times=0;
				do
				{
					times++;
					if(NB_SetCFUN("0")==AT_OK)
					{
						break;
					}
					
					HAL_Delay(5000);
					if(times>4)
					{
						PPRINTF("Set CFUN=0 error\r");
						NB_SetNRB(NULL);
					}
				}while(times<5);
			}	
		}
		
		if(no_joined_store_data_status==1)
		{
			no_joined_store_data_status=0;
			no_joined_store_data_to_SD();
		}
		
		if(ACK_status==1)
    {	
			loop_status=1;
			ACK_status=0;
			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_SET);
	    HAL_Delay(20);
			BACKUP_PRIMASK();
	    DISABLE_IRQ( );
//			MX_FATFS_Init();
		
			if(f_mount(&fs, "", 0) != FR_OK)
			PRINTF("2\r");
			
			if(f_open(&fil, (TCHAR const*)SDPath, FA_OPEN_ALWAYS | FA_READ | FA_WRITE) != FR_OK)
			 PRINTF("open error\r");
			
			f_lseek (&fil , fil.fsize);
			
			if(fil.fsize>size_TSE_log)
			{
				Num_TSE_Log++;
				SDPath[8]=(Num_TSE_Log/100)+0x30;
				SDPath[9]=(Num_TSE_Log/10)%10+0x30;
				SDPath[10]=Num_TSE_Log%10+0x30;
			}
			
			data_SD_rssi();
			
			f_puts(rssi_store_to_SD, &fil);
			
			if(f_close(&fil) != FR_OK)
			 PRINTF("close error\r");
			
			if(f_mount(NULL, "", 1) != FR_OK) 
			PRINTF("7\r");	

      RESTORE_PRIMASK( );		
      HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_RESET);	

			if(exti_confirm_status==1)
			{									
				exti_confirm_status=0;
				TimerStop(&NoJoinedTimer);
				TimerSetValue( &TxTimer,  Store_DUTYCYCLE);
				TimerStart( &TxTimer);
				
				if(exti_open_status==1)
				{
					GPIO_ENABLE_IRQ();
				}	
			}
			loop_status=0;
			loop_times_refresh_timer=0;
		}
		
//		if( ACK_status==1 && exti_confirm_status==1)
//		{
//			ACK_status=0;
//					
//			exti_confirm_status=0;
//			TimerStop( &TxTimer);
//			TimerStop(&NoJoinedTimer);
//			TimerStart( &TxTimer);

//			if(exti_open_status==1)
//			{
//				GPIO_ENABLE_IRQ();
//			}	
//		}
			
		if(nb_reboot_status==1)
		{
			nb_reboot_status=0;
			TimerStop(&NeulTimer);
			TimerStop( &TxTimer);
			TimerStop( &QueryNetworkActivatedTimer);
			NBStartQueryNetworkActivated(TX_ON_EVENT);
			first_time_set=1;
		}
		
		if(is_time_to_store==1)
		{
			is_time_to_store=0;
			Send( );
		}
		
		at_receive_lpuart1_nb_iot();

    DISABLE_IRQ( );
    /*
     * if an interrupt has occurred after DISABLE_IRQ, it is kept pending
     * and cortex will not enter low power anyway
     * don't go in low power mode if we just received a char
     */
#ifndef LOW_POWER_DISABLE
    LPM_EnterLowPower();
#endif
    ENABLE_IRQ();
    
    /* USER CODE BEGIN 2 */
    /* USER CODE END 2 */
  }
}

static void OnIWDGRefreshTimeoutEvent( void )
{
	TimerSetValue( &IWDGRefreshTimer,  18000);
	
	if(loop_status==1)
	{
		loop_times_refresh_timer++;
		if(loop_times_refresh_timer>11)
		{
			loop_times_refresh_timer=0;
			HAL_NVIC_SystemReset();
		}
	}
	else
  loop_times_refresh_timer=0;

	IWDG_Refresh();

  TimerStart( &IWDGRefreshTimer);
}

static void StartIWDGRefresh(TxEventType_t EventType)
{
  if (EventType == TX_ON_EVENT)
  {
    /* send everytime timer elapses */
    TimerInit( &IWDGRefreshTimer, OnIWDGRefreshTimeoutEvent );
    TimerSetValue( &IWDGRefreshTimer,  18000); 
		TimerStart( &IWDGRefreshTimer);
  }
}

void show_internal_comp_angle(void)
{
	uint32_t status=0x11;
	
	if(*(__IO uint32_t *)(0x80800D0)==0x00)
	{
		roll2=(int)(roll*100);pitch2=(int)(pitch*100);
	  internal_angle=roll2<<16|(pitch2&0xffff);
		
		EEPROM_program(0x80800D0,&status,1);
		EEPROM_program(0x80800D4,&internal_angle,1);
		roll_old=roll;pitch_old=pitch;
	}
	else 
	{
		internal_angle=*(__IO uint32_t *)(0x80800D4);
		roll2=internal_angle>>16;
		pitch2=internal_angle&0xffff;
		
		if(roll2<0)
		{
			roll_old=(~roll2+1)/-100.0;
		}
		else
		{
			roll_old=roll2/100.0;
		}
		
		if(pitch2<0)
		{
			pitch_old=(~pitch2+1)/-100.0;
		}
		else
		{
			pitch_old=pitch2/100.0;
		}
	}
	PPRINTF("Internal Comparison Angle\n\r");
	PPRINTF("Roll:%0.2f Pitch:%0.2f\n\r",roll_old,pitch_old);
}

//void data_SD(uint8_t year,uint8_t month,uint8_t day,uint8_t hour,uint8_t min,uint8_t sec,float roll2,float pitch2,float yaw2,float temp,uint16_t bat_mv)
void data_SD(uint8_t year,uint8_t month,uint8_t day,uint8_t hour,uint8_t min,uint8_t sec,float roll2,float pitch2,float temp,uint16_t bat_mv)
{
	if(exti_flag==1&&exti_de==0)
	{
//		sprintf(buff_store_to_SD,"\n%d/%d/%d %02d:%02d:%02d Roll=%0.2f Pitch=%0.2f Yaw=%0.2f Tem=%0.2f BatmV=%d Shake",year,month,day,hour,min,sec,(roll2),pitch2,yaw2,temp,bat_mv);
		sprintf(buff_store_to_SD,"\n%d/%d/%d %02d:%02d:%02d Roll=%0.2f Pitch=%0.2f Tem=%0.2f BatmV=%d Shake",year,month,day,hour,min,sec,(roll2),pitch2,temp,bat_mv);
	}
	else if((-Angle_change_threshold>=roll-roll_old)||(roll-roll_old>=Angle_change_threshold)||(-Angle_change_threshold>=pitch-pitch_old)||(pitch-pitch_old>=Angle_change_threshold))
	{
//	  sprintf(buff_store_to_SD,"\n%d/%d/%d %02d:%02d:%02d Roll=%0.2f Pitch=%0.2f Yaw=%0.2f Tem=%0.2f BatmV=%d Angle",year,month,day,hour,min,sec,(roll2),pitch2,yaw2,temp,bat_mv);
		sprintf(buff_store_to_SD,"\n%d/%d/%d %02d:%02d:%02d Roll=%0.2f Pitch=%0.2f Tem=%0.2f BatmV=%d Angle",year,month,day,hour,min,sec,(roll2),pitch2,temp,bat_mv);
	}
	else
	{
//		sprintf(buff_store_to_SD,"\n%d/%d/%d %02d:%02d:%02d Roll=%0.2f Pitch=%0.2f Yaw=%0.2f Tem=%0.2f BatmV=%d",year,month,day,hour,min,sec,(roll2),pitch2,yaw2,temp,bat_mv);
		sprintf(buff_store_to_SD,"\n%d/%d/%d %02d:%02d:%02d Roll=%0.2f Pitch=%0.2f Tem=%0.2f BatmV=%d",year,month,day,hour,min,sec,(roll2),pitch2,temp,bat_mv);
	}
	//	PPRINTF("%s",buff_store_to_SD);
}

//void data_SD_start(uint8_t year,uint8_t month,uint8_t day,uint8_t hour,uint8_t min,uint8_t sec,float roll2,float pitch2,float yaw2,float temp,uint16_t bat_mv)
void data_SD_start(uint8_t year,uint8_t month,uint8_t day,uint8_t hour,uint8_t min,uint8_t sec,float roll2,float pitch2,float temp,uint16_t bat_mv)
{
//	sprintf(buff_store_to_SD,"\n%d/%d/%d %02d:%02d:%02d Roll=%0.2f Pitch=%0.2f Yaw=%0.2f Tem=%0.2f BatmV=%d Start",year,month,day,hour,min,sec,(roll2),pitch2,yaw2,temp,bat_mv);
	sprintf(buff_store_to_SD,"\n%d/%d/%d %02d:%02d:%02d Roll=%0.2f Pitch=%0.2f Tem=%0.2f BatmV=%d Start",year,month,day,hour,min,sec,(roll2),pitch2,temp,bat_mv);
}

void data_SD_rssi(void)
{
	sprintf(rssi_store_to_SD," Rssi=%d",downlinkrssi);
}

static void Send( void )
{
	sensor_t sensor_data;
//	HAL_GPIO_WritePin(SD_PWR_EN_PORT,SD_PWR_EN_PIN,GPIO_PIN_SET);
	if(exti_flag==0)
	{
	  time_to_send_sum+=Store_DUTYCYCLE;
	}
	
	if(time_to_send_sum>=APP_TX_DUTYCYCLE)
	{
		time_to_send_flag=1;
		time_to_send_sum=0;
	}
	
	loop_status=1;
	
	read_angle();
	
	BSP_sensor_Read( &sensor_data );
	
	BACKUP_PRIMASK();
	DISABLE_IRQ( );
	
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_SET);
	HAL_Delay(20);		
			MX_FATFS_Init();
		
			if(f_mount(&fs, "", 0) != FR_OK)
	    PRINTF("2\r");
			
			if(f_open(&fil, (TCHAR const*)SDPath, FA_OPEN_ALWAYS | FA_READ | FA_WRITE) != FR_OK)
       PRINTF("open error\r");
			
			f_lseek (&fil , fil.fsize);
			
			if(fil.fsize>size_TSE_log)
			{
				Num_TSE_Log++;
				SDPath[8]=(Num_TSE_Log/100)+0x30;
			  SDPath[9]=(Num_TSE_Log/10)%10+0x30;
			  SDPath[10]=Num_TSE_Log%10+0x30;
			}
			
//			data_SD(sensor_data.year,sensor_data.mon,sensor_data.day,sensor_data.hour,sensor_data.min,sensor_data.sec,roll,pitch,yaw,sensor_data.temp_ds,sensor_data.bat);
			data_SD(sensor_data.year,sensor_data.mon,sensor_data.day,sensor_data.hour,sensor_data.min,sensor_data.sec,roll,pitch,sensor_data.temp_ds,sensor_data.bat);
			f_puts(buff_store_to_SD, &fil);
			
			if(f_close(&fil) != FR_OK)
       PRINTF("close error\r");
			
			if(f_mount(NULL, "", 1) != FR_OK) 
	    PRINTF("7\r");
						
						
	  HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_RESET);

	RESTORE_PRIMASK( );	
			
	if(exti_flag==1)
	{
		shake_roll=roll;
		shake_pitch=pitch;
		shake_yaw=yaw;
	}
	
  if((exti_flag==1 &&exti_de==0) || exti_confirm_status==1)
  {
		exti_flag=0;
		uplinkstatus=2;
		PPRINTF("\n\r%d/%d/%d %02d:%02d:%02d\n\r",sensor_data.year,sensor_data.mon,sensor_data.day,sensor_data.hour,sensor_data.min,sensor_data.sec);
//	  PPRINTF("Roll:%0.2f Pitch:%0.2f Yaw:%0.2f Tem:%0.2f\n\r",roll,pitch,yaw,sensor_data.temp_ds);
		PPRINTF("Roll:%0.2f Pitch:%0.2f Tem:%0.2f\n\r",roll,pitch,sensor_data.temp_ds);
	  PPRINTF("***** UpLinkCounter= %d *****\n\r",uplinkcounter);
//		if(prepare_to_send((sensor_data.bat/1000.0),shake_roll,shake_pitch,shake_yaw,Store_DUTYCYCLE/60000,APP_TX_DUTYCYCLE/60000,uplinkstatus,sensor_data.temp_ds)==0)
		if(prepare_to_send((sensor_data.bat/1000.0),shake_roll,shake_pitch,Store_DUTYCYCLE/60000,APP_TX_DUTYCYCLE/60000,uplinkstatus,sensor_data.temp_ds)==0)
		{
			uplinkcounter++;
		}
  }	 
	else if(time_to_send_flag==1)
	{
		time_to_send_flag=0;
		PPRINTF("\n\r%d/%d/%d %02d:%02d:%02d\n\r",sensor_data.year,sensor_data.mon,sensor_data.day,sensor_data.hour,sensor_data.min,sensor_data.sec);
//	  PPRINTF("Roll:%0.2f Pitch:%0.2f Yaw:%0.2f Tem:%0.2f\n\r",roll,pitch,yaw,sensor_data.temp_ds);
		PPRINTF("Roll:%0.2f Pitch:%0.2f Tem:%0.2f\n\r",roll,pitch,sensor_data.temp_ds);
	  PPRINTF("***** UpLinkCounter= %d *****\n\r",uplinkcounter);
		if((-Angle_change_threshold>=roll-roll_old)||(roll-roll_old>=Angle_change_threshold)||(-Angle_change_threshold>=pitch-pitch_old)||(pitch-pitch_old>=Angle_change_threshold))
		{
			uplinkstatus=1;
		}
		else
		{
			uplinkstatus=0;
		}
		
//		if(prepare_to_send((sensor_data.bat/1000.0),roll,pitch,yaw,Store_DUTYCYCLE/60000,APP_TX_DUTYCYCLE/60000,uplinkstatus,sensor_data.temp_ds)==0)
		if(prepare_to_send((sensor_data.bat/1000.0),roll,pitch,Store_DUTYCYCLE/60000,APP_TX_DUTYCYCLE/60000,uplinkstatus,sensor_data.temp_ds)==0)
		{
			uplinkcounter++;
		}
  }
	else
	{
		if((-Angle_change_threshold>=roll-roll_old)||(roll-roll_old>=Angle_change_threshold)||(-Angle_change_threshold>=pitch-pitch_old)||(pitch-pitch_old>=Angle_change_threshold))
		{
			uplinkstatus=1;
			PPRINTF("\n\r%d/%d/%d %02d:%02d:%02d\n\r",sensor_data.year,sensor_data.mon,sensor_data.day,sensor_data.hour,sensor_data.min,sensor_data.sec);
//	    PPRINTF("Roll:%0.2f Pitch:%0.2f Yaw:%0.2f Tem:%0.2f\n\r",roll,pitch,yaw,sensor_data.temp_ds);
			PPRINTF("Roll:%0.2f Pitch:%0.2f Tem:%0.2f\n\r",roll,pitch,sensor_data.temp_ds);
	    PPRINTF("***** UpLinkCounter= %d *****\n\r",uplinkcounter);
//			if(prepare_to_send((sensor_data.bat/1000.0),roll,pitch,yaw,Store_DUTYCYCLE/60000,APP_TX_DUTYCYCLE/60000,uplinkstatus,sensor_data.temp_ds)==0)
			if(prepare_to_send((sensor_data.bat/1000.0),roll,pitch,Store_DUTYCYCLE/60000,APP_TX_DUTYCYCLE/60000,uplinkstatus,sensor_data.temp_ds)==0)
			{
				uplinkcounter++;
			}
		}
		else 
		{
			if(lora_send_initialized==1)
			{	
				uplinkstatus=0;
				PPRINTF("%d/%d/%d %02d:%02d:%02d\n\r",sensor_data.year,sensor_data.mon,sensor_data.day,sensor_data.hour,sensor_data.min,sensor_data.sec);
//				PPRINTF("Roll:%0.2f Pitch:%0.2f Yaw:%0.2f Tem:%0.2f\n\r",roll,pitch,yaw,sensor_data.temp_ds);							
        PPRINTF("Roll:%0.2f Pitch:%0.2f Tem:%0.2f\n\r",roll,pitch,sensor_data.temp_ds);
				PPRINTF("***** UpLinkCounter= %d *****\n\r",uplinkcounter);
//				if(prepare_to_send((sensor_data.bat/1000.0),roll,pitch,yaw,Store_DUTYCYCLE/60000,APP_TX_DUTYCYCLE/60000,uplinkstatus,sensor_data.temp_ds)==0)
				if(prepare_to_send((sensor_data.bat/1000.0),roll,pitch,Store_DUTYCYCLE/60000,APP_TX_DUTYCYCLE/60000,uplinkstatus,sensor_data.temp_ds)==0)
				{
					uplinkcounter++;
				}
			}
		}
	}
	
//		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_SET);
//	  HAL_Delay(20);
	
	
//    if(ACK_status==1)
//    {	
//			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_SET);
//	    HAL_Delay(20);
//			BACKUP_PRIMASK();
//	    DISABLE_IRQ( );
////			MX_FATFS_Init();
//		
//			if(f_mount(&fs, "", 0) != FR_OK)
//			PRINTF("2\r");
//			
//			if(f_open(&fil, (TCHAR const*)SDPath, FA_OPEN_ALWAYS | FA_READ | FA_WRITE) != FR_OK)
//			 PRINTF("open error\r");
//			
//			f_lseek (&fil , fil.fsize);
//			
//			if(fil.fsize>size_TSE_log)
//			{
//				Num_TSE_Log++;
//				SDPath[8]=(Num_TSE_Log/100)+0x30;
//				SDPath[9]=(Num_TSE_Log/10)%10+0x30;
//				SDPath[10]=Num_TSE_Log%10+0x30;
//			}
//			
//			data_SD_rssi();
//			
//			f_puts(rssi_store_to_SD, &fil);
//			
//			if(f_close(&fil) != FR_OK)
//			 PRINTF("close error\r");
//			
//			if(f_mount(NULL, "", 1) != FR_OK) 
//			PRINTF("7\r");	

//      RESTORE_PRIMASK( );				
//		}
//	
//  HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_RESET);		
		
	if(lora_send_initialized==1)
	{
		lora_send_initialized=0;
	  time_to_send_sum=0;
	}
  
  loop_status=0;
	loop_times_refresh_timer=0;	
}

static void NBDownLinkDataControl( sReceivedData_t *receivedata )
{
	loop_status=1;
	
	if(receivedata->DataSize>14)
	{
		return;
	}
	
	PPRINTF("rxdata:");

	for(int i=0;i<receivedata->DataSize;i++)
	{
	  PPRINTF("%c",receivedata->Buffer[i]);
	}
	PPRINTF("\r");

	for(int i=0;i<receivedata->DataSize;i++)
	{
		if(receivedata->Buffer[i]>=0x30 && receivedata->Buffer[i]<=0x39)
		{
			receivedata->Buffer[i]=receivedata->Buffer[i]-0x30;
		}
		else if(receivedata->Buffer[i]>=0x41 && receivedata->Buffer[i]<=0x46)
		{
			receivedata->Buffer[i]=receivedata->Buffer[i]-0x37;
		}
		else if(receivedata->Buffer[i]>=0x61 && receivedata->Buffer[i]<=0x66)
		{
			receivedata->Buffer[i]=receivedata->Buffer[i]-0x57;
		}
		else
			receivedata->Buffer[i]=0;
  }
	
	for(int i=0,j=0;i<receivedata->DataSize;j++)
	{
		AppData[j]=receivedata->Buffer[i]<<4 | receivedata->Buffer[i+1];
		i=i+2;
	}
	
	dataSize=receivedata->DataSize/2;

	switch(AppData[0] & 0xff)
	{
		case 1:
		{
			if( dataSize == 2 )
			{
				if(AppData[1]==0xFF)
				{
					NVIC_SystemReset();
				}
			}
			break;
		}
		
		case 2:
		{
			if( dataSize == 4 )
			{
				uint32_t a_duty;
				if(AppData[1]==0x00&&AppData[2]==0x00&&AppData[3]==0x00)
				{
					PPRINTF("TDC setting error\n\r");
				}
				else
				{							
					ServerSetTDC=( AppData[1]<<16 | AppData[2]<<8 | AppData[3] );//S
					a_duty=ServerSetTDC*1000;
					if(a_duty%Store_DUTYCYCLE!=0)
					{
						PPRINTF("TDC setting error,STDC is %d ms now\r",Store_DUTYCYCLE);
					}
					else
					{
						if(a_duty>=180000)
						{
						APP_TDC_flag=1;
						APP_TX_DUTYCYCLE=a_duty;
						}
						else
							PPRINTF("TDC setting needs to be high than 3min\n\r");
					}
				}
			}
			break;
		}
		
		case 3:
		{
			if( dataSize == 2 )
			{
				if(AppData[1]==0x01||AppData[1]==0x02)
				{
					if(AppData[1]==0x01)
					{
					 exti_de=0;GPIO_ENABLE_IRQ();exti_open_status=1;
					}
					else if(AppData[1]==0x02)
					{
						exti_de=1;GPIO_EXTI_IoDeInit();exti_open_status=0;exti_flag=0;
					}
					EEPROM_Store_Config();
			  }
			}
			break;
		}
		
		case 4:
		{
			if( dataSize == 2 )
			{
				Angle_change_threshold=AppData[1];
				EEPROM_Store_Config();
			}
			break;
		}
		
		case 5:
		{
			uint8_t y,mon,d,h,m,s;
			struct tm localtime;
			uint32_t timestamp;
	    SysTime_t sysTime = { 0 };
	
			if( dataSize == 7 )
			{
				y=BCD_TO_HEX2(AppData[1]);
				mon=BCD_TO_HEX2(AppData[2]);
				d=BCD_TO_HEX2(AppData[3]);
				h=BCD_TO_HEX2(AppData[4]);
				m=BCD_TO_HEX2(AppData[5]);
				s=BCD_TO_HEX2(AppData[6]);
					
				localtime.tm_year=y+100;
				localtime.tm_mon=mon-1;
				localtime.tm_mday=d;
				localtime.tm_hour=h;
				localtime.tm_min=m;
				localtime.tm_sec=s;
				timestamp=SysTimeMkTime(&localtime);
				
				if(timestamp>1611878400)//20210129 00:00:00
				{
					sysTime.Seconds=timestamp;
					SysTimeSet( sysTime );	
				}
			}
			break;
		}
		
		case 6:
		{
			if( dataSize == 2 )
			{
				if(AppData[1]==0x01)
				{
					roll_old=roll;
					pitch_old=pitch;
					
					roll2=(int)(roll*100);pitch2=(int)(pitch*100);
					internal_angle=roll2<<16|(pitch2&0xffff);		

					EEPROM_program(0x80800D4,&internal_angle,1);
				}
			}
			break;
		}
		
		case 7:
		{
			if( dataSize == 4 )
			{
				uint32_t s_duty;
				
				if(AppData[1]==0x00&&AppData[2]==0x00&&AppData[3]==0x00)
				{
					PPRINTF("STDC setting error\n\r");
				}
				else
				{					   
					ServerSetTDC=( AppData[1]<<16 | AppData[2]<<8 | AppData[3] );//S
					s_duty=ServerSetTDC*1000;
					if(APP_TX_DUTYCYCLE%s_duty!=0)
					{
						PPRINTF("STDC setting error,TDC is %d ms now\r",APP_TX_DUTYCYCLE);
					}
					else
					{
						if(s_duty>=180000)
						{
						Store_TDC_flag=1;
						Store_DUTYCYCLE=s_duty;
						}
						else
							PPRINTF("STDC setting needs to be high than 3min\n\r");
					}							
				}
			}
			break;
		}
		
		case 8:
		{				
			if( dataSize == 2 )
			{
				if(AppData[1]==0x01)
				{
					downlink_control_WTRT();
				}
			}
			break;
		}
		
//		case 9:
//		{
//			if( dataSize == 2 )
//			{
//				time_mode=AppData[1];
//				Store_TDC_flag=1;
//				
//				if(time_mode==1)
//				{
//					APP_TX_DUTYCYCLE=43200000;
//					Store_DUTYCYCLE= 10800000;
//				}
//				else if(time_mode==3)
//				{
//					APP_TX_DUTYCYCLE= 3600000;
//					Store_DUTYCYCLE=  3600000;
//				}
//				else if(time_mode==4)
//				{
//					APP_TX_DUTYCYCLE=300000;
//					Store_DUTYCYCLE= 300000;
//				}
//				else if(time_mode==2)
//				{
//					APP_TX_DUTYCYCLE=10800000;
//					Store_DUTYCYCLE=  3600000;
//				}
//				else
//					Store_TDC_flag=0;				
//			}
//			break;
//		}
		
		case 0x0A:
		{
			if( dataSize == 7 )	
			{
				nb_config.Server_IP[0]=AppData[1];
				nb_config.Server_IP[1]=AppData[2];
				nb_config.Server_IP[2]=AppData[3];
				nb_config.Server_IP[3]=AppData[4];
				nb_config.Server_port=AppData[5]<<8|AppData[6];
				EEPROM_Store_key();
				HAL_Delay(100);
				NVIC_SystemReset();
			}			
		}
		
		case 0x0B:
		{
      if( dataSize == 7 )			
			{	
				uint32_t dutycycle_stdc,dutycycle_tdc;				

        dutycycle_stdc=AppData[1]<<16 | AppData[2]<<8 | AppData[3];
				dutycycle_tdc=AppData[4]<<16 | AppData[5]<<8 | AppData[6];
				
				dutycycle_stdc=dutycycle_stdc*1000;
				dutycycle_tdc=dutycycle_tdc*1000;
				
				if(dutycycle_stdc<180000||dutycycle_tdc<180000)
				{		
					PPRINTF("value must be high than or equal to 3min\r\n");					
				}
				else
				{				
					if(dutycycle_tdc%dutycycle_stdc!=0)
					{
						PPRINTF("Parameters need to be set to integer multiples\r\n");					
					}
					else
					{
						Store_TDC_flag=1;
						Store_DUTYCYCLE=dutycycle_stdc;
						APP_TX_DUTYCYCLE=dutycycle_tdc;
					}
			  }
			}
			break;
		}
			
    case 0x0C:
		{
			uint8_t times=0;
			
			if( dataSize == 2 )
			{
				if(AppData[1]==0x01)
				{		
					do
					{
						times++;
						if(NB_SetCFUN("0")==AT_OK)
						{
							break;
						}				
						
						HAL_Delay(5000);

					}while(times<5);
					
					do
					{
						times++;
						if(NB_SetNBAND("3,8")==AT_OK)
						{
							HAL_Delay(100);
							NVIC_SystemReset();
							break;
						}
						
						HAL_Delay(5000);
						
					}while(times<5);
				}
			}
			
			break;
		}

		case 0x0D:
		{				
			if( dataSize == 2 )
			{
				if(AppData[1]==0x02)
				{
					jy61_set_install_type(0);//level
				}
				else if(AppData[1]==0x01)
				{
					jy61_set_install_type(1);//vertical
				}
			}
			break;
		}
		
		default:
			break;
	}
		
	if(Store_TDC_flag==1 || APP_TDC_flag==1)
	{
	  	EEPROM_Store_Config();

		  TimerStop(&TxTimer);
      TimerSetValue( &TxTimer,  Store_DUTYCYCLE); 
      TimerStart( &TxTimer);
		  Store_TDC_flag=0;
		  APP_TDC_flag=0;
		
		  time_to_send_sum=0;
	}

	loop_status=0;
	loop_times_refresh_timer=0;
	
//	PPRINTF("rxdata:");

//	for(int i=0;i<dataSize;i++)
//	{
//	  PPRINTF("%c",buffer[i]);
//	}
//	PPRINTF("\r");
//	
//	for(int i=0;i<dataSize;i++)
//	{
//		if(buffer[i]>=0x30 && buffer[i]<=0x39)
//		{
//			buffer[i]=buffer[i]-0x30;
//		}
//		else if(buffer[i]>=0x41 && buffer[i]<=0x46)
//		{
//			buffer[i]=buffer[i]-0x37;
//		}
//		else if(buffer[i]>=0x61 && buffer[i]<=0x66)
//		{
//			buffer[i]=buffer[i]-0x57;
//		}
//		else
//			buffer[i]=0;
//  }
//	
//	for(int i=0,j=0;i<dataSize;j++)
//	{
//		AppData[j]=buffer[i]<<4 | buffer[i+1];
//		i=i+2;
//	}
//	
//	dataSize=dataSize/2;
//	
//	switch(AppData[0] & 0xff)
//	{
//		case 1:
//		{
//			if( dataSize == 2 )
//			{
//				if(AppData[1]==0xFF)
//				{
//					NVIC_SystemReset();
//				}
//			}
//			break;
//		}
//		
//		case 2:
//		{
//			if( dataSize == 4 )
//			{
//				uint32_t a_duty;
//				if(AppData[1]==0x00&&AppData[2]==0x00&&AppData[3]==0x00)
//				{
//					PPRINTF("TDC setting error\n\r");
//				}
//				else
//				{							
//					ServerSetTDC=( AppData[1]<<16 | AppData[2]<<8 | AppData[3] );//S
//					a_duty=ServerSetTDC*1000;
//					if(a_duty%Store_DUTYCYCLE!=0)
//					{
//						PPRINTF("TDC setting error,STDC is %d ms now\r",Store_DUTYCYCLE);
//					}
//					else
//					{
//						if(a_duty>=180000)
//						{
//						APP_TDC_flag=1;
//						APP_TX_DUTYCYCLE=a_duty;
//						}
//						else
//							PPRINTF("TDC setting needs to be high than 3min\n\r");
//					}
//				}
//			}
//			break;
//		}
//		
//		case 3:
//		{
//			if( dataSize == 2 )
//			{
//				if(AppData[1]==0x01)
//				{
//				 exti_de=0;GPIO_ENABLE_IRQ();
//				}
//				else if(AppData[1]==0x02)
//				{
//					exti_de=1;GPIO_EXTI_IoDeInit();exti_flag=0;
//				}
//			}
//			break;
//		}
//		
//		case 4:
//		{
//			if( dataSize == 2 )
//			{
//				Angle_change_threshold=AppData[1];
//				EEPROM_Store_Config();
//			}
//			break;
//		}
//		
//		case 5:
//		{
//			uint8_t y,mon,d,h,m,s;
//			
//			if( dataSize == 7 )
//			{
//				y=BCD_TO_HEX2(AppData[1]);
//				mon=BCD_TO_HEX2(AppData[2]);
//				d=BCD_TO_HEX2(AppData[3]);
//				h=BCD_TO_HEX2(AppData[4]);
//				m=BCD_TO_HEX2(AppData[5]);
//				s=BCD_TO_HEX2(AppData[6]);

//				RX8010_set_date(y,mon,d,h,m,s);
//			}
//			break;
//		}
//		
//		case 6:
//		{
//			if( dataSize == 2 )
//			{
//				if(AppData[1]==0x01)
//				{
//					roll_old=roll;
//					pitch_old=pitch;
//					
//					roll2=(int)(roll*100);pitch2=(int)(pitch*100);
//					internal_angle=roll2<<16|(pitch2&0xffff);		

//					EEPROM_program(0x80800D4,&internal_angle,1);
//				}
//			}
//			break;
//		}
//		
//		case 7:
//		{
//			if( dataSize == 4 )
//			{
//				uint32_t s_duty;
//				
//				if(AppData[1]==0x00&&AppData[2]==0x00&&AppData[3]==0x00)
//				{
//					PPRINTF("STDC setting error\n\r");
//				}
//				else
//				{					   
//					ServerSetTDC=( AppData[1]<<16 | AppData[2]<<8 | AppData[3] );//S
//					s_duty=ServerSetTDC*1000;
//					if(APP_TX_DUTYCYCLE%s_duty!=0)
//					{
//						PPRINTF("STDC setting error,TDC is %d ms now\r",APP_TX_DUTYCYCLE);
//					}
//					else
//					{
//						if(s_duty>180000)
//						{
//						Store_TDC_flag=1;
//						Store_DUTYCYCLE=s_duty;
//						}
//						else
//							PRINTF("STDC setting needs to be high than 3min\n\r");
//					}							
//				}
//			}
//			break;
//		}
//		
//		case 8:
//		{				
//			if( dataSize == 2 )
//			{
//				if(AppData[1]==0x01)
//				{
//					downlink_control_WTRT();
//				}
//			}
//			break;
//		}
//		
//		default:
//			break;
//	}
//	
//	if(Store_TDC_flag==1 || APP_TDC_flag==1)
//	{
//	  	EEPROM_Store_Config();

//		  TimerStop(&TxTimer);
//      TimerSetValue( &TxTimer,  Store_DUTYCYCLE); 
//      TimerStart( &TxTimer);
//		  Store_TDC_flag=0;
//		  APP_TDC_flag=0;
//		
//		  time_to_send_sum=0;
//	}
}

static void OnTxTimerEvent( void )
{
	TimerSetValue( &TxTimer,  Store_DUTYCYCLE);
	
  /*Wait for next tx slot*/
  TimerStart( &TxTimer);
	
	is_time_to_store=1;
}

static void NBStartTx(TxEventType_t EventType)
{
  if (EventType == TX_ON_TIMER)
  {
    /* send everytime timer elapses */
//    TimerInit( &TxTimer, OnTxTimerEvent );
    TimerSetValue( &TxTimer,  Store_DUTYCYCLE); 
    OnTxTimerEvent();
  }
}

static void OnNeulTimerEvent( void )
{
  /*Wait for next tx slot*/
  TimerStop( &NeulTimer);
	HAL_Delay(100);
	HAL_NVIC_SystemReset();
}

static void NBStartNeul(TxEventType_t EventType)
{
  if (EventType == TX_ON_EVENT)
  {
    /* send everytime timer elapses */
    TimerInit( &NeulTimer, OnNeulTimerEvent );
    TimerSetValue( &NeulTimer,  1800000);//30min 
		TimerStart( &NeulTimer );
  }
}

static void OnQueryNetworkActivatedTimerEvent( void )
{
	TimerSetValue( &QueryNetworkActivatedTimer,  5000);
	
  TimerStart( &QueryNetworkActivatedTimer);
	
	is_time_to_query=1;
}

static void NBStartQueryNetworkActivated(TxEventType_t EventType)
{
  if (EventType == TX_ON_EVENT)
  {
    /* send everytime timer elapses */
//    TimerInit( &QueryNetworkActivatedTimer, OnQueryNetworkActivatedTimerEvent );
    TimerSetValue( &QueryNetworkActivatedTimer,  5000); 
    TimerStart( &QueryNetworkActivatedTimer );
  }
}

static void read_angle(void)
{
	memset1((uint8_t *)rxbuff_wt, 0x00, 11);
	
	for(int i=0;i<11;i++)
	{
		rxbuff_wt[i]=0;
	}
	
	receive_angle_data(rxbuff_wt);
	
	roll1=(rxbuff_wt[3]<<8)|rxbuff_wt[2];
	if(roll1<0)
	{
		roll=(~roll1+1)/-32768.0*180;
	}
	else
	{
	  roll=roll1/32768.0*180;
	}
	
  pitch1=(rxbuff_wt[5]<<8)|rxbuff_wt[4];	
	if(pitch1<0)
	{
		pitch=(~pitch1+1)/-32768.0*180;
	}
	else
	{
		pitch=pitch1/32768.0*180;
	}	
	
	yaw1=(rxbuff_wt[7]<<8)|rxbuff_wt[6];	
	if(yaw1<0)
	{
		yaw=(~yaw1+1)/-32768.0*180;
	}
	else
	{
		yaw=yaw1/32768.0*180;
	}	
}

void ACT_event(void)
{
	if(act_exti_flag==1)
	{
		act_exti_flag=0;
		
    PRINTF("ACT event coming\r");		
		uint32_t currentTime = TimerGetCurrentTime();
		
		while(HAL_GPIO_ReadPin(GPIO_ACT_PORT,GPIO_ACT_PIN)==GPIO_PIN_RESET)
		{				
			if(TimerGetElapsedTime(currentTime) >= 100)//system reset,Activation Mode
			{ 
        NVIC_SystemReset();
				break;
			}			
    }
	}
}

void shake_event(void)
{
	if(exti_flag==1&&exti_de==0)
	{
		exti_confirm_status=1;
		TimerStop( &TxTimer);

//		__HAL_GPIO_EXTI_CLEAR_IT(GPIO_EXTI_PIN);
//		HAL_NVIC_DisableIRQ(EXTI2_3_IRQn);
		HAL_GPIO_DeInit(GPIO_EXTI_PORT,GPIO_EXTI_PIN);
//		PPRINTF("shake coming\r");
		ACK_status=0;
		time_to_send_sum=0;
		
		if(Attached==1)
		{
		  Send();
		}
	}
}

void get_date_time(void)
{
//	memset(query_data,0x00,sizeof(query_data));
	uint8_t year,month,day,hour,min,second,time_zone,times=0;
	
	while(times<3)
	{
		times++;
		
		if(NB_GetCCLK(query_data)==AT_OK)
		{
	//		PPRINTF("%s\r",query_data);
			
			if(strncmp("+CCLK", query_data, 5) == 0)
			{
				return_date_time=&query_data[6];//skip +CCLK:
				if (tiny_sscanf(return_date_time, "%d/%d/%d,%d:%d:%d+%d",
											&year, &month, &day, &hour,
											&min, &second,&time_zone) != 7)
					{
						
					}				
				
				if(time_zone)                        //东(+)时区处理 
				{ 
						if(hour+8<24)    hour+=8;//如果与格林尼治时间处于同一天则仅加小时即可 
						else                        //如果已经晚于格林尼治时间1天则进行日期处理 
						{ 
								hour    =   hour+8-24;        //先得出时间 
								if(month==1 || month==3 || month==5 || month==7 || month==8 || month==10)    //大月份(12月单独处理) 
								{ 
										if(day<31)    day++; 
										else 
										{ 
												day    =    1; 
												month    ++; 
										} 
								} 
								else if(month==4 || month==6 || month==9 || month==11)                //小月份2月单独处理) 
								{ 
										if(day<30)    day++; 
										else 
										{ 
												day    =    1; 
												month    ++; 
										} 
								} 
								else if(month==2)    //处理2月份 
								{ 
										if((day==29) || (day==28 && IsLeapYear(year)==0))        //本来是闰年且是2月29日 或者不是闰年且是2月28日 
										{ 
												day    =    1; 
												month    ++; 
										} 
										else    day++; 
								} 
								else if(month==12)    //处理12月份 
								{ 
										if(day<31)    day++; 
										else        //跨年最后一天 
										{               
												day    =    1; 
												month    =    1; 
												year    ++; 
										} 
								} 
						} 
				} 
				else 
				{     
						if(hour>=8)    hour    -=    8;    //如果与格林尼治时间处于同一天则仅减小时即可 
						else                        //如果已经早于格林尼治时间1天则进行日期处理 
						{ 
								hour    =    hour+24-8;        //先得出时间 
								if(month==2 || month==4 || month==6 || month==8 || month==9 || month==11)    //上月是大月份(1月单独处理) 
								{ 
										if(day>1)    day--; 
										else 
										{ 
												day    =    31; 
												month    --; 
										} 
								} 
								else if(month==5 || month==7 || month==10 || month==12)                //上月是小月份2月单独处理) 
								{ 
										if(day>1)    day--; 
										else 
										{ 
												day    =    30; 
												month    --; 
										} 
								} 
								else if(month==3)    //处理上个月是2月份 
								{ 
										if((day==1) && IsLeapYear(year)==0)                    //不是闰年 
										{ 
												day    =    28; 
												month    --; 
										} 
										else    day--; 
								} 
								else if(month==1)    //处理1月份 
								{ 
										if(day>1)    day--; 
										else        //新年第一天 
										{               
												day    =    31; 
												month    =    12; 
												year    --; 
										} 
								} 
						} 
				}         
			
					uint32_t timestamp;
					SysTime_t sysTime = { 0 };
					struct tm localtime;
					
					localtime.tm_year=year+100;
					localtime.tm_mon=month-1;
					localtime.tm_mday=day;
					localtime.tm_hour=hour;
					localtime.tm_min=min;
					localtime.tm_sec=second;
					timestamp=SysTimeMkTime(&localtime);
					sysTime.Seconds=timestamp;
					SysTimeSet( sysTime );	
					
					times=4;
			}
			else 
				PPRINTF("get real time error\r");
		}
  }
}

static void OnNojoinedTimerEvent( void )
{
	TimerSetValue( &NoJoinedTimer,  Store_DUTYCYCLE);
	
  /*Wait for next tx slot*/
  TimerStart( &NoJoinedTimer);
	
	no_joined_store_data_status=1;
}

static void StartNojoinedStore(TxEventType_t EventType)
{
	if (EventType == TX_ON_EVENT)
  {
    /* send everytime timer elapses */
//    TimerInit( &NoJoinedTimer, OnNojoinedTimerEvent );
    TimerSetValue( &NoJoinedTimer,  Store_DUTYCYCLE); 
    TimerStart( &NoJoinedTimer);
  }
}

static void no_joined_store_data_to_SD(void)
{
	sensor_t sensor_data;
	
//	PRINTF("no join store data to sd card\r");
	
	loop_status=1;
	time_to_store_sum+=Store_DUTYCYCLE;
	
	if(time_to_store_sum>=APP_TX_DUTYCYCLE)
	{
		time_to_store_sum=0;
		NVIC_SystemReset();
	}
	
	read_angle();
	
	BACKUP_PRIMASK();
	DISABLE_IRQ( );
//	PRINTF("no joined\r");
	BSP_sensor_Read( &sensor_data );
	
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_SET);
	HAL_Delay(20);		
			MX_FATFS_Init();
		
			if(f_mount(&fs, "", 0) != FR_OK)
	    PRINTF("2\r");
			
			if(f_open(&fil, (TCHAR const*)SDPath, FA_OPEN_ALWAYS | FA_READ | FA_WRITE) != FR_OK)
       PRINTF("open error\r");
			
			f_lseek (&fil , fil.fsize);
			
			if(fil.fsize>size_TSE_log)
			{
				Num_TSE_Log++;
				SDPath[8]=(Num_TSE_Log/100)+0x30;
			  SDPath[9]=(Num_TSE_Log/10)%10+0x30;
			  SDPath[10]=Num_TSE_Log%10+0x30;
			}
			
//			data_SD(sensor_data.year,sensor_data.mon,sensor_data.day,sensor_data.hour,sensor_data.min,sensor_data.sec,roll,pitch,yaw,sensor_data.temp_ds,sensor_data.bat);
			data_SD(sensor_data.year,sensor_data.mon,sensor_data.day,sensor_data.hour,sensor_data.min,sensor_data.sec,roll,pitch,sensor_data.temp_ds,sensor_data.bat);
			f_puts(buff_store_to_SD, &fil);
			
			if(f_close(&fil) != FR_OK)
       PRINTF("close error\r");
			
			if(f_mount(NULL, "", 1) != FR_OK) 
	    PRINTF("7\r");
						
						
	  HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_RESET);

	RESTORE_PRIMASK( );	
		
//    PPRINTF("%d/%d/%d %02d:%02d:%02d\r",sensor_data.year,sensor_data.mon,sensor_data.day,sensor_data.hour,sensor_data.min,sensor_data.sec);
//		PPRINTF("Roll:%0.2f Pitch:%0.2f\n\r",(int)(roll*100)/100.0,(int)(pitch*100)/100.0);
			
		if((-Angle_change_threshold>=roll-roll_old)||(roll-roll_old>=Angle_change_threshold)||(-Angle_change_threshold>=pitch-pitch_old)||(pitch-pitch_old>=Angle_change_threshold))
		{
			NVIC_SystemReset();
	  }
		
		loop_status=0;
		loop_times_refresh_timer=0;
}

static uint8_t IsLeapYear(uint8_t iYear) 
{ 
    uint16_t    Year; 
    Year    =    2000+iYear; 
    if((Year&3)==0) 
    { 
        return ((Year%400==0) || (Year%100!=0)); 
    } 
     return 0; 
} 

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
