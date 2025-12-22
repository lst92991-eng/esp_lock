
#ifndef __APP_COMMUNICATION_H__
#define __APP_COMMUNICATION_H__

#include "Dri_BT.h"
#include "Com_Config.h"
#include "Dri/Dri_NVS.h"
#include "Dri_Wifi.h"
#include "Inf/Inf_BDR6120.h"
#include "Inf/Inf_WTN6170.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_http_client.h"
#include "esp_https_ota.h"
#include "string.h"
#include "esp_crt_bundle.h"
#include "nvs.h"
#include "nvs_flash.h"
#include <sys/socket.h>

void App_Communication_Init(void);

void App_Communication_OTA(void);

#endif
