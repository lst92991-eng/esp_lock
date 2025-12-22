
#include "App_Communication.h"

#define HASH_LEN 32
static void get_sha256_of_partitions(void)
{
    uint8_t sha_256[HASH_LEN] = {0};
    esp_partition_t partition;

    // get sha256 digest for bootloader
    partition.address = ESP_BOOTLOADER_OFFSET;
    partition.size = ESP_PARTITION_TABLE_OFFSET;
    partition.type = ESP_PARTITION_TYPE_APP;
    esp_partition_get_sha256(&partition, sha_256);

    // get sha256 digest for running partition
    esp_partition_get_sha256(esp_ota_get_running_partition(), sha_256);
}

#define TAG "ota"
/// 处理一系列的HTTP事件
esp_err_t _http_event_handler(esp_http_client_event_t *evt)
{
    switch (evt->event_id)
    {
    case HTTP_EVENT_ERROR:
        ESP_LOGD(TAG, "HTTP_EVENT_ERROR");
        break;
    case HTTP_EVENT_ON_CONNECTED:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_CONNECTED");
        break;
    case HTTP_EVENT_HEADER_SENT:
        ESP_LOGD(TAG, "HTTP_EVENT_HEADER_SENT");
        break;
    case HTTP_EVENT_ON_HEADER:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_HEADER, key=%s, value=%s", evt->header_key, evt->header_value);
        break;
    case HTTP_EVENT_ON_DATA:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_DATA, len=%d", evt->data_len);
        break;
    case HTTP_EVENT_ON_FINISH:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_FINISH");
        break;
    case HTTP_EVENT_DISCONNECTED:
        ESP_LOGD(TAG, "HTTP_EVENT_DISCONNECTED");
        break;
    case HTTP_EVENT_REDIRECT:
        ESP_LOGD(TAG, "HTTP_EVENT_REDIRECT");
        break;
    }
    return ESP_OK;
}

void App_Communication_RecvDataCb(uint8_t *data, uint16_t dataLen)
{
    MY_LOGE("接收到数据:%s,长度为:%d", data, dataLen);
    // 录入、删除以及验证密码 1_xxxxxx:录入  2_xxxxx:删除  3_xxxxx:验证
    uint8_t flag = data[0];
    uint8_t pwd[100] = {0};
    memcpy(pwd, &data[2], dataLen - 2);

    if (flag == '1') // 录入密码
    {
        Com_Status comStatus = Dri_NVS_WritePwd((char *)pwd, "1");
        if (comStatus == Com_OK)
        {
            sayPasswordAddSucc();
        }
        else
        {
            sayPasswordAddFail();
        }
    }
    else if (flag == '2')
    {
        Com_Status comStatus = Dri_NVS_DeletePwd((char *)pwd);
        if (comStatus == Com_OK)
        {
            sayDelSucc();
        }
        else
        {
            sayDelFail();
        }
    }
    else if (flag == '3')
    {
        Com_Status comStatus = Dri_NVS_IsPwdExists((char *)pwd);
        if (comStatus == Com_OK)
        {
            sayWithoutInt();
            sayVerifySucc();
            sayWithoutInt();
            sayDoorOpen();
            Inf_BDR6120_OpenLock();
        }
        else
        {
            sayWithoutInt();
            sayVerifyFail();
            sayWithoutInt();
            sayRetry();
        }
    }
}

void App_Communication_Init(void)
{
    Dri_BT_Init();
}

/**
 * @description: 下载ota用的二进制文件
 * @return {*}
 */
static void App_Communication_OTADownloadBin(void)
{
    /* 1. 获取分区信息 */
    get_sha256_of_partitions();

    esp_http_client_config_t config = {
        .url = "http://172.20.10.3:8080/hello-world.bin",
        .crt_bundle_attach = esp_crt_bundle_attach,
        .event_handler = NULL,
        .keep_alive_enable = true,
    };

    esp_https_ota_config_t ota_config = {
        .http_config = &config,
    };

    esp_https_ota(&ota_config);
}

/**
 * @description: 实现OTA操作
 * @return {*}
 */
void App_Communication_OTA(void)
{
    /* 1. 连接wifi */
    Dri_Wifi_Init();

    /* 2. ota升级   使用python启动个本地http-server 命令
          C:\esp\tools\idf-python\3.11.2\python -m http.server 8080
    */
    printf("ota开始升级\r\n");
    App_Communication_OTADownloadBin();
    printf("ota完成升级\r\n");

    /* 3. 关闭wifi */
    esp_wifi_stop();

    /* 4. 重启esp32 */
    esp_restart();
}
