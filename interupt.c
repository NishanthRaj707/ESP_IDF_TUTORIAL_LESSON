#include <stdio.h>

#include <driver/gpio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>

#include "esp_log.h"

#define GPIO_PIN 13

static const char *TAG = "interupt";
static QueueHandle_t interupt_queue;

static void IRAM_ATTR handling_interupt(void* args)
{
    uint32_t gpio_num = (uint32_t)args;
    xQueueSendFromISR(interupt_queue,&gpio_num,NULL);
}

static void interupt_task(void* args)
{
    uint32_t pin_num;
    while(1)
    {
        if(xQueueReceive(interupt_queue,&pin_num,portMAX_DELAY))
        {
            ESP_LOGI(TAG, "Interupt received from GPIO %d", pin_num);
        }
        vTaskDelay(1000/portTICK_PERIOD_MS);
    }
}

void app_main(void)
{
    interupt_queue = xQueueCreate(10,sizeof(uint32_t));
    if (interupt_queue == NULL) {
        ESP_LOGE(TAG, "Failed to create queue");
        return;
    }

xTaskCreatePinnedToCore(interupt_task, "interupt_task", 2048, NULL, 10, NULL, 0);

    gpio_config_t pin_config ={
        .pin_bit_mask=(1ULL << GPIO_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type =GPIO_INTR_POSEDGE
    };
    gpio_config(&pin_config);
    
    gpio_install_isr_service(0);
    gpio_isr_handler_add(GPIO_PIN, handling_interupt, (void*) GPIO_PIN);
}
