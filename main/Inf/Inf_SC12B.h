#ifndef __INF_SC12B_H__
#define __INF_SC12B_H__

#include "driver/gpio.h"
#include "driver/i2c.h"
#include "esp_task.h"
#include "esp_intr_alloc.h"

#define SC12B_INTR_PIN GPIO_NUM_0
#define SC12B_SCL_PIN GPIO_NUM_1
#define SC12B_SDA_PIN GPIO_NUM_2

#define SC12B_ADDR (0x42)

#define I2C_MASTER_FREQ_HZ 400000

extern uint8_t is_touch;

typedef enum
{
    KEY_0,
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_6,
    KEY_7,
    KEY_8,
    KEY_9,
    KEY_SHARP,
    KEY_M,
    KEY_NO
} Touch_Key;

void Inf_SC12B_Init(void);

Touch_Key Inf_SC12B_ReadKey(void);

Touch_Key Inf_SC12B_ReadKeyByIntr(void);

#endif
