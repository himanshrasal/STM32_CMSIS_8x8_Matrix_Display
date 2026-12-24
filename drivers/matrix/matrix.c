#include <stdint.h>
#include <stm32f103xb.h>
#include "matrix.h"

/* 74HC595 connections */
#define SR_DS (1U << 0)     // PB0
#define SR_LATCH (1U << 11) // PB11
#define SR_CLOCK (1U << 10) // PB10

static uint8_t framebuffer[8][4];

// {{00001111, 00001111, 00001111, 00001111}   row1
// {00001111, 00001111, 00001111, 00001111}    row2
//     .                                       .
//     .                                       .
//     .                                       .
// {00001111, 00001111, 00001111, 00001111}}   row8

void matrix_init()
{
    // port setup clock
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN;

    GPIOA->CRL = 0x22222222u;                       // enable port a 0-7
    GPIOB->CRL = (GPIOB->CRL & ~0xFU) | 0x2U;       // enable PB0 only (leaves PB1 untouched)
    GPIOB->CRH = (GPIOB->CRH & ~0xFF00U) | 0x2200U; // enable PB10 and PB11

    // clear port a
    GPIOA->BRR = 0xFFU;

    // init shift register
    GPIOB->BRR = SR_DS | SR_CLOCK;
    GPIOB->BSRR = SR_LATCH;
}

void framebuffer_clear()
{
    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 4; j++)
        {
            framebuffer[i][j] = 0;
        }
    }
}

void matrix_scan_col(uint8_t current_col, uint8_t current_bitplane)
{
    if (current_col >= 8 || current_bitplane >= 4)
        return;

    uint8_t col_data = 0;
    uint8_t framebuffer_index = current_col / 2;

    for (uint8_t row = 0; row < 8; row++)
    {
        uint8_t pixel_brightness = framebuffer[row][framebuffer_index];

        if (current_col % 2)
            pixel_brightness &= 0x0FU;
        else
            pixel_brightness >>= 4;

        uint8_t pixel_bit = (pixel_brightness >> current_bitplane) & 1U;

        col_data |= pixel_bit << row; // stores current bitplanes pixel values in pixel data per row
    }

    GPIOA->BRR = 0xFFU;
    GPIOB->BRR = SR_LATCH; // enable transmit

    for (uint8_t transmit = 0; transmit < 8; transmit++)
    {

        if (current_col == (7 - transmit))
            GPIOB->BRR = SR_DS;
        else
            GPIOB->BSRR = SR_DS;

        GPIOB->BSRR = SR_CLOCK;
        GPIOB->BRR = SR_CLOCK;
    }

    GPIOB->BSRR = SR_LATCH;
    GPIOA->BSRR = col_data;
}

void framebuffer_set_pixel(uint8_t row, uint8_t col, uint8_t value)
{
    if (row >= 8 || col >= 8)
    {
        return;
    }

    if (value > 0xFU)
    {
        value = 0xFU;
    }

    uint8_t col_index = col / 2;

    if (col % 2)
    {
        framebuffer[row][col_index] = (framebuffer[row][col_index] & 0x0FU) | value;
    }
    else
    {
        framebuffer[row][col_index] = (framebuffer[row][col_index] & 0xF0U) | (value << 4);
    }
}

void framebuffer_draw(const uint8_t frame[8][4])
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq(); // disable interrupt while writing to framebuffer to remove overlap / broken frames displayed

    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 4; j++)
        {
            framebuffer[i][j] = frame[i][j];
        }
    }

    if (!primask) // keeps interrupt disabled if they are already disabled before calling this func
        __enable_irq();
}

void framebuffer_invert()
{
    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 4; j++)
        {
            framebuffer[i][j] ^= 0xFFU;
        }
    }
}