#include "stm32f103xb.h"
#include "matrix.h"
#include "timer.h"

int main(void)
{

    // Enable GPIOC clock
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;

    // Configure PC13 as general-purpose push-pull output, 2 MHz
    GPIOC->CRH &= ~(0xFU << 20);
    GPIOC->CRH |= (0x2U << 20);

    __disable_irq();

    SCB->VTOR = 0x08000000UL;
    __DSB();
    __ISB();

    matrix_init();
    matrix_clear();
    matrix_invert();

    timer_init();

    __enable_irq();

    while (1)
    {

        for (uint8_t i = 0; i < 8; i++)
        {
            matrix_clear();
            matrix_set_pixel(i, i, 1);

            for (uint32_t j = 0; j <= 0xFFFF; j++)
                ;
        }
        for (uint8_t i = 6; i > 0; i--)
        {
            matrix_clear();
            matrix_set_pixel(i, i, 1);

            for (uint32_t j = 0; j <= 0xFFFF; j++)
                ;
        }
    }
}