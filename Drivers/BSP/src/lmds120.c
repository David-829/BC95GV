#include "lmds120.h"

extern uint8_t rxDATA_u1[100];
extern uint8_t rxbuf_u1;
extern uint8_t rxlen_u1;
uint16_t receive_data_process[8] = {0};
uint16_t receive_data_ult_check[30] = {0};
static uint8_t send_buff[2] = {0x88};
static uint8_t send_set[5] = "set";
static uint8_t send_dis_5[10] = {0xAA,0x01,0x08 ,0x00 ,0x03,0x00 ,0x00 ,0x10 ,0x0B};
static uint8_t send_dis_10[10] = {0xAA,0x01,0x08 ,0x00 ,0x03,0x00 ,0x01 ,0xD1 ,0xCB};
static uint8_t send_acc_0[10] = {0xAA,0x01,0x0D ,0x00 ,0x03,0x00 ,0x00 ,0xDC ,0x0B};
static uint8_t send_acc_1[10] = {0xAA,0x01,0x0D ,0x00 ,0x03,0x00 ,0x01 ,0x1D ,0xCB};
static uint8_t send_acc_2[10] = {0xAA,0x01,0x0D ,0x00 ,0x03,0x00 ,0x02 ,0x5D ,0xCA};
static uint8_t send_speed_0[10] = {0xAA,0x01,0x0E ,0x00 ,0x03,0x00 ,0x00 ,0x98 ,0x0B};
static uint8_t send_speed_1[10] = {0xAA,0x01,0x0E ,0x00 ,0x03,0x00 ,0x01 ,0x59 ,0xCB};
static uint8_t send_speed_2[10] = {0xAA,0x01,0x0E ,0x00 ,0x03,0x00 ,0x02 ,0x19 ,0xCA};
static uint8_t send_query[10] = {0xAA,0x01,0x88 ,0x00 ,0x03,0x00 ,0x02 ,0x90 ,0x14};
extern uint16_t dis_delay1;
extern uint16_t dis_delay2;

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
	HAL_Delay(10);
	HAL_UART_Transmit(&huart1,send_buff,1,10);	
	HAL_Delay(3000);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);		//disable txs0102
	if(rxDATA_u1[0] !=0x00 || rxDATA_u1[1] !=0x00 || rxDATA_u1[2] !=0x00 || rxDATA_u1[3] !=0x00)
		state = 1;
	
//	LMDS_Data_Read();	
	return state;
}

void LMDS_getData(void)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);		//enable txs0102
	HAL_Delay(10);
	HAL_UART_Transmit(&huart1,send_buff,1,10);	
	HAL_Delay(dis_delay2);	
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);	 //disable txs0102
}

int LMDS_Data_processing(void)
{
	LMDS_Check_Sum();
	uint16_t	distanceSum=0;
	uint16_t	tem=0;	
	tem = receive_data_ult_check[0];
	for(uint8_t k=0;(tem <100 || tem >12000)&&k<2;k++)
	{
		HAL_Delay(1000);
		LMDS_Rest();
		LMDS_getData();	
	  LMDS_Check_Sum();	
		tem = receive_data_ult_check[0];
	}	
	distanceSum = receive_data_ult_check[0];	
	ldds_value=distanceSum;
	if(sys.tr_flag==1)
	{
		 if(distanceSum <100 || distanceSum >12000)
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
     if(distanceSum <100 || distanceSum >12000)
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
		printf("%.2x ",rxDATA_u1[i]);
	}
}

void LMDS_Data_query(void)
{	
	for(uint8_t i=0;i<9;i++)
	{
	  printf("%.2x ",rxDATA_u1[i]);
	}
}
void LMDS_Data_set(void)
{	
	for(uint8_t i=0;i<6;i++)
	{
	  printf("%.2x ",rxDATA_u1[i]);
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
//					n++;
				}
				break;				
//				else
//				{
//					n=n+4;
//					m++;
//				}		
			}
			else
				n++;
		}
		else
		{
			n++;
		}
		
//		if(m>=30)
//			break;
	}
}

void LMDS_setdistance(uint8_t state)
{
	LMDS_Rest();
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);		//enable txs0102
	HAL_UART_Transmit(&huart1,send_set,3,10);		
	HAL_Delay(110);
	HAL_UART_Transmit(&huart1,send_set,3,10);	
	HAL_Delay(100);
	if(state==5)
	{
	HAL_UART_Transmit(&huart1,send_dis_5,9,10);				
		HAL_Delay(dis_delay1);
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
	rxlen_u1=0;		
	HAL_UART_Transmit(&huart1,send_dis_5,9,10);		
	}
  else if(state==10)
	{
	HAL_UART_Transmit(&huart1,send_dis_10,9,10);			
		HAL_Delay(dis_delay1);
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
	rxlen_u1=0;		
	HAL_UART_Transmit(&huart1,send_dis_10,9,10);	
	}	
	HAL_Delay(dis_delay2);	
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);	 //disable txs0102
	LMDS_Data_set();
}

void LMDS_setalevel(uint8_t state)
{
	LMDS_Rest();
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);		//enable txs0102
	HAL_UART_Transmit(&huart1,send_set,3,10);	
	HAL_Delay(110);
	HAL_UART_Transmit(&huart1,send_set,3,10);	
	HAL_Delay(100);
	if(state==0)
	{
		HAL_UART_Transmit(&huart1,send_acc_0,9,10);			
		HAL_Delay(dis_delay1);
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
	rxlen_u1=0;		
		HAL_UART_Transmit(&huart1,send_acc_0,9,10);			
	}
  else if(state==1)
	{
		HAL_UART_Transmit(&huart1,send_acc_1,9,10);		
		HAL_Delay(dis_delay1);
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
	rxlen_u1=0;		
		HAL_UART_Transmit(&huart1,send_acc_1,9,10);		
	}
  else if(state==2)
	{
		HAL_UART_Transmit(&huart1,send_acc_2,9,10);		
		HAL_Delay(dis_delay1);
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
	rxlen_u1=0;		
		HAL_UART_Transmit(&huart1,send_acc_2,9,10);				
	}
	HAL_Delay(dis_delay2);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);	 //disable txs0102
	LMDS_Data_set();
}

void LMDS_setspeed(uint8_t state)
{
	LMDS_Rest();
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);		//enable txs0102
	HAL_UART_Transmit(&huart1,send_set,3,10);	
	HAL_Delay(110);
	HAL_UART_Transmit(&huart1,send_set,3,10);	
	HAL_Delay(100);		
	if(state==0)
	{
		HAL_UART_Transmit(&huart1,send_speed_0,9,10);		
	HAL_Delay(dis_delay1);
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
	rxlen_u1=0;		
		HAL_UART_Transmit(&huart1,send_speed_0,9,10);					
	}
  else if(state==1)
	{
		HAL_UART_Transmit(&huart1,send_speed_1,9,10);		
		HAL_Delay(dis_delay1);
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
	rxlen_u1=0;		
		HAL_UART_Transmit(&huart1,send_speed_1,9,10);				
	}
  else if(state==2)
	{
		HAL_UART_Transmit(&huart1,send_speed_2,9,10);			
		HAL_Delay(dis_delay1);
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
	rxlen_u1=0;		
		HAL_UART_Transmit(&huart1,send_speed_2,9,10);				
	}
	HAL_Delay(dis_delay2);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);	 //disable txs0102
	LMDS_Data_set();
}

void LMDS_query(void)
{
	LMDS_Rest();
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);		//enable txs0102
	HAL_UART_Transmit(&huart1,send_set,3,10);	
	HAL_Delay(110);
	HAL_UART_Transmit(&huart1,send_set,3,10);	
	HAL_Delay(100);		
		HAL_UART_Transmit(&huart1,send_query,9,10);		
	HAL_Delay(dis_delay1);
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
	rxlen_u1=0;
		HAL_UART_Transmit(&huart1,send_query,9,10);		
	HAL_Delay(dis_delay2);	
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);	 //disable txs0102
	LMDS_Data_query();
}
