#include <stdint.h>

#include "i2c/i2c.h"
#include "io.h"
#include "spi/spi.h"
#include "uart/uart.h"

int kernel_main(void)
{
    uint8_t tx = 0xa5u;
    uint8_t rx = 0u;
    uint8_t temp[2];
    int16_t raw_temp;

    io_init();

    if (spi_init(SPI_BAUDRATE) < 0 || spi_xfer(&tx, &rx, 1u) < 0) {
        puts("SPI: failed\n");
    } else {
        puts("SPI: sent 165, received ");
        putint32(rx);
        puts("\n");
    }

    if (i2c_init(I2C_BAUDRATE) < 0 ||
        i2c_reg_read(0x48u, 0u, temp, 2u) < 0) {
        puts("I2C: no device at 0x48\n");
    } else {
        raw_temp = (int16_t)(((uint16_t)temp[0] << 8) | temp[1]);
        puts("I2C: TMP102 at 0x48: ");
        putint32(raw_temp / 256);
        puts(" C\n");
    }

    for (;;) {
    }
}
