# STM32 USART2 TX Driver (Register-Level)

A bare-metal STM32F4 project demonstrating UART transmission using direct peripheral-register access, without the STM32 HAL.

## Overview

This project configures **USART2** to transmit data through **PA2 (USART2_TX, AF7)**. It continuously sends the character `Y`.

### Configuration

| Parameter | Setting |
|---|---|
| MCU family | STM32F4 |
| USART peripheral | USART2 |
| TX GPIO | PA2 |
| Alternate function | AF7 |
| Peripheral bus | APB1 |
| APB1 clock assumed by code | 42 MHz |
| Baud rate | 115200 |
| Frame format | 8 data bits, no parity, 1 stop bit (8-N-1) |
| Oversampling | 16 |
| Driver style | Bare-metal / register-level |
| HAL dependency | None |

> **Clock assumption:** The source sets `USART2->BRR = 138U`, which corresponds to 42 MHz PCLK1 and 115200 baud with oversampling by 16. Ensure your clock-tree configuration actually supplies 42 MHz to APB1. Recalculate BRR if the clock changes.

## Repository Structure

```text
STM32-USART_TX-DRIVER/
├── Core/
│   └── Src/
│       └── main.c
└── README.md
```

## How It Works

1. **Enable peripheral clocks** – Enable GPIOA through `RCC_AHB1ENR` and USART2 through `RCC_APB1ENR`.
2. **Configure PA2** – Set `GPIOA_MODER` to alternate-function mode, configure output type and pull settings, and select AF7 in `GPIOA_AFR[0]`.
3. **Set baud rate** – Program `USART2_BRR` for the configured PCLK1 and baud rate.
4. **Configure frame format** – Clear `CR1`, `CR2`, and `CR3` to use the default 8-N-1 format and oversampling by 16.
5. **Enable transmission** – Set `TE` and `UE` in `USART2_CR1`.
6. **Transmit** – Wait for `TXE`, write the character to `USART2_DR`, and wait for `TC` before returning.

## Baud-Rate Calculation

For oversampling by 16:

```text
USARTDIV = fPCLK / (16 × BaudRate)
```

For the values assumed in this project:

```text
USARTDIV = 42,000,000 / (16 × 115,200)
         ≈ 22.78646

USART_BRR = 0x008A = 138
```

The result is specific to the stated peripheral clock and baud rate.

## Hardware / Testing

- Use an STM32F4 board that exposes PA2.
- Connect a USB-to-UART adapter's **RX** to the board's **PA2 (TX)**.
- Connect adapter GND to board GND.
- Configure the serial terminal to **115200 baud, 8 data bits, no parity, 1 stop bit**, with flow control disabled.
- Use the correct logic voltage for the board and adapter. Do not connect RS-232 voltage levels directly to an MCU UART pin.

The terminal should repeatedly display:

```text
YYYYYYYYYYYY...
```

## Important Notes

- The code is device-family-specific and uses STM32F4 register definitions from `stm32f4xx.h`.
- The APB1 clock assumption must match your actual clock configuration.
- The delay loop is only a simple demonstration delay; its duration depends on the core clock and compiler settings.
- This is a USART serial communication project, not an Ethernet implementation.
- For a different STM32 family or pin mapping, verify the device datasheet and reference manual before reusing the register settings.

## References

- STM32F4 device datasheet – alternate-function mapping.
- STM32F4 reference manual – RCC, GPIO, and USART chapters.
