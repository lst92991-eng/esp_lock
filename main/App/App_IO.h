
#ifndef __APP_IO_H__
#define __APP_IO_H__

#include "Com/Com_Debug.h"
#include "Com/Com_Config.h"
#include "Dri/Dri_NVS.h"
#include "Inf/Inf_BDR6120.h"
#include "Inf/Inf_WTN6170.h"
#include "Inf/Inf_SC12B.h"
#include "Inf/Inf_WS2812.h"
#include "Inf/Inf_FPM383.h"
#include "string.h"
#include "App_Communication.h"

#define ADMIN_KEY "ADMIN_PWD"




typedef Com_Status (*callback_t)(void);

void App_IO_Reg_Adm_cb(callback_t cb);

typedef void (*nvs_callback)(char* key, char* value);

void App_IO_Reg_NVS_cb(nvs_callback cb);


extern TaskHandle_t fingerTaskHandler;

Com_Status App_IO_ReadKeys(uint8_t keys[]);

void App_IO_HandleKeys(uint8_t keys[]);

void App_IO_HandleFinger(void);

void App_IO_Init();


#endif
