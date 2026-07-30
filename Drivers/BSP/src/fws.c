#include "fws.h"

static uint8_t send_buff_FWS[10] = {0xFE,0x03,0x00,0x00,0x00,0x02,0xD0,0x04};

uint8_t receive_buff_FWS[13] = {0};
uint8_t receive_data_FWS=0;
uint8_t receive_data_FWS_num=0;

void FWS_Rest(void)
{
	receive_data_FWS_num=0;
	memset(receive_buff_FWS,0,sizeof(receive_buff_FWS));
}

void FWS_Init(void (*uart_init)(void),void (*uart_485_enable)(void))
{
	FWS_Rest();
	if(uart_init!=NULL)
		uart_init();
	if(uart_485_enable!=NULL)
		uart_485_enable();
}

void FWS_DeInit(void(*uart_disable)(void),void(*uart_485_disable)(void))
{
	uart_disable();
	if(uart_485_disable!=NULL)
		uart_485_disable();
}

uint8_t FWS_Connection_Test(UART_HandleTypeDef *UartHandle)
{
	uint8_t state=0;
	HAL_UART_Receive_IT(&huart5,&receive_data_FWS,1);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);//enable 485_send
	HAL_UART_Transmit(&huart5,send_buff_FWS,8,100);	
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);//enable 485_Recive	
	HAL_Delay(500);
	if(receive_buff_FWS[0] !=0x00)
		state = 1;
	
//	FWS_Data_Read();	
	
	return state;
}

void FWS_getData(UART_HandleTypeDef *UartHandle)
{
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);//enable 485_send
	HAL_Delay(500);
	HAL_UART_Transmit(&huart5,send_buff_FWS,8,100);	
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);//enable 485_Recive	
	HAL_Delay(1000);
	FWS_Data_Read();
	FW_Crc_Check();
}

uint16_t FWS_Data_processing(uint8_t opt)
{
	if(opt == 0)
	{		
		user_main_printf("hum:%.1f\r\n",(receive_buff_FWS[3]<<8 | receive_buff_FWS[4])/10.0);		
		return ((uint16_t)(receive_buff_FWS[3]<<8 | receive_buff_FWS[4]));
	}
	else if(opt == 1) 
	{
		user_main_printf("temp:%.1f\r\n",(receive_buff_FWS[5]<<8 | receive_buff_FWS[6])/10.0);
		return ((uint16_t)(receive_buff_FWS[5]<<8 | receive_buff_FWS[6]));
	}

	return 0;
}

void FWS_Data_Read(void)
{	
	user_main_printf("HEX:%02x %02x %02x %02x %02x %02x %02x %02x %02x\r\n",
            receive_buff_FWS[0], receive_buff_FWS[1], receive_buff_FWS[2], receive_buff_FWS[3],
	receive_buff_FWS[4], receive_buff_FWS[5], receive_buff_FWS[6], receive_buff_FWS[7],receive_buff_FWS[8]);
}

uint8_t FW_Crc_Check(void)
{	
	uint16_t crc = GetCRC16((uint8_t*)receive_buff_FWS,7);
	if(crc  == ((receive_buff_FWS[7]<<8) |receive_buff_FWS[8]) )
		return HAL_OK;
	else
	{
		memset(receive_buff_FWS,0,10);
		return !HAL_OK;
	}
}
