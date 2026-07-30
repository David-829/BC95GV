#include "ult.h"

static uint8_t receive_data[50] = {0};
static uint8_t receive_data_check[11] = {0};

extern uint8_t rxDATA_1[100];
extern uint8_t rxlen_1 ;

void ULT_Rest(void)
{
	rxlen_1 = 0 ;
	memset(rxDATA_1,0,sizeof(rxDATA_1));
}

void ULT_Init(void  (*uart_init)(void),void (*uart_485_enable)(void))
{
	ULT_Rest();
	uart_init();
	uart_485_enable();
}

void ULT_DeInit(void(*uart_disable)(void),void(*uart_485_disable)(void))
{
	uart_disable();	
	uart_485_disable();
}

uint8_t ULT_Connection_Test(UART_HandleTypeDef *UartHandle,void (*GPIO_OUT_Set)(uint8_t state))
{
	uint8_t state=0;
	GPIO_OUT_Set(1);			//enable txs0102
	HAL_Delay(2000);
	if(rxDATA_1[0] != 0xFF || rxDATA_1[1] != 0xFF || rxDATA_1[2] != 0xFF || rxDATA_1[3] != 0xFF)
		state = 1;
	GPIO_OUT_Set(0);		//disable txs0102	
	return state;
}

void ULT_getData(UART_HandleTypeDef *UartHandle,void (*GPIO_OUT_Set)(uint8_t state))
{
	GPIO_OUT_Set(1);		//enable txs0102
	HAL_Delay(2000);
	GPIO_OUT_Set(0);	 //disable txs0102	
	ULT_Data_Read();
}

int ULT_Data_processing(void)
{
	uint16_t distance=0,distanceSum=0;

	ULT_Check_Sum();
	for(uint8_t i=0;i<10;i++)
	{
		if(receive_data_check[i] == 1)
		{
			distance = receive_data[4*i+1]*256+receive_data[4*i+2];
			distanceSum = (distanceSum+distance)/2;
		}
	}
	
	user_main_printf("distance:%d",distanceSum);
	return distanceSum;
}

void ULT_Data_Read(void)
{
	for(uint8_t i=0;i<strlen((char*)receive_data);i++)
	{
		user_main_noln("%.2x ",receive_data[i]);
	}
}

void ULT_Check_Sum(void)
{
	for(uint8_t i=0;i<10;i++)
	{
		if(receive_data[4*i+3] == ((receive_data[4*i]+receive_data[4*i+1]+receive_data[4*i+2])&0x00FF))
			receive_data_check[i] = 1;
	}
}
