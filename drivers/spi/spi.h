#pragma once

#include <stdint.h>

#ifndef SPI_CLOCK_HZ
#define SPI_CLOCK_HZ 150000000u
#endif

#define SPI_BAUDRATE 1000000u
#define SPI_MODE_0   0u
#define SPI_ERR      (-1)
#define SPI_ERR_INIT (-2)

/* GPIO16=MISO, GPIO17=CS, GPIO18=SCK, GPIO19=MOSI. glaub ich*/
int32_t spi_init(uint32_t baudrate);

/* tx/rx ?0 */
int32_t spi_xfer(const uint8_t *tx, uint8_t *rx, uint32_t len);
int32_t spi_write(const uint8_t *data, uint32_t len);
int32_t spi_read(uint8_t *data, uint32_t len);
