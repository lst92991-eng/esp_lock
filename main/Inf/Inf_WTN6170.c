#include "Inf_WTN6170.h"

/**
 * @description: 语音芯片初始化
 * @return {*}
 */
void Inf_WTN6170_Init(void)
{
    // 1.创建GPIO配置信息结构体对象
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = 1 << WTN6170_DATA,
        .pull_down_en = 0,
        .pull_up_en = 0,
    };

    // 2.让配置信息生效
    gpio_config(&io_conf);

    // 3.将数据线拉高
    WTN6170_DATA_H;

    // 4.延迟一会 100ms
    vTaskDelay(100);
}

/**
 * @description: 发送指令
 * @param {uint8_t} cmd 指令
 * @return {*}
 */
void Inf_WTN6170_SendCmd(uint8_t cmd)
{
    // 1.先拉低数据线,起始信号 10ms
    WTN6170_DATA_L;
    vTaskDelay(10);

    // 2.遍历发送数据,低位在前
    for (uint8_t i = 0; i < 8; i++)
    {
        if (cmd & 0x01)
        {
            WTN6170_DATA_H;
            usleep(600);
            WTN6170_DATA_L;
            usleep(200);
        }
        else
        {
            WTN6170_DATA_H;
            usleep(200);
            WTN6170_DATA_L;
            usleep(600);
        }

        // 右移一位
        cmd >>= 1;
    }

    // 3.拉高数据线,延迟一会
    WTN6170_DATA_H;
    vTaskDelay(10);
}