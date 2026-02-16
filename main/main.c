#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"
#include "esp_err.h"
#include "esp_log.h"

#define LED_GPIO   23
#define LED_COUNT  8

static led_strip_handle_t strip;
__uint8_t pos=0;

void NeoConf (void) {
        led_strip_config_t strip_config = {
        .strip_gpio_num = LED_GPIO,
        .max_leds = LED_COUNT,
    };

    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = 10 * 1000 * 1000,
        .flags.with_dma = false,
    };

    ESP_ERROR_CHECK(
        led_strip_new_rmt_device(&strip_config, &rmt_config, &strip)
    );
}

void RBGset(void *pvParameters) {


     while (1)
    {
 
        led_strip_set_pixel(strip, pos, 255, 0, 0);
        led_strip_refresh(strip);
        ESP_LOGI("TES","pos");
        vTaskDelay(pdMS_TO_TICKS(1000));

        pos++;
        if(pos==LED_COUNT) pos=0;
        led_strip_clear(strip);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    NeoConf();
    xTaskCreate(RBGset, "set", 2048, NULL, 4, NULL);
}
