#include "ph.h"

static uint8_t send_buff_PH[10] = {0xFE,0x03,0x00,0x00,0x00,0x03,0x11,0xC4};

static uint8_t send_buff_PH_cali_4[10]  = {0xFF,0x06,0x00,0x0A,0x00,0x04,0xBD,0xD5};
static uint8_t send_buff_PH_cali_6[10]  = {0xFF,0x06,0x00,0x0A,0x00,0x06,0x3C,0x14};
static uint8_t send_buff_PH_cali_9[10]  = {0xFF,0x06,0x00,0x0A,0x00,0x09,0x7C,0x10};
static uint8_t send_buff_PH_cali_15[10] = {0xFF,0x06,0x00,0x0A,0x00,0x0F,0xFC,0x12};

extern uint8_t rxbuf_u1;
extern uint8_t rxDATA_u1[100];
extern uint8_t rxlen_u1 ;
extern uint16_t GetCRC16(uint8_t *ptr,  uint8_t len);
uint16_t phcal = 0;
extern float ph_value;
extern float tem_value;
extern uint16_t soil_tem_store,ph_store;
extern uint16_t GPIO_PIN_FLAGS_EN;
extern uint16_t GPIO_PIN_FLAGS_DIS;
bool phcal_flag = false;

void PH_Rest(void)
{
	rxlen_u1 = 0 ;
	memset(rxDATA_u1,0,sizeof(rxDATA_u1));
}

void PH_Init(void (*uart_Init)(void))
{
	  PH_Rest();
		uart_Init();

	GPIO_InitTypeDef GPIO_InitStruct={0};	
	__HAL_RCC_GPIOB_CLK_ENABLE();
	GPIO_InitStruct.Pin = GPIO_PIN_14 | GPIO_PIN_6;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);	
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);	
	

	__HAL_RCC_GPIOA_CLK_ENABLE();
	GPIO_InitStruct.Pin = GPIO_PIN_11;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_11,GPIO_PIN_RESET);
}


void PH_DeInit(void (*uart_Deinit)(void))
{
   uart_Deinit();
	
	GPIO_InitTypeDef GPIO_InitStruct={0};
	__HAL_RCC_GPIOA_CLK_ENABLE();
	GPIO_InitStruct.Pin = GPIO_PIN_11;
  GPIO_InitStruct.Mode  = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

void MAX3485ESA_IoInit(void)
{
	GPIO_InitTypeDef GPIO_InitStruct={0};
	
	GPIO_InitStruct.Pin = GPIO_PIN_3|GPIO_PIN_4;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF6_USART5;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

void MAX3485ESA_DeInit(void)
{
	GPIO_InitTypeDef GPIO_InitStruct={0};
	__HAL_RCC_GPIOB_CLK_ENABLE();
	GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_14 | GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

uint8_t PH_Connection_Test(void)
{
	uint8_t state=0;
	PH_Rest();	
//	HAL_UART_Receive_IT(&huart5,(uint8_t*)&rxbuf_u1,RXSIZE);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);//enable 485_send
	HAL_UART_Transmit(&huart5,send_buff_PH,8,100);	
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);//enable 485_Recive	
	HAL_Delay(500);
	if(rxDATA_u1[0] !=0x00)
		state = 1;
	
//	PH_Data_Read(10);	
	
	return state;
}

void PH_getData(void)
{
	PH_Rest();
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);//enable 485_send
	HAL_Delay(500);
	HAL_UART_Transmit(&huart5,send_buff_PH,8,100);	
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);//enable 485_Recive	
	HAL_Delay(1000);
//	PH_Data_Read(10);
	PH_Crc_Check();
	ph_value=(rxDATA_u1[3]<<8 | rxDATA_u1[4])/100.0;
	tem_value=(rxDATA_u1[7]<<8 | rxDATA_u1[8])/10.0;
	
//	 user_main_printf("PH =%.2f ",ph_value);
//	user_main_printf("tem =%.2f C",tem_value);	
	if(sys.tr_flag==1)
	{
	ph_store=(rxDATA_u1[3]<<8)|rxDATA_u1[4];
	soil_tem_store=(rxDATA_u1[7]<<8)|rxDATA_u1[8];
	}
}

uint16_t PH_Data_processing(uint8_t opt)
{
	if(opt == 0)
	{		
		user_main_printf("PH1:%.2f\r\n",(rxDATA_u1[3]<<8 | rxDATA_u1[4])/100.0);		
		return ((uint16_t)(rxDATA_u1[3]<<8 | rxDATA_u1[4]));
	}
	else if(opt == 1) 
	{
		user_main_printf("PH2:%.2f\r\n",(rxDATA_u1[5]<<8 | rxDATA_u1[6])/10.0);
		return ((uint16_t)(rxDATA_u1[5]<<8 | rxDATA_u1[6]));
	}
	else if(opt == 2)
	{
		user_main_printf("temp:%.2f\r\n",(rxDATA_u1[7]<<8 | rxDATA_u1[8])/10.0);
		return ((uint16_t)(rxDATA_u1[7]<<8 | rxDATA_u1[8]));
	}
	return 0;
}

void PH_Data_Read(uint8_t len)
{	
	user_main_printf("HEX:%02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\r\n",
            rxDATA_u1[0], rxDATA_u1[1], rxDATA_u1[2], rxDATA_u1[3],
	rxDATA_u1[4], rxDATA_u1[5], rxDATA_u1[6], rxDATA_u1[7],
	rxDATA_u1[8], rxDATA_u1[9], rxDATA_u1[10]);
}

void PH_Data_Read_Calibration(void)
{	
	user_main_printf("HEX:%02x %02x %02x %02x %02x %02x %02x %02x\r\n",
            rxDATA_u1[0], rxDATA_u1[1], rxDATA_u1[2], rxDATA_u1[3],
	rxDATA_u1[4], rxDATA_u1[5], rxDATA_u1[6], rxDATA_u1[7]);
}

uint8_t PH_Crc_Check(void)
{	
	uint16_t crc = GetCRC16((uint8_t*)rxDATA_u1,9);
	if(crc  == ((rxDATA_u1[9]<<8) |rxDATA_u1[10]))
		return HAL_OK;
	else
	{
		memset(rxDATA_u1,0,10);
		return !HAL_OK;
	}
}

void PH_Calibration(uint8_t n)
{	
	PH_Init(MAX3485ESA_IoInit);
	HAL_Delay(500);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_FLAGS_EN);	
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);//enable 485_send
	HAL_Delay(500);
	if(n==0x04)
	{
		HAL_UART_Transmit(&huart5,send_buff_PH_cali_4,8,100);	
	}
	else if(n==0x06)
	{
		HAL_UART_Transmit(&huart5,send_buff_PH_cali_6,8,100);	
	}
	else if(n==0x09)
	{
		HAL_UART_Transmit(&huart5,send_buff_PH_cali_9,8,100);	
	}
	else if(n==15)
	{
		HAL_UART_Transmit(&huart5,send_buff_PH_cali_15,8,100);	
	}
	
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);//enable 485_Recive	
	HAL_Delay(1000);
	PH_Data_Read_Calibration();
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_FLAGS_DIS);	
	PH_DeInit(MAX3485ESA_DeInit);
}
