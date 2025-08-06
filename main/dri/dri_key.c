#include "dri_key.h"
#include "driver/adc.h"
#include "esp_adc_cal.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// 定义按键引脚
#define ADC_KEY_PIN         GPIO_NUM_8
// 定义ADC通道 (GPIO8对应ADC1_CHANNEL_7)
#define ADC_CHANNEL         ADC_CHANNEL_7
// 定义ADC衰减
#define ADC_ATTEN           ADC_ATTEN_DB_12

// 按键状态定义
typedef enum {
    KEY_NONE = 0,    // 无按键按下
    KEY1_PRESSED,    // 按键1按下 (无串联电阻)
    KEY2_PRESSED     // 按键2按下 (串联1k电阻)
} key_state_t;

// 按键时间参数(ms)
#define KEY_TIME_DOUBLE    250   // 双击间隔时间
#define KEY_TIME_LONG      1500  // 长按判定时间
#define KEY_TIME_REPEAT    50    // 长按重复间隔
#define SCAN_INTERVAL      20    // 扫描间隔

// 按键标志位
static uint8_t Key_Flag[KEY_COUNT];

// ADC相关句柄
static adc_oneshot_unit_handle_t adc1_handle;
static adc_cali_handle_t cali_handle = NULL;

// 校准ADC
static bool adc_calibration_init(adc_unit_t unit, adc_atten_t atten, adc_cali_handle_t *out_handle)
{
    adc_cali_handle_t handle = NULL;
    esp_err_t ret = ESP_FAIL;
    bool calibrated = false;

    adc_cali_curve_fitting_config_t cali_config = {
        .unit_id = unit,
        .atten = atten,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };

    if (!calibrated) {
        ret = adc_cali_create_scheme_curve_fitting(&cali_config, &handle);
        if (ret == ESP_OK) {
            calibrated = true;
        }
    }

    *out_handle = handle;
    return calibrated;
}

// 读取ADC电压值 (mV)
static int read_adc_voltage(void)
{
    int raw;
    int voltage;
    
    ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, ADC_CHANNEL, &raw));
    
    if (cali_handle) {
        ESP_ERROR_CHECK(adc_cali_raw_to_voltage(cali_handle, raw, &voltage));
        return voltage;
    }
    
    return raw; // 如果没有校准，返回原始值
}

// 检测按键状态
static key_state_t get_key_state(void)
{
    int voltage = read_adc_voltage();
    
    // 阈值需要根据实际硬件调试确定
    if (voltage < 500) {        // 按键1按下
        return KEY1_PRESSED;
    } else if (voltage < 2600) { // 按键2按下
        return KEY2_PRESSED;
    } else {                     // 无按键
        return KEY_NONE;
    }
}

// 检查按键事件
uint8_t Key_Check(uint8_t key_index, uint8_t event)
{
    if (key_index >= KEY_COUNT) return 0;
    
    if (Key_Flag[key_index] & event) {
        // 除了长按状态，其他事件都清除标志
        if (event != KEY_HOLD) {
            Key_Flag[key_index] &= ~event;
        }
        return 1;
    }
    return 0;
}

// 按键处理任务
static void key_task(void *arg)
{
    // 按键状态变量
    static uint8_t CurrState[KEY_COUNT], PrevState[KEY_COUNT];
    static uint8_t State[KEY_COUNT];  // 状态机状态
    static uint16_t Time[KEY_COUNT];  // 计时变量
    key_state_t adc_state;
    
    // 初始化状态
    for (int i = 0; i < KEY_COUNT; i++) {
        CurrState[i] = 0;
        PrevState[i] = 0;
        State[i] = 0;
        Time[i] = 0;
    }

    while (1) {
        // 获取当前ADC检测到的按键状态
        adc_state = get_key_state();
        
        // 更新每个按键的当前状态
        CurrState[KEY1_INDEX] = (adc_state == KEY1_PRESSED) ? 1 : 0;
        CurrState[KEY2_INDEX] = (adc_state == KEY2_PRESSED) ? 1 : 0;
        
        // 处理每个按键
        for (int i = 0; i < KEY_COUNT; i++) {
            // 倒计时处理
            if (Time[i] > 0) {
                Time[i]--;
            }
            
            // 更新按住状态
            if (CurrState[i] == 1) {
                Key_Flag[i] |= KEY_HOLD;
            } else {
                Key_Flag[i] &= ~KEY_HOLD;
            }
            
            // 检测按下和松开瞬间
            if (CurrState[i] == 1 && PrevState[i] == 0) {
                Key_Flag[i] |= KEY_DOWN;  // 按下瞬间
            }
            if (CurrState[i] == 0 && PrevState[i] == 1) {
                Key_Flag[i] |= KEY_UP;    // 松开瞬间
            }
            
            // 状态机处理高级事件
            switch (State[i]) {
                case 0:  // 空闲状态
                    if (CurrState[i] == 1) {
                        Time[i] = KEY_TIME_LONG / SCAN_INTERVAL;
                        State[i] = 1;
                    }
                    break;
                    
                case 1:  // 等待长按或松开
                    if (CurrState[i] == 0) {
                        // 按键松开，等待双击
                        Time[i] = KEY_TIME_DOUBLE / SCAN_INTERVAL;
                        State[i] = 2;
                    } else if (Time[i] == 0) {
                        // 长按判定
                        Key_Flag[i] |= KEY_LONG;
                        Time[i] = KEY_TIME_REPEAT / SCAN_INTERVAL;
                        State[i] = 4;
                    }
                    break;
                    
                case 2:  // 等待双击
                    if (CurrState[i] == 1) {
                        // 检测到第二次按下，判定为双击
                        Key_Flag[i] |= KEY_DOUBLE;
                        State[i] = 3;
                    } else if (Time[i] == 0) {
                        // 超过双击等待时间，判定为单击
                        Key_Flag[i] |= KEY_SINGLE;
                        State[i] = 0;
                    }
                    break;
                    
                case 3:  // 双击后等待松开
                    if (CurrState[i] == 0) {
                        State[i] = 0;
                    }
                    break;
                    
                case 4:  // 长按重复
                    if (CurrState[i] == 0) {
                        State[i] = 0;
                    } else if (Time[i] == 0) {
                        Time[i] = KEY_TIME_REPEAT / SCAN_INTERVAL;
                        Key_Flag[i] |= KEY_REPEAT;
                    }
                    break;
            }
            
            // 保存当前状态为下次的前状态
            PrevState[i] = CurrState[i];
        }
        
        // 按照固定间隔扫描
        vTaskDelay(10);
    }
}

// 初始化按键
void key_init(void)
{
    // 初始化ADC
    adc_oneshot_unit_init_cfg_t init_config1 = {
        .unit_id = ADC_UNIT_1,
        .clk_src = SOC_MOD_CLK_RC_FAST,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config1, &adc1_handle));

    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = ADC_ATTEN,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL, &config));

    // 初始化ADC校准
    adc_calibration_init(ADC_UNIT_1, ADC_ATTEN, &cali_handle);

    // 初始化按键标志
    for (int i = 0; i < KEY_COUNT; i++) {
        Key_Flag[i] = 0;
    }

    // 创建按键检测任务
    xTaskCreate(key_task, "key_task", 2048, NULL, 5, NULL);
}
    