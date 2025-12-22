
#include "Inf_FPM383.h"

// 接收应答包容器
static uint8_t rece_data[100] = {0};

// 中断标志位
uint8_t has_finger = 0;

/**
 * @description: 中断服务函数
 * @param {void} *args
 * @return {*}
 */
static void Inf_FPM383_Intr_Handler(void *args)
{
    // has_finger = 1;
    int pxHigherPriorityTaskWoken = 5;
    xTaskNotifyFromISR(fingerTaskHandler, (uint32_t)3, eSetValueWithOverwrite, &pxHigherPriorityTaskWoken);
}

/**
 * @description: 补充校验和
 * @param {uint8_t} cmd  指令
 * @param {size_t} len   指令长度
 * @return {*}
 */
static void Inf_FPM383_AddCheckSum(uint8_t cmd[], size_t len)
{
    // 1.定义一个变量用于存放校验和
    uint16_t check_sum = 0;

    // 2.遍历累加
    for (uint8_t i = 6; i < len - 2; i++)
    {
        check_sum += cmd[i];
    }

    // 3.将校验和补充至指令中
    cmd[len - 2] = (check_sum >> 8);
    cmd[len - 1] = (check_sum >> 0);
}

/**
 * @description: 使用串口发送数据
 * @param {uint8_t} cmd  指令
 * @param {size_t} len   指令长度
 * @return {*}           是否成功
 */
static Com_Status Inf_FPM383_SendCmd(uint8_t cmd[], size_t len)
{
    int send_len = uart_write_bytes(UART_NUM_1, cmd, len);
    if (send_len == len)
    {
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}

/**
 * @description: 通过串口接收数据
 * @param {uint32_t} len       待接收数据长度
 * @param {uint32_t} time_out  超时时间
 * @return {*}                 接收成功与否
 */
static Com_Status Inf_FPM383_ReceData(uint32_t len, uint32_t time_out)
{
    memset(rece_data, 1, 100);
    int rece_len = uart_read_bytes(UART_NUM_1, rece_data, len, time_out);
    if (rece_len == len)
    {
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}

/**
 * @description: 指纹模块UART初始化
 * @return {*}
 */
void Inf_FPM383_Init(void)
{
    // 1.创建串口配置信息结构体对象
    const uart_config_t uart_config = {
        .baud_rate = 57600,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    // 2.安装UART驱动
    uart_driver_install(UART_NUM_1, 1024 * 2, 0, 0, NULL, 0);

    // 3.使配置信息生效
    uart_param_config(UART_NUM_1, &uart_config);

    // 4.设置引脚
    uart_set_pin(UART_NUM_1, FPM383_TX_PIN, FPM383_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    // 5.配置中断
    // 5.1 GPIO配置信息
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_POSEDGE,
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = 1 << FPM383_INTR_PIN,
        .pull_down_en = 1,
        .pull_up_en = 0,
    };

    // 5.2 让配置信息生效
    gpio_config(&io_conf);

    // 5.3 启用中断
    gpio_install_isr_service(0);

    // 5.4 注册中断服务函数
    gpio_isr_handler_add(FPM383_INTR_PIN, Inf_FPM383_Intr_Handler, NULL);

    // 5.5 关闭中断
    gpio_intr_disable(FPM383_INTR_PIN);

    //延时150ms
    vTaskDelay(150);

    // 5.5 进入休眠模式
    Inf_FPM383_Sleep();
}

/**
 * @description: 进入休眠模式
 * @return {*}
 */
void Inf_FPM383_Sleep(void)
{
    // 1.封装指令包
    uint8_t cmd[12] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x03,             // 包长度
        0x33,                   // 指令码
        0x00, 0x37,             // 校验和
    };

    do
    {
        MY_LOGE("进入休眠模式...");

        // 2.发送指令
        Inf_FPM383_SendCmd(cmd, 12);

        // 3.接收应答包
        Inf_FPM383_ReceData(12, 1000);

    } while (rece_data[9] != 0x00);

    // 开启中断
    gpio_intr_enable(FPM383_INTR_PIN);
}

/**
 * @description: 获取设备唯一ID,测试使用
 * @return {*}
 */
void Inf_FPM383_PrintId(void)
{
    // 1.封装指令包
    uint8_t cmd[13] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x04,             // 包长度
        0x34,                   // 指令码
        0x00,                   // 参数
        0x00, 0x39,             // 校验和
    };

    // 2.发送指令包
    Inf_FPM383_SendCmd(cmd, 13);

    // 3.接收应答包
    Inf_FPM383_ReceData(44, 2000);

    // 4.打印结果
    if (rece_data[9] == 0x00)
    {
        MY_LOGE("读取到唯一ID:%.32s", &rece_data[10]);
    }
    else
    {
        MY_LOGE("读取唯一ID失败...");
    }
}

/**
 * @description: 查询索引表获取最小可用ID
 * @return {*}
 */
int32_t Inf_FPM383_ReadMinId(void)
{
    // 1.封装指令包
    uint8_t cmd[13] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x04,             // 包长度
        0x1F,                   // 指令码
        0x00,                   // 页码
        '\0', '\0',             // 校验和
    };

    // 2.补充校验和
    Inf_FPM383_AddCheckSum(cmd, 13);

    // 3.发送指令包
    Inf_FPM383_SendCmd(cmd, 13);

    // 4.接收应答包
    Inf_FPM383_ReceData(44, 2000);

    // 5.判断是否读取索引表成功
    if (rece_data[9] != 0x00)
    {
        return -1;
    }

    // 遍历索引表,获取ID
    for (uint8_t i = 0; i < 32; i++)
    {
        // 取出单个字节
        uint8_t index = rece_data[i + 10];

        // 从低位遍历单个字节
        for (uint8_t j = 0; j < 8; j++)
        {
            if (index & 0x01)
            {
                index >>= 1;
            }
            else
            {
                return i * 8 + j;
            }
        }
    }

    // 遍历完所有索引信息,但是未找到可用ID,则返回-1
    return -1;
}

/**
 * @description: 录入指纹
 * @param {uint16_t} id  指纹ID
 * @return {*}
 */
Com_Status Inf_FPM383_AddFinger(uint16_t id)
{
    // 1.封装指令包
    uint8_t cmd[17] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x08,             // 包长度
        0x31,                   // 指令码
        '\0', '\0',             // ID号
        0x01,                   // 录入次数
        0x00, 0x33,             // 参数
        '\0', '\0',             // 校验和
    };

    // 2.补充指纹ID和校验和
    cmd[10] = (id >> 8);
    cmd[11] = (id >> 0);
    Inf_FPM383_AddCheckSum(cmd, 17);

    // 3.发送指令包
    Inf_FPM383_SendCmd(cmd, 17);

    // 4.接收应答包
    while (1)
    {
        Inf_FPM383_ReceData(14, 1000);

        if (rece_data[9] != 0x00)
        {
            return Com_ERROR;
        }
        else if (rece_data[10] == 0x06)
        {
            return Com_OK;
        }
    }
}

/**
 * @description: 验证指纹
 * @return {*}
 */
Com_Status Inf_FPM383_CheckFinger(void)
{
    // 1.封装指令包
    uint8_t cmd[17] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x08,             // 包长度
        0x32,                   // 指令码
        0x03,                   // 分数等级
        0xFF, 0xFF,             // ID号
        0x00, 0x06,             // 参数
        '\0', '\0',             // 校验和
    };

    // 2.补充指纹ID和校验和
    Inf_FPM383_AddCheckSum(cmd, 17);

    // 3.发送指令包
    Inf_FPM383_SendCmd(cmd, 17);

    // 4.接收应答包
    Inf_FPM383_ReceData(17, 1000);

    // 5.判断是否搜索到对应指纹
    if (rece_data[9] == 0x00)
    {
        MY_LOGE("CheckID:%d", rece_data[12]);
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}

/**
 * @description: 搜索指纹ID
 * @return {*}
 */
int32_t Inf_FPM383_GetFingerId(void)
{
    // 1.封装指令包
    uint8_t cmd[17] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x08,             // 包长度
        0x32,                   // 指令码
        0x03,                   // 分数等级
        0xFF, 0xFF,             // ID号
        0x00, 0x06,             // 参数
        '\0', '\0',             // 校验和
    };

    // 2.补充指纹ID和校验和
    Inf_FPM383_AddCheckSum(cmd, 17);

    // 3.发送指令包
    Inf_FPM383_SendCmd(cmd, 17);

    // 4.接收应答包
    Inf_FPM383_ReceData(17, 1000);

    // 5.判断是否搜索到对应指纹
    if (rece_data[9] == 0x00)
    {
        return rece_data[12];
    }
    else
    {
        return -1;
    }
}

/**
 * @description: 删除指定ID指纹
 * @param {uint16_t} id
 * @return {*}
 */
Com_Status Inf_FPM383_DelFinger(uint16_t id)
{
    // 1.封装指令包
    uint8_t cmd[16] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x07,             // 包长度
        0x0C,                   // 指令码
        '\0', '\0',             // ID号
        0x00, 0x01,             // 删除个数
        '\0', '\0',             // 校验和
    };

    // 2.补充指纹ID和校验和
    cmd[10] = (id >> 8);
    cmd[11] = (id >> 0);
    Inf_FPM383_AddCheckSum(cmd, 16);

    // 3.发送指令包
    Inf_FPM383_SendCmd(cmd, 16);

    // 4.接收应答包
    Inf_FPM383_ReceData(12, 1000);

    // 5.判断是否删除成功
    if (rece_data[9] == 0x00)
    {
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}

/**
 * @description: 清空指纹库
 * @return {*}
 */
Com_Status Inf_FPM383_DelAllFinger(void)
{
    // 1.封装指令包
    uint8_t cmd[12] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x03,             // 包长度
        0x0D,                   // 指令码
        0x00, 0x11,             // 校验和
    };

    // 2.发送指令包
    Inf_FPM383_SendCmd(cmd, 12);

    // 5.接收应答包
    Inf_FPM383_ReceData(12, 1000);

    // 5.判断是否删除成功
    if (rece_data[9] == 0x00)
    {
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }
}
