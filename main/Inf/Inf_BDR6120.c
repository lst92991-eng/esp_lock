
#include "Inf_BDR6120.h"

/**
 * @description: 电机芯片引脚初始化
 */
void Inf_BDR6120_Init(void)
{
    // 1.创建GPIO配置信息结构体对象
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = (1 << BDR6120_INA | 1 << BDR6120_INB),
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
    }; 
    // 2.让配置信息生效
    gpio_config(&io_conf);

    // 3.初始状态设置为待命
    gpio_set_level(BDR6120_INA, 0);
    gpio_set_level(BDR6120_INB, 0);
}

/**
 * @description: 开锁并自动落锁
 */
void Inf_BDR6120_OpenLock(void)
{
    // 前进
    gpio_set_level(BDR6120_INA, 1);
    gpio_set_level(BDR6120_INB, 0);

    // 延时,保证电机转动可以将锁芯顶开
    vTaskDelay(1000);

    // 停止,并保持一段时间让用户可以开门
    gpio_set_level(BDR6120_INA, 1);
    gpio_set_level(BDR6120_INB, 1);
    vTaskDelay(1000);

    // 后退,落锁
    gpio_set_level(BDR6120_INA, 0);
    gpio_set_level(BDR6120_INB, 1);
    vTaskDelay(1000);

    // 最后恢复为待命状态
    gpio_set_level(BDR6120_INA, 0);
    gpio_set_level(BDR6120_INB, 0);
}
