#include <stdio.h>
#include "inf_ov2640.h"
#include "inf_ws2812.h"
#include "dri_key.h"
#include "dri_wifi.h"
#include "com_debug.h"
#include "freertos/task.h"

void app_main(void)
{
    //初始化全色灯
    inf_ws2812_init();
    //打开白灯
    inf_ws2812_Led_On(5,5,5);
    //初始化按键
    key_init();
    //初始化摄像头
    inf_ov2640_init();
    //初始化wifi
    dri_wifi_init();
    //开绿灯，初始化结束
    inf_ws2812_Led_On(0,5,0);
    uint16_t count=0;
    while (1)
    {
         // 按键1的单击
         if (Key_Check(KEY1_INDEX, KEY_SINGLE)) {
            printf("按键1单击\n");
            inf_ws2812_Led_On(255,0,0);
        }
        // 按键1的双击
        if (Key_Check(KEY1_INDEX, KEY_DOUBLE)) {
            printf("按键1双击\n");
            inf_ws2812_Led_On(0,255,0);
        }
        //按键1长按
        if (Key_Check(KEY1_INDEX, KEY_LONG)) {
            printf("按键1长按\n");
            inf_ws2812_Led_On(0,0,255);
        }

        // 按键2的单击
        if (Key_Check(KEY2_INDEX, KEY_SINGLE)) {
            printf("按键1单击\n");
            inf_ws2812_Led_On(255,165,0);
        }
        // 按键2的双击
        if (Key_Check(KEY2_INDEX, KEY_DOUBLE)) {
            printf("按键1双击\n");
            inf_ws2812_Led_On(128,0,128);
        }
        // 检查按键2的长按事件
        if (Key_Check(KEY2_INDEX, KEY_LONG)) {
            printf("按键2长按\n");
            inf_ws2812_Led_On(255,255,0);
        }

        // 检查按键2的长按事件
        if (Key_Check(KEY2_INDEX, KEY_REPEAT)) {
            count++;
            printf("count=%d\n",count);
        }
        vTaskDelay(5);
    }
    
}