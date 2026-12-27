#include "health_hal.h"

#include <stdio.h>
#include "esp_clk.h"
#include "esp_idf_version.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "sdkconfig.h"

health_metrics_t health_read(void)
{
    return (health_metrics_t) {
        .uptime_s = (uint32_t)(esp_timer_get_time() / 1000000),
        .free_bytes = esp_get_free_heap_size(),
        .min_bytes = esp_get_minimum_free_heap_size()
    };
}

void health_print_boot(void)
{
    printf("\nLIN Bus Diag %s | HW-364A V2.1.0 | ESP8266EX | SDK %s\n",
           FIRMWARE_VERSION, esp_get_idf_version());
    printf("CPU=%d MHz | Flash config=%s %s %s | reset(esp_reset_reason_t)=%d\n",
           esp_clk_cpu_freq() / 1000000, CONFIG_ESPTOOLPY_FLASHSIZE,
           CONFIG_ESPTOOLPY_FLASHMODE, CONFIG_ESPTOOLPY_FLASHFREQ,
           (int)esp_reset_reason());
}
