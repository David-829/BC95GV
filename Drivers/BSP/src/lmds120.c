#include "lmds120.h"

extern uint8_t rxDATA_u1[100];
extern uint8_t rxbuf_u1;
extern uint8_t rxlen_u1;
uint16_t receive_data_process[8] = {0};
uint16_t receive_data_ult_check[30] = {0};
extern uint16_t ldds_store;
extern int ldds_value;

void bubleSort(uint16_t* data, uint8_t n) 
{
	uint16_t temp=0;
	for(uint8_t j=0;j<n-1;j++) 
	{
		for(uint8_t i=0;i<n-j-1;i++) 
		{
			if(data[i]>data[i+1]) 
			{
				temp = data[i];
				data[i] = data[i+1];
				data[i+1] = temp;
			}
		}
  }
}

void LMDS_memcpy(void)
{
	uint8_t j =0;
	for(uint8_t i=0;i<30;i++)
	{
		if(receive_data_ult_check[i]>=200)
		{		
			receive_data_process[j] = receive_data_ult_check[i];
			j++;
		}
		if(j>=7)
			break;
	}
}

void LMDS_Rest(void)
{
	rxlen_u1=0;
	memset(receive_data_process,0,sizeof(receive_data_process));
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
	memset(receive_data_ult_check,0,sizeof(receive_data_ult_check));
}

void LMDS_Init(void  (*uart_init)(void),void (*uart_485_enable)(void))
{
	LMDS_Rest();
	uart_init();
	if(uart_485_enable!=NULL)
		uart_485_enable();
}

void LMDS_DeInit(void(*uart_disable)(void),void(*uart_485_disable)(void))
{
	if(uart_disable != NULL)
		uart_disable();	
	if(uart_485_disable != NULL)
		uart_485_disable();
}

uint8_t LMDS_Connection_Test(void)
{
	uint8_t state=0;
	HAL_UART_Receive_IT(&huart1,&rxbuf_u1,1);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);			//enable txs0102	
	HAL_Delay(3000);
	if(rxDATA_u1[0] !=0x00 || rxDATA_u1[1] !=0x00 || rxDATA_u1[2] !=0x00 || rxDATA_u1[3] !=0x00)
		state = 1;
	
//	LMDS_Data_Read();
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);		//disable txs0102
	return state;
}

void LMDS_getData(void)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);		//enable txs0102
	HAL_Delay(7000);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);	 //disable txs0102
}

int LMDS_Data_processing(void)
{
	LMDS_Check_Sum();
	uint16_t	distanceSum=0;
	LMDS_memcpy();
	bubleSort(receive_data_process,6);
	distanceSum = (receive_data_process[4] +receive_data_process[1]+receive_data_process[2]+receive_data_process[3])/4;
	ldds_value=distanceSum;
	if(sys.tr_flag==1)
	{
		 if(distanceSum <200 || distanceSum >12000)
	  {
	    ldds_store=16383;
		}
	  else
	  {
	    ldds_store=distanceSum;
   	}
			
	}
	else
	{		
     if(distanceSum <200 || distanceSum >12000)
	  {
	  	distanceSum = 16383;
	    user_main_printf("distanceSum:invalid data\n");
   	}
	  else
	  {
	    user_main_printf("distanceSum:%d\n",distanceSum);	
   	}
	}
	return distanceSum;
}

void LMDS_Data_Read(void)
{	
	for(uint8_t i=0;i<16;i++)
	{
		user_main_printf("%.2x ",rxDATA_u1[i]);
	}
}

void LMDS_Check_Sum(void)
{
	uint8_t n=0,m=0;
	for(uint8_t i=0;i<100;i++)
	{
		if(rxDATA_u1[n] == 0xFF)
		{
			if(rxDATA_u1[n+3] == ((rxDATA_u1[n]+rxDATA_u1[n+1]+rxDATA_u1[n+2])&0x00FF))
			{
				receive_data_ult_check[m] = rxDATA_u1[n+1]*256+rxDATA_u1[n+2];
				if(receive_data_ult_check[m]>12000)
				{
					receive_data_ult_check[m]=0;
					n++;
				}
				else
				{
					n=n+4;
					m++;
				}		
			}
			else
				n++;
		}
		else
		{
			n++;
		}
		
		if(m>=30)
			break;
	}
}

