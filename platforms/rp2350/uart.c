#include "uart/uart.h"
#include <stdint.h>

#define UART0_BASE  0x40070000u

#define UART0_DR    (*(volatile uint32_t *)(UART0_BASE + 0x000))
#define UART0_FR    (*(volatile uint32_t *)(UART0_BASE + 0x018))
#define UART0_IBRD  (*(volatile uint32_t *)(UART0_BASE + 0x024))
#define UART0_FBRD  (*(volatile uint32_t *)(UART0_BASE + 0x028))
#define UART0_LCR_H (*(volatile uint32_t *)(UART0_BASE + 0x02C))
#define UART0_CR    (*(volatile uint32_t *)(UART0_BASE + 0x030))

#define UART_CR_UARTEN (1u << 0)
#define UART_CR_TXE    (1u << 8)
#define UART_CR_RXE    (1u << 9)

#define UART_CR_EN (UART_CR_UARTEN | UART_CR_TXE | UART_CR_RXE)

#define UART_FR_TXFF (1u << 5)
#define UART_CLOCK_HZ 150000000u  // Example clock


// gpio fabric
#define IO_BANK0_BASE 0x40028000
#define GPIO0_CTRL (*(volatile uint32_t *)(IO_BANK0_BASE + 0x004))
#define GPIO1_CTRL (*(volatile uint32_t *)(IO_BANK0_BASE + 0x00c))

void uart_init(uint32_t baudrate)
{
    if (baudrate == 0) {
        baudrate = UART_BAUDRATE;
    }
    // Disable UART before configuring it
    UART0_CR = 0;

    // Calculate baud rate divisors (rounded)
    uint32_t divisor = (UART_CLOCK_HZ * 4u + baudrate / 2u)
                       / baudrate;

    UART0_IBRD = divisor / 64u;
    UART0_FBRD = divisor % 64u;

    // 8 data bits, no parity, 1 stop bit, FIFO enabled
    UART0_LCR_H = (3u << 5) | (1u << 4);

    // Enable UART, transmitter and receiver
    UART0_CR = (1u << 0) | (1u << 8) | (1u << 9);

    // set UART0 GPIO pins to GPIO0 and GPIO1
    GPIO0_CTRL = (GPIO0_CTRL & ~0x1Fu) | 2u;
    GPIO1_CTRL = (GPIO1_CTRL & ~0x1Fu) | 2u;
}


void uart_putc(char c)
{
    while (UART0_FR & UART_FR_TXFF)
    {
        // Wait for FIFO space
    }

    UART0_DR = (uint32_t)c;
}

void uart_puts(const char *str)
{
    while (*str)
    {
        uart_putc(*str++);
    }
}
