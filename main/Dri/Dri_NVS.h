
#ifndef __DRI_NVS_H__
#define __DRI_NVS_H__

#include "nvs_flash.h"
#include "nvs.h"
#include "Com/Com_Debug.h"

void Dri_NVS_Init(void);

esp_err_t Dri_NVS_WritePwd(char *key, char *value);

esp_err_t Dri_NVS_ReadPwd(char *key, char *value, size_t *len);

esp_err_t Dri_NVS_DeletePwd(char *key);

esp_err_t Dri_NVS_DeleteAllPwd(void);

esp_err_t Dri_NVS_IsPwdExists(char *key);

#endif
