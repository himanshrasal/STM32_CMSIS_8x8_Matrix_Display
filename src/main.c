#include <stm32f103xb.h>
#include <stdint.h>
#include "matrix.h"
#include "timer.h"
#include "animation.h"

int main(void)
{
    // timer setup
    __disable_irq();

    SCB->VTOR = 0x08000000UL;
    __DSB();
    __ISB();

    matrix_init();
    framebuffer_clear();
    framebuffer_invert();

    timer_init();

    __enable_irq(); // enable timer isr

    // temporary animation
    static const animationFrame tempAnimationFrames[] = {
        {.frame = {
             0b11111111,
             0b11111111,
             0b11111111,
             0b11111111,
             0b11111111,
             0b11111111,
             0b11111111,
             0b11111111},
         .durationms = 1000},
        {.frame = {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000}, .durationms = 1000}};

    static const animation tempAnimation = {.frames = tempAnimationFrames, .frame_count = sizeof(tempAnimationFrames) / sizeof(tempAnimationFrames[0])};

    set_animation(&tempAnimation, 1);
    start_animation();

    while (1)
    {
        update_animation();
    }
}