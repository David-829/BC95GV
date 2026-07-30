#ifndef __CH4_H
#define __CH4_H


#include "common.h"

#ifdef __cplusplus
 extern "C" {
#endif

#ifdef __cplusplus
}
#endif

void CH4_Rest(void);
void CH4_Init(void (*uart_init)(void));
void CH4_DeInit(void (*uart_Deinit)(void));
void MAX3485ESA_IoInit(void);
void MAX3485ESA_DeInit(void);
uint8_t CH4_Connection_Test(void);
void CH4_Data_Read(uint8_t len);
void CH4_getData(void);
uint16_t CH4_Data_processing(uint8_t opt);
uint8_t CH4_Crc_Check(void);
uint16_t GetCRC16(uint8_t *ptr,  uint8_t len);
#endif

