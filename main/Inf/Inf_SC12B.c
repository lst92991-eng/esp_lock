
#include "Inf_SC12B.h"

uint8_t is_touch = 0;

/**
 * @description: 引脚中断服务函数
 * @param {void} *args
 * @return {*}
 */
static void Inf_SC12B_Intr_Handler(void *args)
{
    is_touch = 1;
}

/**
 * @description: 向寄存器写入数据
 * @param {uint8_t} regAddr  寄存器地址
 * @param {uint8_t} data     待写入的数据
 * @return {*}
 */
static void Inf_SC12B_WriteData(uint8_t regAddr, uint8_t data)
{
    uint8_t regAndData[2] = {regAddr, data};
    i2c_master_write_to_device(I2C_NUM_0,
                               SC12B_ADDR,
                               regAndData,
                               2,
                               1000);
}

/**
 * @description: 读取寄存器中的数据
 * @param {uint8_t} regAddr  寄存器地址
 * @return {*}  寄存器中的数据
 */
static uint8_t Inf_SC12B_ReadData(uint8_t regAddr)
{
    uint8_t data = 0;
    i2c_master_write_read_device(I2C_NUM_0,
                                 SC12B_ADDR,
                                 &regAddr,
                                 1,
                                 &data,
                                 1,
                                 1000);

    return data;
}

/**
 * @description: 初始化
 * @return {*}
 */
void Inf_SC12B_Init(void)
{
    // 1.创建I2C配置信息结构体对象
    i2c_config_t i2c_conf = {
        .mode = I2C_MODE_MASTER,
        .scl_io_num = SC12B_SCL_PIN,
        .sda_io_num = SC12B_SDA_PIN,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };

    // 2.让配置信息生效
    i2c_param_config(I2C_NUM_0, &i2c_conf);

    // 3.安装驱动
    i2c_driver_install(I2C_NUM_0, i2c_conf.mode, 0, 0, 0);

    // 4.等待初始化完成
    vTaskDelay(300);

    // 5.修改灵敏度
    Inf_SC12B_WriteData(0x00, 0x25);
    Inf_SC12B_WriteData(0x01, 0x25);

    // 6.配置引脚中断
    // 6.1 配置中断引脚
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_POSEDGE,
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = 1 << SC12B_INTR_PIN,
        .pull_down_en = 1,
        .pull_up_en = 0,
    };
    gpio_config(&io_conf);

    // 6.2 安装中断服务
    gpio_install_isr_service(SC12B_INTR_PIN);

    // 6.3 给引脚绑定中断服务函数
    gpio_isr_handler_add(SC12B_INTR_PIN, Inf_SC12B_Intr_Handler, (void*)SC12B_INTR_PIN);
}

/**
 * @description: 读取寄存器计算按键值
 * @return {*}   按键值
 */
Touch_Key Inf_SC12B_ReadKey(void)
{
    // 定义初始值
    Touch_Key touchKey = KEY_NO;

    // 读取寄存器
    uint16_t regData = (Inf_SC12B_ReadData(0x08) << 8 | Inf_SC12B_ReadData(0x09));

    // 判断寄存器读取到的数据,分析哪个按键被按下
    switch (regData)
    {
    case 0x8000:
        touchKey = KEY_0;
        break;
    case 0x4000:
        touchKey = KEY_1;
        break;
    case 0x2000:
        touchKey = KEY_2;
        break;
    case 0x1000:
        touchKey = KEY_3;
        break;
    case 0x0800:
        touchKey = KEY_7;
        break;
    case 0x0400:
        touchKey = KEY_5;
        break;
    case 0x0200:
        touchKey = KEY_6;
        break;
    case 0x0100:
        touchKey = KEY_4;
        break;
    case 0x0080:
        touchKey = KEY_M;
        break;
    case 0x0040:
        touchKey = KEY_8;
        break;
    case 0x0020:
        touchKey = KEY_9;
        break;
    case 0x0010:
        touchKey = KEY_SHARP;
        break;
    default:
        break;
    }

    // 返回按键值
    return touchKey;
}

/**
 * @description: 通过检测中断读取按键
 * @return {*}
 */
Touch_Key Inf_SC12B_ReadKeyByIntr(void)
{
    Touch_Key touchKey = KEY_NO;
    if (is_touch)
    {
        is_touch = 0;
        touchKey = Inf_SC12B_ReadKey();
    }

    return touchKey;
}
