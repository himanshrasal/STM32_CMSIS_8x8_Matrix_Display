#ifndef MATRIX_H
#define MATRIX_H

#include <stdint.h>

void matrix_init(void);

void framebuffer_clear(void);

void matrix_scan_col(const uint8_t col, uint8_t current_bitplane);

void framebuffer_set_pixel(uint8_t x, uint8_t y, uint8_t state);

void framebuffer_draw(const uint8_t frame[8][4]);

void framebuffer_invert(void);

#endif