#ifndef __INF_WS2812_H__
#define __INF_WS2812_H__

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"
#include "esp_log.h"
#include "esp_err.h"

#include "driver/gpio.h"
#include "Inf_SC12B.h"

#define WS2812_PIN GPIO_NUM_6
#define LED_STRIP_LED_COUNT 12
#define LED_STRIP_RMT_RES_HZ (10 * 1000 * 1000)
#define LED_STRIP_MEMORY_BLOCK_WORDS 0
#define LED_STRIP_USE_DMA 0

extern uint8_t black[3];
extern uint8_t white[3];
extern uint8_t red[3];
extern uint8_t green[3];
extern uint8_t blue[3];
extern uint8_t cyan[3];   /* 青色 */
extern uint8_t purple[3]; /* 紫色 */

void Inf_WS2812_Init(void);

void Inf_WS2812_LedOn(Touch_Key touchKey, uint8_t color[]);

void Inf_WS2812_LedOff(void);

void Inf_WS2812_LedOnAll(uint8_t color[]);

#endif
