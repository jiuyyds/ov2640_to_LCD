
#include "inf_ov2640.h"
#include "com_debug.h"

static camera_config_t camera_config = {
    .pin_pwdn = CAM_PIN_PWDN,
    .pin_reset = CAM_PIN_RESET,
    .pin_xclk = CAM_PIN_XCLK,
    .pin_sccb_sda = CAM_PIN_SIOD,
    .pin_sccb_scl = CAM_PIN_SIOC,

    .pin_d7 = CAM_PIN_D7,
    .pin_d6 = CAM_PIN_D6,
    .pin_d5 = CAM_PIN_D5,
    .pin_d4 = CAM_PIN_D4,
    .pin_d3 = CAM_PIN_D3,
    .pin_d2 = CAM_PIN_D2,
    .pin_d1 = CAM_PIN_D1,
    .pin_d0 = CAM_PIN_D0,
    .pin_vsync = CAM_PIN_VSYNC,
    .pin_href = CAM_PIN_HREF,
    .pin_pclk = CAM_PIN_PCLK,

    // XCLK 20MHz or 10MHz for OV2640 double FPS (Experimental)
    .xclk_freq_hz = 20000000,
    .ledc_timer = LEDC_TIMER_0,
    .ledc_channel = LEDC_CHANNEL_0,

    .pixel_format = PIXFORMAT_JPEG, // YUV422,GRAYSCALE,RGB565,JPEG
    .frame_size = FRAMESIZE_SVGA,   // QQVGA-UXGA, For ESP32, do not use sizes above QVGA when not JPEG. The performance of the ESP32-S series has improved a lot, but JPEG mode always gives better frame rates.

    .jpeg_quality = 15, // 0-63, for OV series camera sensors, lower number means higher quality
    .fb_count = 1,      // When jpeg mode is used, if fb_count more than one, the driver will work in continuous mode.
    .fb_location = CAMERA_FB_IN_PSRAM,
    .grab_mode = CAMERA_GRAB_WHEN_EMPTY,
};

/**
 * @description: 初始化摄像头
 * @return {*}
 */
void inf_ov2640_init(void)
{
    // 初始化摄像头
    esp_err_t err = esp_camera_init(&camera_config);
    if (err != ESP_OK)
    {
        MY_LOGE("Camera Init Failed");
    }
    else
    {
        MY_LOGE("Camera Init Success");
    }
}

/**
 * @description: 获取图片
 * @param {uint8_t} *data
 * @param {size_t} *len
 * @return {*}
 */
camera_fb_t *pic;
void inf_ov2640_take_pic(uint8_t **data, size_t *len)
{
    // 获取单张图片
    pic = esp_camera_fb_get();

    if (pic != NULL && pic->format == PIXFORMAT_JPEG)
    {
        *data = pic->buf;
        *len = pic->len;
    }
}

/**
 * @description: 释放图片内存
 * @return {*}
 */
void inf_ov2640_return_pic(void)
{
    if (pic != NULL)
    {
        esp_camera_fb_return(pic);
    }
}