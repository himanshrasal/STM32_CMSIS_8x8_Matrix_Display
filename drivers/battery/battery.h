#ifndef BATTERY_H
#define BATTERY_H

#include <stdint.h>

void battery_init(void);
uint32_t battery_read_mv(void);

#endif