#ifndef TIMER_H
#define TIMER_H

extern volatile uint32_t system_ms;

void timer_init(void);
void delay_ms(uint32_t ms);

#endif