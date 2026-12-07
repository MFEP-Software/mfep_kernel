#include <stdint.h>

#define UART_BAUDRATE 115200

void uart_init(uint32_t);
void uart_putc(char);
void uart_puts(const char*);
