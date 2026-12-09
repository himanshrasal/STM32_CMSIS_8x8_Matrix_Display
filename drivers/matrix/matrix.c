#include <stdint.h>
#include <stm32f103xb.h>

/* 74HC595 connections */
#define SR_DS (1U << 0)     // PB0
#define SR_LATCH (1U << 1)  // PB1
#define SR_CLOCK (1U << 10) // PB10

static uint8_t framebuffer[8];

void matrix_init()
{
    // setup clock
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN;

    GPIOA->CRL = 0x22222222u;                     // enable port a 0-7
    GPIOB->CRL = (GPIOB->CRL & ~0xFFU) | 0x22U;   // enable port b 0-1
    GPIOB->CRH = (GPIOB->CRH & ~0xF00U) | 0x200U; // enable port b 10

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
        framebuffer[i] = 0;
    }
}

void matrix_scan_col(uint8_t col)
{
    if (col >= 8)
        return;

    uint8_t columnData = 0;

    for (uint8_t row = 0; row < 8; row++)
    {
        uint8_t colPixel = (framebuffer[row] >> (7U - col) & 1U);
        columnData |= colPixel << row;
    }

    GPIOA->BRR = 0xFFU;
    GPIOB->BRR = SR_LATCH; // enable transmit

    for (uint8_t transmit = 0; transmit < 8; transmit++)
    {

        if (col == transmit)
            GPIOB->BRR = SR_DS;
        else
            GPIOB->BSRR = SR_DS;

        GPIOB->BSRR = SR_CLOCK;
        GPIOB->BRR = SR_CLOCK;
    }

    GPIOB->BSRR = SR_LATCH;
    GPIOA->BSRR = columnData;
}

void framebuffer_set_pixel(uint8_t x, uint8_t y, uint8_t state)
{
    if (x >= 8 || y >= 8)
    {
        return;
    }

    if (state)
        framebuffer[y] |= (0x1U << (7U - x));
    else
        framebuffer[y] &= ~(0x1U << (7U - x));
}

void framebuffer_draw(const uint8_t frame[8])
{
    for (uint8_t i = 0; i < 8; i++)
    {
        framebuffer[i] = frame[i];
    }
}

void framebuffer_invert()
{
    for (uint8_t i = 0; i < 8; i++)
    {
        framebuffer[i] = ~framebuffer[i];
    }
}