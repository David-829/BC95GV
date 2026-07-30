#ifndef __PH_H
#define __PH_H

#include "common.h"

#ifdef __cplusplus
 extern "C" {
#endif



void PH_Rest(void);

void PH_Init(void (*uart_init)(void));
void PH_DeInit(void (*uart_Deinit)(void));
void MAX3485ESA_IoInit(void);
void MAX3485ESA_DeInit(void);
uint8_t PH_Connection_Test(void);
void PH_Data_Read(uint8_t len);
void PH_getData(void);
uint16_t PH_Data_processing(uint8_t opt);
uint8_t PH_Crc_Check(void);
void PH_Data_Read_Calibration(void);
void PH_Calibration(uint8_t n);
#ifdef __cplusplus
}
#endif

#endif

