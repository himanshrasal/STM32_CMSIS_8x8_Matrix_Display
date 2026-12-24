#ifndef USART_H
#define USART_H

#include <stdint.h>

void usart1_init(void);
void usart1_send_char(char c);
void usart1_send_string(const char *str);

void usart1_printf(const char *fmt, ...);

#endif
