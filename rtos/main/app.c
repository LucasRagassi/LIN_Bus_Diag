#include <stdio.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "health_hal.h"

enum { QUEUE_DEPTH = 4, HEALTH_STACK = 2048, LOGGER_STACK = 3072 };

typedef struct {
    health_metrics_t metrics;
    uint32_t health_margin;
    uint32_t logger_margin;
    uint32_t cycle;
    uint32_t dropped;
} sample_t;

static QueueHandle_t samples;
static TaskHandle_t logger;

static void logger_task(void *unused)
{
    (void)unused;
    sample_t s;
    for (;;) {
        if (xQueueReceive(samples, &s, portMAX_DELAY) == pdPASS) {
            printf("cycle=%" PRIu32 " uptime=%" PRIu32 "s heap_B=%" PRIu32
                   " min_B=%" PRIu32 " stack_health_B=%" PRIu32
                   " stack_logger_B=%" PRIu32 " dropped=%" PRIu32 "\n",
                   s.cycle, s.metrics.uptime_s, s.metrics.free_bytes,
                   s.metrics.min_bytes, s.health_margin, s.logger_margin, s.dropped);
        }
    }
}

static void health_task(void *unused)
{
    (void)unused;
    TickType_t next = xTaskGetTickCount();
    sample_t s = {0};
    for (;;) {
        vTaskDelayUntil(&next, pdMS_TO_TICKS(1000));
        s.cycle++;
        s.metrics = health_read();
        s.health_margin = uxTaskGetStackHighWaterMark(NULL) * sizeof(StackType_t);
        s.logger_margin = uxTaskGetStackHighWaterMark(logger) * sizeof(StackType_t);
        if (xQueueSend(samples, &s, 0) != pdPASS) {
            s.dropped++;
        }
    }
}

void app_main(void)
{
    health_print_boot();
    printf("FreeRTOS tick=%u Hz\n", (unsigned)configTICK_RATE_HZ);
    samples = xQueueCreate(QUEUE_DEPTH, sizeof(sample_t));
    if (!samples) {
        puts("INIT FAILED: queue");
        return;
    }
    if (xTaskCreate(logger_task, "logger", LOGGER_STACK / sizeof(StackType_t),
                    NULL, tskIDLE_PRIORITY + 1, &logger) != pdPASS) {
        vQueueDelete(samples);
        puts("INIT FAILED: logger");
        return;
    }
    if (xTaskCreate(health_task, "health", HEALTH_STACK / sizeof(StackType_t),
                    NULL, tskIDLE_PRIORITY + 2, NULL) != pdPASS) {
        vTaskDelete(logger);
        vQueueDelete(samples);
        puts("INIT FAILED: health");
        return;
    }
    puts("INIT OK");
}
