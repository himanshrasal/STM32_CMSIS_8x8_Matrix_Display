#include <stm32f103xb.h>
#include <stdint.h>
#include "matrix.h"
#include "timer.h"
#include "animation.h"

#include "animations/glow.h"


int main(void)
{
    // timer setup
    __disable_irq();
    
    SCB->VTOR = 0x08000000UL;
    __DSB();
    __ISB();
    
    matrix_init();
    framebuffer_clear();
    
    timer_init();
    
    __enable_irq(); // enable timer isr
    

    
    set_animation(&glow, 1);
    start_animation();
    while (1)
    {
        update_animation();
    }
}