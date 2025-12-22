
#include "Dri_NVS.h"

// 操作句柄声明
static nvs_handle_t my_handle;

/**
 * @description: NVS初始化
 * @return {*}
 */
void Dri_NVS_Init(void)
{
    // FLASH初始化
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    // 开启操作句柄
    nvs_open("pwd", NVS_READWRITE, &my_handle);
}

/**
 * @description: 写入密码
 * @param {char} *key   唯一标志
 * @param {char} *value
 * @return {*}
 */
esp_err_t Dri_NVS_WritePwd(char *key, char *value)
{
    return nvs_set_str(my_handle, key, value);
}

/**
 * @description: 读取密码
 * @param {char} *key
 * @param {char} *value
 * @return {*}
 */
esp_err_t Dri_NVS_ReadPwd(char *key, char *value, size_t *len)
{
    return nvs_get_str(my_handle, key, value, len);
}

/**
 * @description: 删除密码
 * @param {char} *key  密码
 * @return {*}
 */
esp_err_t Dri_NVS_DeletePwd(char *key)
{
    return nvs_erase_key(my_handle, key);
}

/**
 * @description: 删除所有密码
 * @return {*}
 */
esp_err_t Dri_NVS_DeleteAllPwd(void)
{
    return nvs_erase_all(my_handle);
}

/**
 * @description: 判断一个密码是否存在
 * @param {char} *key
 * @return {*}
 */
esp_err_t Dri_NVS_IsPwdExists(char *key)
{
    return nvs_find_key(my_handle, key, NULL);
}