#include "usart.h"
#include "stm32f103xb.h"

#include <stdarg.h>
#include <stdint.h>

void usart1_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_USART1EN;

    // PA9: Alternate function push-pull, 50MHz
    GPIOA->CRH &= ~(0xF << 4);
    GPIOA->CRH |=  (0xB << 4);

    // PA10: Floating input
    GPIOA->CRH &= ~(0xF << 8);
    GPIOA->CRH |=  (0x4 << 8);

    // PCLK2 = 72MHz, baud = 115200
    USART1->BRR = 69;

    USART1->CR1 = USART_CR1_TE | USART_CR1_RE;
    USART1->CR1 |= USART_CR1_UE;
}

void usart1_send_char(char c)
{
    while (!(USART1->SR & USART_SR_TXE));

    USART1->DR = (uint8_t)c;
}

void usart1_send_string(const char *str)
{
    while (*str)
        usart1_send_char(*str++);
}

static void print_unsigned(uint32_t value, uint8_t base, uint8_t uppercase)
{
    char buffer[32];
    uint8_t i = 0;

    const char *digits = uppercase
        ? "0123456789ABCDEF"
        : "0123456789abcdef";

    if (value == 0)
    {
        usart1_send_char('0');
        return;
    }

    while (value)
    {
        buffer[i++] = digits[value % base];
        value /= base;
    }

    while (i)
        usart1_send_char(buffer[--i]);
}

static void print_signed(int32_t value)
{
    if (value < 0)
    {
        usart1_send_char('-');

        // Handles INT32_MIN without signed overflow
        print_unsigned(0U - (uint32_t)value, 10, 0);
    }
    else
    {
        print_unsigned((uint32_t)value, 10, 0);
    }
}

void usart1_printf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);

    while (*fmt)
    {
        if (*fmt != '%')
        {
            usart1_send_char(*fmt++);
            continue;
        }

        fmt++;

        switch (*fmt)
        {
            case 'd':
            case 'i':
                print_signed(va_arg(args, int32_t));
                break;

            case 'u':
                print_unsigned(va_arg(args, uint32_t), 10, 0);
                break;

            case 'x':
                print_unsigned(va_arg(args, uint32_t), 16, 0);
                break;

            case 'X':
                print_unsigned(va_arg(args, uint32_t), 16, 1);
                break;

            case 'c':
                usart1_send_char((char)va_arg(args, int));
                break;

            case 's':
            {
                const char *str = va_arg(args, const char *);

                if (!str)
                    str = "(null)";

                usart1_send_string(str);
                break;
            }

            case '%':
                usart1_send_char('%');
                break;

            default:
                usart1_send_char('%');

                if (*fmt)
                    usart1_send_char(*fmt);

                break;
        }

        if (*fmt)
            fmt++;
    }

    va_end(args);
}
