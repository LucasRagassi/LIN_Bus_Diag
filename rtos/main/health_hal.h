#ifndef HEALTH_HAL_H
#define HEALTH_HAL_H

#include <stdint.h>

// Task context only. Unsigned seconds since boot and heap statistics in bytes.
typedef struct {
    uint32_t uptime_s;
    uint32_t free_bytes;
    uint32_t min_bytes;
} health_metrics_t;

health_metrics_t health_read(void);
void health_print_boot(void);

#endif
