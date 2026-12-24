#include <stm32f103xb.h>
#include "timer.h"
#include "matrix.h"

static uint8_t col = 0;
static uint8_t bitplane_ticks = 0;
static uint8_t current_bitplane = 0;

static uint8_t system_ms_counter = 0;
volatile uint32_t system_ms = 0;

void TIM2_IRQHandler(void)
{
    if (TIM2->SR & TIM_SR_UIF)
    {
        TIM2->SR &= ~TIM_SR_UIF;

        system_ms_counter++;
        if (system_ms_counter >= 10)
        {
            system_ms++;
            system_ms_counter = 0;
        }

        matrix_scan_col(col, current_bitplane); // every 100us so one colum acroos 4 bitplanes takes 100us*15 = 1.5ms

        bitplane_ticks++; // increments every 100us

        if (bitplane_ticks >= (1U << current_bitplane))
        {
            bitplane_ticks = 0;
            current_bitplane++;

            if (current_bitplane >= 4)
            {
                current_bitplane = 0;
                col = (col + 1) & 7;
            }
        }
    }
}

void timer_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    TIM2->CR1 = 0;
    TIM2->DIER = 0;

    TIM2->PSC = 7;
    TIM2->ARR = 99;
    TIM2->CNT = 0;

    TIM2->EGR = TIM_EGR_UG;
    TIM2->SR = 0;

    NVIC_DisableIRQ(TIM2_IRQn);
    NVIC_ClearPendingIRQ(TIM2_IRQn);
    NVIC_SetPriority(TIM2_IRQn, 1);

    TIM2->DIER = TIM_DIER_UIE;
    NVIC_EnableIRQ(TIM2_IRQn);

    TIM2->CR1 = TIM_CR1_CEN;
}

void delay_ms(uint32_t ms){
    uint32_t start = system_ms;
    while((system_ms - start) < ms){
        __NOP();
    }
}