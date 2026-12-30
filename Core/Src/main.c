#include <stdint.h>
#include "stm32f4xx.h"

#define GPIOA_CLOCK_ENABLE   (1U << 0)
#define USART2_CLOCK_ENABLE  (1U << 17)

static void uart2_tx_init(void);
static void uart2_write(char ch);

int main(void)
{
    uart2_tx_init();

    while (1)
    {
        uart2_write('Y');

        for (volatile uint32_t i = 0; i < 1000000U; i++)
        {
        }
    }
}

static void uart2_tx_init(void)
{
    // Enable GPIOA and USART2 clocks
    RCC->AHB1ENR |= GPIOA_CLOCK_ENABLE;
    RCC->APB1ENR |= USART2_CLOCK_ENABLE;

    // PA2 as alternate-function mode
    GPIOA->MODER &= ~(3U << 4);
    GPIOA->MODER |=  (2U << 4);

    // PA2 as push-pull
    GPIOA->OTYPER &= ~(1U << 2);

    // No pull-up or pull-down
    GPIOA->PUPDR &= ~(3U << 4);

    // Low speed is sufficient for UART TX
    GPIOA->OSPEEDR &= ~(3U << 4);

    // PA2 uses USART2_TX, AF7
    GPIOA->AFR[0] &= ~(0xFU << 8);
    GPIOA->AFR[0] |=  (7U << 8);

    // APB1 clock = 42 MHz, baud rate = 115200
    USART2->BRR = 138U;

    // 8 data bits, no parity, 1 stop bit, oversampling by 16
    USART2->CR1 = 0;
    USART2->CR2 = 0;
    USART2->CR3 = 0;

    // Enable transmitter and USART
    USART2->CR1 |= USART_CR1_TE;
    USART2->CR1 |= USART_CR1_UE;
}

static void uart2_write(char ch)
{
    // Wait until transmit data register is empty
    while ((USART2->SR & USART_SR_TXE) == 0U)
    {
    }

    USART2->DR = (uint8_t)ch;

    // Wait until the complete character is transmitted
    while ((USART2->SR & USART_SR_TC) == 0U)
    {
    }
}
