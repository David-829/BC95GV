#ifndef __LMDS120_H
#define __LMDS120_H

#include "common.h"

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
 * @brief  
 *
 * @note
 * @retval None
 */

void bubleSort(uint16_t* data, uint8_t n);
void LMDS_memcpy(void);
void LMDS_Rest(void);
int LMDS_Data_processing(void);
void LMDS_getData(void);
void LMDS_Data_Read(void);
void LMDS_Init(void (*uart_init)(void),void (*uart_485_enable)(void));
void LMDS_DeInit(void(*uart_disable)(void),void(*uart_485_disable)(void));
void LMDS_Check_Sum(void);
void LMDS_setdistance(uint8_t state);
void LMDS_setalevel(uint8_t state);
void LMDS_setspeed(uint8_t state);
void LMDS_query(void);
void LMDS_Data_set(void);
uint8_t LMDS_Connection_Test(void);
void LMDS_query(void);
void LMDS_Data_set(void);
#ifdef __cplusplus
}
#endif

#endif

