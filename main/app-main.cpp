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
#include "wrapper/console.hpp"

using namespace wrapper;

#if CONFIG_WRAPPER_ESP32_BOARD_M5STACK_CORE_S3

#include "board/m5stack/core-s3.hpp"
Task board_init(
    "board_init",
    [](void*)
    {
        M5StackCoreS3& board = M5StackCoreS3::GetInstance();
        board.Init();
        board.GetLvglPort().Test();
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

Task board_init(
    "board_init",
    [](void*)
    {
        M5StackCardputer& board = M5StackCardputer::GetInstance();
        board.Init();
    },
    nullptr,
    8192,
    5);
#endif

#if 0

#include "u8g2.h"
#include "u8g2_port_esp32_hw_i2c.h"

u8g2_t u8g2;
static const char* TAG = "app-main";

using namespace wrapper;
Task u8g2_test(
    "u8g2_test",
    [](void*)
    {
        // 最小 I2C 测试配置（请按实际接线修改）
        static u8g2_esp32_i2c_ctx_t i2c_ctx = {};
        i2c_ctx.cfg = (u8g2_esp32_i2c_config_t)U8G2_ESP32_I2C_CONFIG_DEFAULT();
        i2c_ctx.cfg.i2c_port = I2C_NUM_1;
        i2c_ctx.cfg.sda_pin = GPIO_NUM_5;
        i2c_ctx.cfg.scl_pin = GPIO_NUM_6;
        i2c_ctx.cfg.clk_hz = 400000;
        i2c_ctx.cfg.dev_addr_7bit = 0x3C;
        i2c_ctx.cfg.timeout_ms = 1000;
        i2c_ctx.cfg.reset_pin = U8G2_ESP32_PIN_UNUSED;

        esp_err_t set_ctx_err = u8g2_esp32_i2c_set_default_context(&i2c_ctx);
        if (set_ctx_err != ESP_OK)
        {
            ESP_LOGE(TAG, "u8g2_esp32_i2c_set_default_context failed: %s",
                     esp_err_to_name(set_ctx_err));
            return;
        }

        u8g2_Setup_ssd1306_i2c_128x64_noname_f(&u8g2, U8G2_R0, u8x8_byte_esp32_hw_i2c,
                                               u8x8_gpio_and_delay_esp32_i2c);

        // u8g2 的 I2C 地址使用 8bit 形式（7bit 左移 1）
        u8x8_SetI2CAddress(&u8g2.u8x8, (uint8_t)(i2c_ctx.cfg.dev_addr_7bit << 1));

        u8g2_InitDisplay(&u8g2);
        u8g2_SetPowerSave(&u8g2, 0);

        u8g2_ClearBuffer(&u8g2);
        u8g2_SetFont(&u8g2, u8g2_font_ncenB08_tr);
        u8g2_DrawStr(&u8g2, 0, 14, "U8G2 I2C OK");
        u8g2_DrawStr(&u8g2, 0, 30, "ESP-IDF 5.5");
        u8g2_SendBuffer(&u8g2);

        ESP_LOGI(TAG, "u8g2 test draw done");
    },
    nullptr,
    8192,
    4);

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

    // 保留旧逻辑
    board_init.Create();

    // --- Console wrapper test ---
    static Task console_test(
        "console_test",
        [](void*)
        {
            static Console console;

            ConsolePeripheralConfigUsbSerialJtag periph;
            ConsoleConfig cfg;
            cfg.prompt = "wrapper>";

            if (!console.Init(periph, cfg))
            {
                ESP_LOGE("console_test", "Console::Init failed");
                vTaskDelete(nullptr);
                return;
            }

            console.RegisterHelpCommand();

            console.RegisterCommand(ConsoleCommand("echo", "echo arguments back", "[args...]",
                                                   [](int argc, char** argv) -> int
                                                   {
                                                       for (int i = 1; i < argc; ++i)
                                                       {
                                                           std::printf("%s%s", argv[i],
                                                                       (i + 1 < argc) ? " " : "\n");
                                                       }
                                                       if (argc <= 1)
                                                       {
                                                           std::printf("\n");
                                                       }
                                                       return 0;
                                                   }));

            console.RegisterCommand(ConsoleCommand(
                "heap", "print free heap size", nullptr,
                [](int, char**) -> int
                {
                    std::printf("free heap: %lu bytes\n",
                                static_cast<unsigned long>(esp_get_free_heap_size()));
                    return 0;
                }));

            if (!console.Start())
            {
                ESP_LOGE("console_test", "Console::Start failed");
            }

            vTaskDelete(nullptr);
        },
        nullptr, 8192, 4);
    console_test.Create();
}
