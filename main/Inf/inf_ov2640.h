
#ifndef __INF_OV2640_H__
#define __INF_OV2640_H__

#include <esp_log.h>
#include <esp_system.h>
#include <nvs_flash.h>
#include <sys/param.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_camera.h"
#include "driver/gpio.h"

#include "com/com_debug.h"

#define CAM_PIN_SIOD GPIO_NUM_0
#define CAM_PIN_SIOC GPIO_NUM_1

#define CAM_PIN_PWDN -1
#define CAM_PIN_RESET -1
#define CAM_PIN_VSYNC GPIO_NUM_41
#define CAM_PIN_HREF GPIO_NUM_39
#define CAM_PIN_PCLK GPIO_NUM_34
#define CAM_PIN_XCLK GPIO_NUM_37
#define CAM_PIN_D0 GPIO_NUM_9
#define CAM_PIN_D1 GPIO_NUM_11
#define CAM_PIN_D2 GPIO_NUM_12
#define CAM_PIN_D3 GPIO_NUM_10
#define CAM_PIN_D4 GPIO_NUM_33
#define CAM_PIN_D5 GPIO_NUM_35
#define CAM_PIN_D6 GPIO_NUM_36
#define CAM_PIN_D7 GPIO_NUM_38

void inf_ov2640_init(void);

void inf_ov2640_take_pic(uint8_t **data, size_t *len);

void inf_ov2640_return_pic(void);

#endif
