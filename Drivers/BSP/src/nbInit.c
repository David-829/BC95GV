#include "nbInit.h"

static uint8_t net_acc_status_led = 0;

NB nb = {.net_flag=no_status,.recieve_flag=0,.rxlen=0,.recieve_data={0},.imei={0},.imsi={0},.singal=0};

NB_TaskStatus nb_at_send(struct NBTASK *NB_Task)
{
	nb.recieve_flag = NB_BUSY;
	nb.rxlen = 0;
	if(NB_Task->cmd_num>= _AT_COAP_OPEN && NB_Task->cmd_num <= _AT_TCP_CLOSE)
		strcat(nb.recieve_data_server,nb.recieve_data);
	
	memset(nb.recieve_data,0,sizeof(nb.recieve_data));
	
	HAL_UART_Transmit_DMA(&hlpuart1,(uint8_t*)NB_Task->ATSendStr,NB_Task->len_string);
	
	uint32_t time = HAL_GetTick();
	while(HAL_GetTick() - time < NB_Task->time_out && nb.recieve_flag != NB_CMD_SUCC)
	{
		user_main_info("...");
	}
	
	nb.recieve_flag = NB_IDIE;	
	user_main_info("recieve data:%s",nb.recieve_data);
	
	if(strstr(nb.recieve_data,NB_Task->ATRecStrOK) != NULL)
		NB_Task->nb_cmd_status =  NB_CMD_SUCC;
	else if(strstr(nb.recieve_data,NB_Task->ATRecStrError) != NULL)
		NB_Task->nb_cmd_status =  NB_CMD_FAIL;
	else
		NB_Task->nb_cmd_status =  NB_ERROR;
	
	return NB_Task->nb_cmd_status;
}

/**
	* @brief  Empty function
  * @param  Instruction parameter
  * @retval NB_TaskStatus
  */
NB_TaskStatus nb_null_run(const char* param)
{
	return NB_CMD_FAIL;
}

