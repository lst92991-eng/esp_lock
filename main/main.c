
#include <stdio.h>
#include "App_IO.h"
#include "App_Communication.h"
#include "Dri_Wifi.h"
#include "esp_heap_caps.h"

void App_Main_Key_Scan_Task(void *args);
void App_Main_Finger_Scan_Task(void *args);

TaskHandle_t fingerTaskHandler;

void app_main(void)
{
    // 按键&指纹模块初始化
    App_IO_Init();

    // 蓝牙模块初始化
    App_Communication_Init();

    // 创建按键任务
    xTaskCreate(App_Main_Key_Scan_Task,
                "Key_Scan_Task",
                32 * 1024,
                NULL,
                5,
                NULL);

    // 创建指纹任务
    xTaskCreate(App_Main_Finger_Scan_Task,
                "Finger_Scan_Task",
                32 * 1024,
                NULL,
                5,
                &fingerTaskHandler);
}

/**
 * @description: 指纹任务
 * @param {void} *args
 * @return {*}
 */
void App_Main_Finger_Scan_Task(void *args)
{
    while (1)
    {
        App_IO_HandleFinger();

        vTaskDelay(50);
    }
}

/**
 * @description: 扫描按键任务
 * @param {void} *args
 * @return {*}
 */
void App_Main_Key_Scan_Task(void *args)
{
    uint8_t keys[100] = {0};

    while (1)
    {
        Com_Status comStatus = App_IO_ReadKeys(keys);

        switch (comStatus)
        {
        case Com_OK:
            App_IO_HandleKeys(keys);
            MY_LOGE("Keys = %s", keys);
            break;
        case Com_ERROR:
            sayIllegalOperation();
            break;
        case Com_TIMEOUT:
            Inf_WS2812_LedOff();
            break;
        default:
            break;
        }

        memset(keys, 0, 100);

        vTaskDelay(50);
    }
}

// void app_main(void)
// {
//     MY_LOGE("Error Log...");
//     MY_LOGW("Warn Log...");
//     MY_LOGI("Info Log...");
//     MY_LOGD("Debug Log...");

//     // 蓝牙模块初始化
//     App_Communication_Init();

//     // 指纹模块测试
//     Inf_FPM383_Init();
//     Inf_FPM383_PrintId();

//     while (1)
//     {
//         if (has_finger)
//         {
//             has_finger = 0;
//             MY_LOGE("进入中断...");
//             Inf_FPM383_Sleep();
//         }

//         vTaskDelay(50);
//     }
// }

//     // // NVS测试
//     // Dri_NVS_Init();
//     // Dri_NVS_DeleteAllPwd();

//     // esp_err_t err = Dri_NVS_IsPwdExists("abc");
//     // if (err == ESP_OK)
//     // {
//     //     MY_LOGE("abc 存在!");
//     // }
//     // else
//     // {
//     //     MY_LOGE("abc 不存在!");
//     // }

//     // Dri_NVS_WritePwd("abc", "123456");

//     // err = Dri_NVS_IsPwdExists("abc");
//     // if (err == ESP_OK)
//     // {
//     //     MY_LOGE("abc 存在!");
//     // }
//     // else
//     // {
//     //     MY_LOGE("abc 不存在!");
//     // }

//     // // 读取数据
//     // char data[100] = {0};
//     // size_t len = 100;
//     // Dri_NVS_ReadPwd("abc", data, &len);

//     // MY_LOGE("data = %s,len = %d", data, len);

//     // // 电机测试
//     // // Inf_BDR6120_Init();
//     // // Inf_BDR6120_OpenLock();

//     // // 语音测试
//     // Inf_WTN6170_Init();
//     // // sayWithoutInt();
//     // // sayAddUserFingerprint();
//     // // sayWithoutInt();
//     // // sayInputAdminPasswordAgain();

//     // // 按键测试
//     // Inf_SC12B_Init();
//     // Inf_WS2812_Init();

//     // while (1)
//     // {
//     //     if (is_touch)
//     //     {
//     //         is_touch = 0;

//     //         Touch_Key touckKey = Inf_SC12B_ReadKey();
//     //         if (touckKey != KEY_NO)
//     //         {
//     //             Inf_WS2812_LedOff();
//     //             MY_LOGE("读取到的按键=%d", touckKey);
//     //             sayNum(touckKey);
//     //             Inf_WS2812_LedOn(touckKey, red);
//     //         }
//     //     }

//     //     vTaskDelay(10);
//     // }
// }
