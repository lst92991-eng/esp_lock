
#ifndef __INF_FPM383_H__
#define __INF_FPM383_H__

#include "driver/uart.h"
#include "string.h"
#include "driver/gpio.h"
#include "Com_Config.h"
#include "Com_Debug.h"

#define FPM383_TX_PIN GPIO_NUM_21
#define FPM383_RX_PIN GPIO_NUM_20
#define FPM383_INTR_PIN GPIO_NUM_10

extern uint8_t has_finger;
extern TaskHandle_t fingerTaskHandler;

void Inf_FPM383_Init(void);

void Inf_FPM383_Sleep(void);

void Inf_FPM383_PrintId(void);

int32_t Inf_FPM383_ReadMinId(void);

Com_Status Inf_FPM383_AddFinger(uint16_t id);

Com_Status Inf_FPM383_CheckFinger(void);

int32_t Inf_FPM383_GetFingerId(void);

Com_Status Inf_FPM383_DelFinger(uint16_t id);

Com_Status Inf_FPM383_DelAllFinger(void);

#endif
