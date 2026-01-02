#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define LED_GPIO     GPIO_NUM_15  // common onboard LED
#define BUTTON_GPIO  GPIO_NUM_9   // BOOT / user button

void app_main(void)
{
    // LED output configuration

    gpio_config_t conf = {
        .pin_bit_mask = (1ULL << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    esp_err_t err = gpio_config(&conf);
    if (err != ESP_OK) {
        ESP_LOGW("SAMPLE", "gpio_config pin %d failed: %s", LED_GPIO, esp_err_to_name(err));
    }

    // Button configuration

    gpio_config_t btn_conf = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,   // important!
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&btn_conf);
    if (err != ESP_OK) {
        ESP_LOGW("SAMPLE", "gpio_config pin %d failed: %s", BUTTON_GPIO, esp_err_to_name(err));
    }
    
    // Run loop

    printf("Starting strobe example\n");

    int last_button_level = -1;

    while (1) {
        int button_level = gpio_get_level(BUTTON_GPIO);

        if (button_level != last_button_level) {
            last_button_level = button_level;
            printf("Button level changed: %d\n", button_level);
        }

        if (button_level == 0) {
            gpio_set_level(LED_GPIO, 0);
        } else {
            gpio_set_level(LED_GPIO, 0);
            vTaskDelay(pdMS_TO_TICKS(50));
            gpio_set_level(LED_GPIO, 1);
            vTaskDelay(pdMS_TO_TICKS(50));
            gpio_set_level(LED_GPIO, 0);
            vTaskDelay(pdMS_TO_TICKS(50));
            gpio_set_level(LED_GPIO, 1);
            vTaskDelay(pdMS_TO_TICKS(850));
        }
    }
}
