#include "Inf_WS2812.h"

static led_strip_handle_t led_strip;

/* 定义几种常见颜色 */
uint8_t black[3] = {0, 0, 0};
uint8_t white[3] = {255, 255, 255};
uint8_t red[3] = {0, 255, 0};
uint8_t green[3] = {255, 0, 0};
uint8_t blue[3] = {0, 0, 255};
uint8_t cyan[3] = {255, 0, 255};   /* 青色 */
uint8_t purple[3] = {0, 255, 255}; /* 紫色 */

/**
 * @description: 初始化
 * @return {*}
 */
void Inf_WS2812_Init(void)
{
    // 1.LED灯带参数
    led_strip_config_t strip_config = {
        .strip_gpio_num = WS2812_PIN,
        .max_leds = LED_STRIP_LED_COUNT,
        .led_model = LED_MODEL_WS2812,
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_RGB,
        .flags = {
            .invert_out = false,
        },
    };

    // 2.RMT模块
    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = LED_STRIP_RMT_RES_HZ,
        .mem_block_symbols = LED_STRIP_MEMORY_BLOCK_WORDS,
        .flags = {
            .with_dma = LED_STRIP_USE_DMA,
        },
    };

    // 3.创建操作句柄
    led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip);
}

/**
 * @description: 让指定灯亮指定颜色
 * @param {Touch_Key} touchKey  指定灯
 * @param {uint8_t} color       指定颜色
 * @return {*}
 */
void Inf_WS2812_LedOn(Touch_Key touchKey, uint8_t color[])
{
    led_strip_set_pixel(led_strip, touchKey, color[0], color[1], color[2]);
    led_strip_refresh(led_strip);
}

/**
 * @description: 关灯
 * @return {*}
 */
void Inf_WS2812_LedOff(void)
{
    led_strip_clear(led_strip);
}

void Inf_WS2812_LedOnAll(uint8_t color[]){
     Inf_WS2812_LedOn(KEY_0, color);
        Inf_WS2812_LedOn(KEY_1, color);
        Inf_WS2812_LedOn(KEY_2, color);
        Inf_WS2812_LedOn(KEY_3, color);
        Inf_WS2812_LedOn(KEY_4, color);
        Inf_WS2812_LedOn(KEY_5, color);
        Inf_WS2812_LedOn(KEY_6, color);
        Inf_WS2812_LedOn(KEY_7, color);
        Inf_WS2812_LedOn(KEY_8, color);
        Inf_WS2812_LedOn(KEY_9, color);
        Inf_WS2812_LedOn(KEY_SHARP, color);
        Inf_WS2812_LedOn(KEY_M, color);
}
