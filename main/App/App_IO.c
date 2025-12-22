
#include "App_IO.h"

// ----------------------------全局变量声明区域--------------------------------------

// ----------------------------全局变量声明区域--------------------------------------

// 两个密码缓冲区
static uint8_t first_buffer[100] = {0};

static uint8_t second_buffer[100] = {0};

// ----------------------------函数声明区域--------------------------------------

static void App_IO_Add_Admin(void);

static void App_IO_Del_Admin(void);

static void App_IO_Add_User(void);

static void App_IO_Del_User(void);

static void App_IO_Add_Finger(void);

static void App_IO_Del_Finger(void);

static void App_IO_Check_User(uint8_t keys[]);

static Com_Status App_IO_Check_Admin(void);

Com_Status App_IO_ReadKeys(uint8_t keys[]);


// ----------------------------函数声明区域--------------------------------------

//------------------------------------回调函数区---------------------------------

// 验证管理员密码回调函数的声明
callback_t admin_verify_cb = NULL;

// 验证管理员密码回调函数初始化
void App_IO_Reg_Adm_cb(callback_t cb)
{
    if (cb != NULL)
    {
        admin_verify_cb = cb;
    }
}

// 判断两次密码一样回调函数的声明
nvs_callback nvs_add_password = NULL;

// 判断两次密码一样回调函数的初始化
void App_IO_Reg_NVS_cb(nvs_callback cb)
{

    if (cb != NULL)
    {
        nvs_add_password = cb;
    }
}

//------------------------------------回调函数区---------------------------------

//----------------------------基本功能函数实现区域--------------------------------------

// 缓冲区清零函数
static void App_IO_Buffer_Clear(void)
{

    memset(first_buffer, 0, 100);

    memset(second_buffer, 0, 100);
}

// 读取输入函数
Com_Status App_IO_ReadKeys(uint8_t keys[])
{
    // 定义一个记录数字个数的变量
    uint8_t len = 0;

    // 定义一个变量用于计时连续连个按键之间的时间
    uint8_t timeOutCt = 0;

    while (1)
    {
        // 通过中断触发读取按键
        Touch_Key touchKey = Inf_SC12B_ReadKeyByIntr();

        // 判断是否有按键被按下
        if (touchKey == KEY_NO)
        {
            timeOutCt++;
            if (timeOutCt >= 100)
            {
                return Com_TIMEOUT;
            }
        }
        else
        {
            timeOutCt = 0;

            Inf_WS2812_LedOff();
            sayWaterDrop();
            Inf_WS2812_LedOn(touchKey, blue);

            // 判断具体是哪一类按键
            switch (touchKey)
            {
            case KEY_SHARP:
                return Com_OK;
            case KEY_M:
                return Com_ERROR;
            default:
                MY_LOGE("Key = %d", touchKey);
                if (len < 99)
                {
                    keys[len++] = touchKey + 48;
                }
                else
                {
                    sayWithoutInt();
                    sayIllegalOperation();
                    return Com_ERROR;
                }
                break;
            }
        }

        vTaskDelay(50);
    }
}

// 验证管理员密码函数
static Com_Status App_IO_Check_Admin(void)
{

    // 语音提示
    sayWithoutInt();
    sayInputAdminPassword();

    // 读取按键
    Com_Status comStatus = App_IO_ReadKeys(first_buffer);
    switch (comStatus)
    {
    case Com_ERROR:
        sayIllegalOperation();
        return Com_ERROR;
    case Com_OK:
        // 查询NVS中管理员密码
        size_t len = 100;
        esp_err_t err = Dri_NVS_ReadPwd(ADMIN_KEY, (char *)second_buffer, &len);
        if (err != ESP_OK)
        {
            return Com_ERROR;
        }
        else
        {
            if (strcmp((char *)first_buffer, (char *)second_buffer) == 0)
            {
                return Com_OK;
            }
            else
            {
                return Com_ERROR;
            }
        }
    case Com_TIMEOUT:
        return Com_TIMEOUT;
    default:
        return Com_ERROR;
    }
}

// 验证两次密码相同的函数
static void App_IO_Cmp_Password(char *key, char *value)
{
    if (strcmp(key, "ADMIN_PWD") == 0)
    {

        if (strcmp((char *)first_buffer, (char *)second_buffer) == 0)
        {
            esp_err_t err = Dri_NVS_WritePwd(ADMIN_KEY, (char *)first_buffer);
            if (err == ESP_OK)
            {
                sayAddSucc();
            }
            else
            {
                sayAddFail();
            }
        }
        else
        {
            sayAddFail();
        }
    }
    else if (strcmp(key, (char* )first_buffer) == 0)
    {
       
        // 判读两次输入的密码是否相同
        if (strcmp((char *)first_buffer, (char *)second_buffer) != 0)
        {
            sayAddFail();
            return;
        }

        // 将用户密码写入FLASH
        esp_err_t err = Dri_NVS_WritePwd((char *)first_buffer, "0");
        if (err == ESP_OK)
        {
            sayAddSucc();
        }
        else
        {
            sayAddFail();
        }
    }
}

// 管理员是否存在判断函数
static inline bool App_IO_AdminExists(void)
{
    return (Dri_NVS_IsPwdExists(ADMIN_KEY) == ESP_OK);
}

//----------------------------基本功能函数实现区域--------------------------------------


// --------------------四大基础功能函数---------------------------
static void App_IO_Add_Admin(void)
{

    if (App_IO_AdminExists())
    {
        sayAdminFull();
        return;
    }

    // 2.从键盘输入一串数字
    sayWithoutInt();
    sayAddAdmin();
    sayWithoutInt();
    sayInputAdminPassword();
    Com_Status comStatus = App_IO_ReadKeys(first_buffer);
    switch (comStatus)
    {
    case Com_ERROR:
        sayIllegalOperation();
        break;
    case Com_OK:
        // 3.再次输入一串数字
        sayInputAdminPasswordAgain();
        comStatus = App_IO_ReadKeys(second_buffer);
        switch (comStatus)
        {
        case Com_ERROR:
            sayIllegalOperation();
            break;
        case Com_OK:
            // 4.对比两次结果,根据结果处理
            App_IO_Cmp_Password("ADMIN_PWD", 0);
            break;
        default:
            break;
        }
    default:
        break;
    }

    // 清空缓存
    App_IO_Buffer_Clear();
}

static void App_IO_Del_Admin(void)
{
    if (!App_IO_AdminExists())
    {
        sayInvalid();
        return;
    }

    // 语音提示
    sayWithoutInt();
    sayDelAdmin();

    // 验证管理员
    Com_Status comStatus = admin_verify_cb();
    App_IO_Buffer_Clear();

    // 根据验证结果处理
    if (comStatus == Com_OK)
    {
        esp_err_t err = Dri_NVS_DeletePwd(ADMIN_KEY);
        if (err == ESP_OK)
        {
            sayDelSucc();
        }
        else
        {
            sayDelFail();
        }
    }
    else
    {
        sayDelFail();
    }
}

static void App_IO_Add_User(void)
{
    if (!App_IO_AdminExists())
    {
        sayInvalid();
        return;
    }

    // 语音提示
    sayWithoutInt();
    sayAddUser();

    // 管理员验证
    Com_Status comStatus = admin_verify_cb();
    App_IO_Buffer_Clear();
    if (comStatus != Com_OK)
    {
        sayAddFail();
        return;
    }

    // 键盘输入密码
    sayInputUserPassword();
    comStatus = App_IO_ReadKeys(first_buffer);
    if (comStatus == Com_ERROR)
    {
        sayIllegalOperation();
        return;
    }
    else if (comStatus == Com_TIMEOUT)
    {
        return;
    }

    // 再次从键盘输入密码
    sayInputUserPasswordAgain();
    comStatus = App_IO_ReadKeys(second_buffer);
    if (comStatus == Com_ERROR)
    {
        sayIllegalOperation();
        return;
    }
    else if (comStatus == Com_TIMEOUT)
    {
        return;
    }

   App_IO_Cmp_Password((char *)first_buffer, "0");

    // 情况缓存
    App_IO_Buffer_Clear();
}

static void App_IO_Del_User(void)
{
    if (!App_IO_AdminExists())
    {
        sayInvalid();
        return;
    }

    // 语音提示
    sayWithoutInt();
    sayDelUser();

    // 验证管理员
    Com_Status comStatus = admin_verify_cb();
    App_IO_Buffer_Clear();

    // 判断管理员验证结果并处理
    if (comStatus != Com_OK)
    {
        sayDelFail();
        return;
    }

    // 键盘输入用户密码
    sayInputUserPassword();
    comStatus = App_IO_ReadKeys(first_buffer);
    if (comStatus == Com_ERROR)
    {
        sayIllegalOperation();
        return;
    }
    else if (comStatus == Com_TIMEOUT)
    {
        return;
    }

    // 查询NVS中是否存在该用户密码
    esp_err_t err = Dri_NVS_IsPwdExists((char *)first_buffer);
    if (err != ESP_OK)
    {
        sayDelFail();
        return;
    }

    // 执行删除操作
    err = Dri_NVS_DeletePwd((char *)first_buffer);
    if (err == ESP_OK)
    {
        sayDelSucc();
    }
    else
    {
        sayDelFail();
    }

    // 清空缓存
    App_IO_Buffer_Clear();
}
// --------------------四大基础功能函数---------------------------

// 验证用户开锁函数
static void App_IO_Check_User(uint8_t keys[])
{
    // 判断密码是否存在于NVS中
    if (Dri_NVS_IsPwdExists((char *)keys) == ESP_OK)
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

// --------------------根据读取输入功能处理函数----------------------
void App_IO_HandleKeys(uint8_t keys[])
{
    // 取出字符串长度
    uint8_t len = strlen((char *)keys);

    if (len == 2) // 指令
    {
        if (keys[0] == '0' && keys[1] == '0')
        {
            App_IO_Add_Admin();
        }
        else if (keys[0] == '0' && keys[1] == '1')
        {
            App_IO_Del_Admin();
        }
        else if (keys[0] == '1' && keys[1] == '0')
        {
            App_IO_Add_User();
        }
        else if (keys[0] == '1' && keys[1] == '1')
        {
            App_IO_Del_User();
        }
        else if (keys[0] == '2' && keys[1] == '0')
        {
            App_IO_Add_Finger();
        }
        else if (keys[0] == '2' && keys[1] == '1')
        {
            App_IO_Del_Finger();
        }
        else if (keys[0] == '9' && keys[1] == '9')
        {
            Dri_NVS_DeleteAllPwd();
        }
        else if (keys[0] == '3' && keys[1] == '3')
        {
            App_Communication_OTA();
        }
        else
        {
            sayInvalid();
        }
    }
    else if (len >= 6 && len <= 8)
    {
        App_IO_Check_User(keys);
    }
    else
    {
        sayInvalid();
    }
}
// --------------------根据读取输入功能处理函数----------------------

// 添加指纹函数
static void App_IO_Add_Finger(void)
{
    // 验证管理员
    sayWithoutInt();
    sayAddUserFingerprint();
    Com_Status comStatus = admin_verify_cb();
    App_IO_Buffer_Clear();

    // 判断是否验证成功
    if (comStatus != Com_OK)
    {
        sayFingerprintAddFail();
    }
    else
    {
        // 任务通知
        xTaskNotify(fingerTaskHandler, (uint32_t)1, eSetValueWithOverwrite);
    }
}

// 删除指纹函数
static void App_IO_Del_Finger(void)
{
    // 验证管理员
    sayWithoutInt();
    sayDelUserFingerprint();
    Com_Status comStatus = admin_verify_cb();
    App_IO_Buffer_Clear();

    // 判断是否验证成功
    if (comStatus != Com_OK)
    {
        sayDelFail();
    }
    else
    {
        // 任务通知
        xTaskNotify(fingerTaskHandler, (uint32_t)2, eSetValueWithOverwrite);
    }
}

// 注册指纹函数
static void App_IO_RegFinger(void)
{

    gpio_intr_disable(FPM383_INTR_PIN);
    sayPlaceFinger();
    vTaskDelay(2000);

    // 获取最小可用ID
    int32_t id = Inf_FPM383_ReadMinId();
    MY_LOGE("AddID:%ld", id);

    // 判断ID是否可用
    if (id == -1)
    {
        sayFingerprintAddFail();
        esp_restart();
    }

    // 注册指纹
    Com_Status comStatus = Inf_FPM383_AddFinger(id);
    if (comStatus == Com_OK)
    {
        sayFingerprintAddSucc();
    }
    else
    {
        sayFingerprintAddFail();
    }
}

// 删除已注册指纹函数
static void App_IO_Del_RegFinger(void)
{
    gpio_intr_disable(FPM383_INTR_PIN);
    sayPlaceFinger();
    vTaskDelay(2000);

    // 获取当前放置手指指纹ID
    int32_t id = Inf_FPM383_GetFingerId();
    MY_LOGE("DelId:%ld", id);

    if (id == -1)
    {
        sayDelFail();
        esp_restart();
    }

    // 删除指定ID的指纹
    Com_Status comStatus = Inf_FPM383_DelFinger(id);
    if (comStatus == Com_OK)
    {
        sayDelSucc();
    }
    else
    {
        sayDelFail();
    }
}

// 验证指纹开门函数
static void App_IO_Finger_Open(void)
{
    // 验证指纹
    Com_Status comStatus = Inf_FPM383_CheckFinger();
    if (comStatus == Com_OK)
    {
        sayWithoutInt();
        sayFingerprintVerifySucc();
        sayWithoutInt();
        sayDoorOpen();

        Inf_WS2812_LedOnAll(cyan);

        Inf_BDR6120_OpenLock();

        Inf_WS2812_LedOff();
    }
    else
    {
        sayWithoutInt();
        sayFingerprintVerifyFail();
        sayWithoutInt();
        sayRetry();
    }
}

// -------------------指纹处理函数-------------------
void App_IO_HandleFinger(void)
{
    // 等待任务通知
    uint32_t action = 0;
    xTaskNotifyWait(UINT32_MAX, UINT32_MAX, &action, portMAX_DELAY);

    // 根据不同的通知值处理不同业务
    if (action == 1)
    {
        App_IO_RegFinger();
    }
    else if (action == 2)
    {
        App_IO_Del_RegFinger();
    }
    else if (action == 3)
    {
        App_IO_Finger_Open();
    }
    // 重新进入休眠模式,存在Bug,用重启代替
    // Inf_FPM383_Sleep();
    esp_restart();
}
// -------------------指纹处理函数-------------------

// 初始化函数
void App_IO_Init()
{

    Dri_NVS_Init();

    Inf_BDR6120_Init();

    Inf_SC12B_Init();

    Inf_WS2812_Init();

    Inf_WTN6170_Init();

    Inf_FPM383_Init();

    // 注册  管理员密码验证  回调函数
    App_IO_Reg_Adm_cb(App_IO_Check_Admin);

    App_IO_Reg_NVS_cb(App_IO_Cmp_Password);
}
