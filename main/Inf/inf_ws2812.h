
#ifndef __INF_WS2812_H__
#define __INF_WS2812_H__

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"
#include "esp_log.h"
#include "esp_err.h"
#include "driver/gpio.h"

// 不启用DMA
#define LED_STRIP_USE_DMA 0

// 灯带的个数
#define LED_STRIP_LED_COUNT 2
#define LED_STRIP_MEMORY_BLOCK_WORDS 0

// 引脚
#define LED_STRIP_GPIO_PIN  GPIO_NUM_46
#define LED_STRIP_RMT_RES_HZ (10 * 1000 * 1000)

void inf_ws2812_init(void);

void inf_ws2812_Led_On(uint8_t red,uint8_t green,uint8_t blue);

void inf_ws2812_Led_Off(void);

#endif
