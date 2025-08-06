#ifndef __DRI_KEY_H__
#define __DRI_KEY_H__

#include "esp_err.h"
#include <stdio.h>
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// 按键事件定义
#define KEY_HOLD    0x01    // 按键按住
#define KEY_DOWN    0x02    // 按键按下瞬间
#define KEY_UP      0x04    // 按键松开瞬间
// 高级事件
#define KEY_SINGLE  0x08    // 单击
#define KEY_DOUBLE  0x10    // 双击
#define KEY_LONG    0x20    // 长按
#define KEY_REPEAT  0x40    // 长按重复

// 按键索引
#define KEY1_INDEX  0       // 按键1索引
#define KEY2_INDEX  1       // 按键2索引
#define KEY_COUNT   2       // 按键总数

// 检查按键事件
uint8_t Key_Check(uint8_t key_index, uint8_t event);

// 初始化按键
void key_init(void);

#endif
    