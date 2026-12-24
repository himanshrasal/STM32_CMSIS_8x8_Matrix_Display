#include <stm32f103xb.h>
#include <stdint.h>
#include "battery.h"
#include "timer.h"

void battery_init()
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_ADC1EN;
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_ADCPRE) | RCC_CFGR_ADCPRE_DIV6;

    GPIOB->CRL &= ~(0xFU << 4); // sets cnf = 00 (analog), mode = 00 (input)

    ADC1->SMPR2 |= (0x7U << 27); // channel 9
    ADC1->SMPR1 |= (0x7U << 21); // channel 17

    ADC1->CR2 |= ADC_CR2_TSVREFE; // enable 1.20v reference
    ADC1->CR2 |= ADC_CR2_ADON;

    // delay for adc reference startup
    delay_ms(2U);

    ADC1->CR2 |= ADC_CR2_RSTCAL; // reset adc calib once
    while (ADC1->CR2 & ADC_CR2_RSTCAL)
        ; // wait until calibrate reset

    ADC1->CR2 |= ADC_CR2_CAL; // calibrate adc
    while (ADC1->CR2 & ADC_CR2_CAL)
        ; // wait for calibration
}

static uint16_t adc_read(uint8_t channel)
{
    ADC1->SQR3 = (channel & 0x1FU); // put channel in SQ1 (L=0 -> 1 conversion)
    ADC1->SR = ~ADC_SR_EOC;         // clear stale EOC flag (rc_w0)
    ADC1->CR2 |= ADC_CR2_ADON;      // trigger single conversion
    while (!(ADC1->SR & ADC_SR_EOC))
        ;                                  // wait until done
    return (uint16_t)(ADC1->DR & 0x0FFFU); // 12-bit result (0..4095)
}

uint32_t battery_read_mv()
{
    uint16_t vref = adc_read(17);
    uint16_t bat = adc_read(9);

    if (vref == 0)
    {
        return 0;
    }

    return ((uint32_t)bat * 2400U) / vref;
}