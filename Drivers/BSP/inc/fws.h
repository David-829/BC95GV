/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __FWS_H
#define __FWS_H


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

#ifdef __cplusplus
}
#endif

void FWS_Rest(void);
void FWS_Init(void (*uart_init)(void),void (*uart_485_enable)(void));
void FWS_DeInit(void(*uart_disable)(void),void(*uart_485_disable)(void));
uint8_t FWS_Connection_Test(UART_HandleTypeDef *UartHandle);
void FWS_Data_Read(void);
void FWS_getData(UART_HandleTypeDef *UartHandle);
uint16_t FWS_Data_processing(uint8_t opt);
uint8_t FW_Crc_Check(void);
#endif

