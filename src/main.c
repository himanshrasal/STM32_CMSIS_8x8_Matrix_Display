#include <stm32f103xb.h>
#include <stdint.h>
#include "timer.h"
#include "matrix.h"
#include "battery.h"
#include "animation.h"

#include "animations/glow.h"
#include "animations/artGlow.h"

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

    battery_init();

    static const animation *const anim_arr[] = {
        &glow,
        &artGlow};
    uint8_t anim_index = 0;
    uint8_t anim_arr_len = sizeof(anim_arr) / sizeof(anim_arr[0]);
    uint32_t anim_runtime = 10 * 1000; //*1k for seconds
    uint32_t anim_start=0;
    
    set_animation(anim_arr[anim_index], 1);
    start_animation();

    anim_start = system_ms;

    uint32_t last_bat_time = system_ms;
    while (1)
    {
        update_animation();

        if ((uint32_t)system_ms - last_bat_time > 1000U)
        {

            if (battery_read_mv() < 3450U)
            {
                __disable_irq();
                while (1)
                {
                    __WFI();
                }
            }
            last_bat_time = system_ms;
        }

        if ((system_ms - anim_start) > anim_runtime)
        {
            anim_index = (anim_index + 1) % anim_arr_len;
            stop_animation();
            set_animation(anim_arr[anim_index], 1);
            start_animation();
            
            anim_start = system_ms;
        }

        __WFI();
    }
}