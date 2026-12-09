# STM32 CMSIS 8x8 Matrix Display

An 8x8 LED matrix display project built using an STM32F103C8T6 (Blue Pill).

## Hardware
- STM32F103C8T6
- 8x8 LED Matrix
- 74HC595 Shift Register

## Development
- Bare-metal C
- CMSIS
- ARM GCC Toolchain
- Make

## Features
- GPIO-based 74HC595 control
- Timer-based LED matrix multiplexing
- Interrupt-driven display refresh

## PS
- I dont know why but setting psc=7999, arr=0 only runs timer trigger once and stops, so psc=7, arr=999 works and timer = 1khz and trigger at every 1ms.
