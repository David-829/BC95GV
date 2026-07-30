/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __COMMON_H__
#define __COMMON_H__

#include "stm32l0xx_hal.h"
#include "math.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "usart.h"
#include "adc.h"
#include "iwdg.h"
#include "i2c.h"

#include "at.h"
#include "time_server.h"
#include "battery_read.h"
#include "ds18b20.h"
#include "sht20.h"
#include "sht31.h"
#include "ch4.h"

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

#define AT_VERSION_STRING 	"v1.0.0"
#define stack 							"D-BC95-003"

#define UDP_PRO   0x02
#define MQTT_PRO  0x03
#define TCP_PRO   0x04


typedef enum
{
 model1 ='1',
 model2 ,
 model3 ,
 model4 ,
 model5 ,
 model6 ,
}model;

typedef struct
{
	uint16_t len;
	uint8_t* data;
}USART;

typedef struct
{
	uint8_t*		pwd;		   	 		//System password
	uint8_t			pwd_flag;		 		//Password correct flag
	uint8_t			fdr_flag;		 		//FDR flag
	uint8_t  		mod;				   	//mode
	uint8_t  		inmod;			   	//Interrupt mode
	uint32_t 		tdc;				   	//Send cycle
	uint32_t 		stdc;				   	//Send cycle
	uint16_t 		power_time;	 		//Power on time 
	uint16_t 		uplink_count; 	//Number of postings
	uint8_t  		cfm;					 	//Confirm mode flag
	uint16_t 		rxdl;				 		//Receiving time
	uint8_t     csq_time;
	USART				usart;
	uint8_t  		nband_flag;		 		
}SYSTEM;

typedef struct
{
	uint8_t  deui[16];
	uint8_t  add[70];
	uint8_t  add_ip[25];
	uint8_t  dns_add[26];
	uint8_t  apn[41];
	uint8_t  client[129];
	uint8_t  uname[129];
	uint8_t  pwd[201];
	uint8_t  pubtopic[129];
	uint8_t  subtopic[129];
	uint8_t  imsi[16];
	uint8_t  imsi2[16];
	uint8_t  deviceid[16];
}USER;

typedef struct
{
	uint8_t  	exit_state;
	uint8_t  	singal;
	uint32_t 	exit_count;
	uint32_t 	time_stamp;
	int 			temDs18b20_1;
	float 			humSHT;
	float 			temSHT;
	uint16_t 	batteryLevel_mV;
	uint16_t 	adc0;
	char*  		data;	
	uint16_t  data_len;
	uint16_t  ch4_data;	
}SENSOR;


#ifdef __cplusplus
}
#endif

extern SYSTEM sys;
extern SENSOR sensor;
extern USER user;

void product_information_print(void);
//void reboot_information_print(void);
void EX_GPIO_Init(uint8_t state);
void get_sensor_data(void);
void txPayLoadDeal(SENSOR* Sensor);
void txPayLoadDeal2(SENSOR* Sensor);
void rxPayLoadDeal(char* payload);
int hexToint(char *str);
uint16_t string_touint(void);
void StrToHex(char *pbDest, char *pszSrc, int nLen);
int countchar(char *str,char a);
void new_firmware_update(void);
void led_on_green(uint16_t time);
void led_on_blue(uint16_t time);
void led_on_blue_yellow(uint16_t time);
void led_on_yellow(uint16_t time);
void led_on_red();
void led_off_red();
void led_on_bat();
void led_off_bat();
uint8_t is_ipv4_addr(char *ip);
char* Int2String(int num,char *str);


#endif 
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
