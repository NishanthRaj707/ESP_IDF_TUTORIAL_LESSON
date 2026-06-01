#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_log.h>
#include <driver/gpio.h>

#define LED_PIN 4
#define SENSOR_PIN 13

static const char *TAG = "input_tutorial";

void app_main(void)
{
    // 1. Configure the LED as OUTPUT strictly
    gpio_config_t led_config = {
        .pin_bit_mask = (1ULL << LED_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&led_config);

    // 2. Configure the Hall Sensor as INPUT strictly
    gpio_config_t sensor_config = {
        .pin_bit_mask = (1ULL << SENSOR_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE, // Pull-up is good for most Hall sensors
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&sensor_config);

    ESP_LOGI(TAG, "Hardware Initialized. Waiting for magnet...");

    while(1){
        // Read the sensor
        int sensor_value = gpio_get_level(SENSOR_PIN);
        
        // Log it to the serial monitor
        ESP_LOGI(TAG, "SENSOR VALUE: %d", sensor_value);
        
        // Write the value to the LED
        // Note: If the Hall sensor is Active-LOW, the LED will turn OFF when the magnet is near.
        // If you want it to turn ON when the magnet is near, use: !sensor_value
        gpio_set_level(LED_PIN, sensor_value);
        
        // 3. Fast polling! 100ms delay instead of 1000ms.
        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}