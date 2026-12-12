#include "io.h"
#include "uart/uart.h"
#include <stdint.h>

void io_init() {
    uart_init(0); // uses std baudrate
}

void puts(const char* s) {
    uart_puts(s);
}

void putc(char c) {
    uart_putc(c);
}

uint8_t count_digits_int32(int32_t number) {
    uint8_t digits = 0;
    do {
        number /= 10;
        digits++;
    } while (number != 0);

    return digits;
}

void putint32(int32_t number) {
    uint8_t digits = count_digits_int32(number);
    
    char *c[digits];

    if (number < 0) {
        putc(*"-");
    }
    
    int32_t divisor = 1;
    for (uint8_t i = 1; i < digits; i++) {
        divisor *= 10;
    }

    while (divisor > 0) {
        uint8_t digit = (number/divisor) % 10;
        putc(*"0" + digit);
        divisor /= 10;
    }
}

void putvec(vector str, char vec_type) {
    int32_t indx = 0;
    while (indx < str.elements) {
        if (vec_type == *"i") {
            putint32(((int32_t *)str.data)[indx]);
            puts("\n");
        } else {
            putc(((char *)str.data)[indx]);
        }
        indx++;
    }
}
