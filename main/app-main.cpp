#include "sdkconfig.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <nvs_flash.h>
#include <esp_log.h>
#include <driver/gpio.h>
#include <driver/i2c_master.h>

#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>

#include "wrapper/freertos.hpp"

using namespace wrapper;

#if CONFIG_WRAPPER_ESP32_BOARD_M5STACK_CORE_S3

#include "board/m5stack/core-s3.hpp"
#include "wrapper/uart.hpp"
#include "device/m5stack_comx_lte.hpp"

Logger uart_logger("conmx_lte");
UartConfig uart_cfg(115200,
                    UART_DATA_8_BITS,
                    UART_PARITY_DISABLE,
                    UART_STOP_BITS_1,
                    UART_HW_FLOWCTRL_DISABLE,
                    0,
                    UART_SCLK_DEFAULT);
UartPort uart_port(uart_logger);

M5StackComXLTE lte(uart_logger);

Task board_init(
    "board_init",
    [](void*)
    {
        M5StackCoreS3& board = M5StackCoreS3::GetInstance();
        board.Init();
        board.GetLvglPort().Test();

        if (!uart_port.Init(UART_NUM_1, uart_cfg, GPIO_NUM_17, GPIO_NUM_18))
        {
            ESP_LOGE("comx_test", "UartPort::Init failed");
            return;
        }

        if (!lte.Init(uart_port))
        {
            ESP_LOGE("comx_test", "M5StackComXLTE::Init failed");
            return;
        }

        static const char* TAG = "comx_test";

        // 关闭回显，便于解析响应
        lte.SetEchoMode(false);

        // AT 基础连通测试
        if (lte.Test())
            ESP_LOGI(TAG, "AT: OK");
        else
        {
            ESP_LOGW(TAG, "AT: no response, abort");
            return;
        }

        if (lte.ResetDefaultConfiguration())
            ESP_LOGI(TAG, "ATZ: OK");
        else
            ESP_LOGW(TAG, "ATZ: failed");

        // 复位后回显被恢复，再次关闭
        lte.SetEchoMode(false);

        // 设备信息
        std::string info;
        if (lte.GetProductInfo(info))
            ESP_LOGI(TAG, "ProductInfo: %s", info.c_str());
        else
            ESP_LOGW(TAG, "GetProductInfo failed");

        if (lte.GetManufacturer(info))
            ESP_LOGI(TAG, "Manufacturer: %s", info.c_str());
        else
            ESP_LOGW(TAG, "GetManufacturer failed");

        if (lte.GetModel(info))
            ESP_LOGI(TAG, "Model: %s", info.c_str());
        else
            ESP_LOGW(TAG, "GetModel failed");

        if (lte.GetRevision(info))
            ESP_LOGI(TAG, "Revision: %s", info.c_str());
        else
            ESP_LOGW(TAG, "GetRevision failed");

        if (lte.GetIMEI(info))
            ESP_LOGI(TAG, "IMEI: %s", info.c_str());
        else
            ESP_LOGW(TAG, "GetIMEI failed");

        if (lte.GetCapabilities(info))
            ESP_LOGI(TAG, "Capabilities: %s", info.c_str());
        else
            ESP_LOGW(TAG, "GetCapabilities failed");

        // 波特率配置（写入 Flash，需谨慎；此处仅作 API 验证，保持原速率）
        if (lte.SetFixedBaudRate(115200))
            ESP_LOGI(TAG, "SetFixedBaudRate(115200): OK");
        else
            ESP_LOGW(TAG, "SetFixedBaudRate failed");

        // 自动应答：禁用（0 响铃）
        if (lte.SetAutoAnswer(0))
            ESP_LOGI(TAG, "SetAutoAnswer(0): OK");
        else
            ESP_LOGW(TAG, "SetAutoAnswer failed");

        // 按号码呼叫测试
        ESP_LOGI(TAG, "拨打号码 18581480805 ...");
        if (lte.DialNumber("18581480805"))
            ESP_LOGI(TAG, "DialNumber: 呼叫已发起");
        else
            ESP_LOGW(TAG, "DialNumber: 呼叫失败");

        ESP_LOGI(TAG, "ComX LTE API test done");
    },
    nullptr,
    8192,
    5);

#elif CONFIG_WRAPPER_ESP32_BOARD_M5STACK_TAB5

#include "board/m5stack/tab5.hpp"
Task board_init(
    "board_init",
    [](void*)
    {
        M5StackTab5& board = M5StackTab5::GetInstance();

        board.Init(2);
        board.SetDisplayBacklight(true);
        board.SetDisplayBrightness(80);
        board.GetLvglPort().SetRotation(LV_DISPLAY_ROTATION_90);

        board.GetLvglPort().Lock(0);
        lv_obj_t* scr = lv_scr_act();
        lv_obj_t* label = lv_label_create(scr);
        lv_label_set_text(label, "Hello, M5Stack Tab5!");
        lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
        board.GetLvglPort().Unlock();
    },
    nullptr,
    8192,
    5);

#elif CONFIG_WRAPPER_ESP32_BOARD_M5STACK_CARDPUTER
#include "board/m5stack/cardputer.hpp"
#include "device/m5stack_comx_lte.hpp"

static const char* TAG_LTE = "lte_test";

Task board_init(
    "board_init",
    [](void*)
    {
        M5StackCardputer& board = M5StackCardputer::GetInstance();
        board.Init();

        // --- M5Stack ComX LTE 模块测试 ---
        // Grove 端口: TX=GPIO1, RX=GPIO2，波特率 115200
        static Logger lte_logger("lte", "comx");
        static UartPort uart_port(lte_logger);

        UartConfig uart_cfg(115200, UART_DATA_8_BITS, UART_PARITY_DISABLE, UART_STOP_BITS_1,
                            UART_HW_FLOWCTRL_DISABLE, 0, UART_SCLK_DEFAULT);

        if (!uart_port.Init(UART_NUM_1, uart_cfg, GPIO_NUM_1, GPIO_NUM_2))
        {
            ESP_LOGE(TAG_LTE, "UartPort::Init failed");
            return;
        }

        static M5StackComXLTE lte(lte_logger);
        if (!lte.Init(uart_port))
        {
            ESP_LOGE(TAG_LTE, "M5StackComXLTE::Init failed");
            return;
        }

        lte.SetEchoMode(false);

        if (lte.Test())
            ESP_LOGI(TAG_LTE, "AT: OK");
        else
            ESP_LOGW(TAG_LTE, "AT: no response");

        std::string info;
        if (lte.GetManufacturer(info))
            ESP_LOGI(TAG_LTE, "Manufacturer: %s", info.c_str());

        if (lte.GetModel(info))
            ESP_LOGI(TAG_LTE, "Model: %s", info.c_str());

        if (lte.GetRevision(info))
            ESP_LOGI(TAG_LTE, "Revision: %s", info.c_str());

        if (lte.GetIMEI(info))
            ESP_LOGI(TAG_LTE, "IMEI: %s", info.c_str());

        if (lte.GetCapabilities(info))
            ESP_LOGI(TAG_LTE, "Capabilities: %s", info.c_str());
    },
    nullptr,
    8192,
    5);
#endif

extern "C" void app_main()
{
    // nvs init
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    board_init.Create();
}
