#pragma once

#include <stdint.h>

#ifndef I2C_CLOCK_HZ
#define I2C_CLOCK_HZ 150000000u
#endif

#define I2C_BAUDRATE 100000u
#define I2C_ERR       (-1)
#define I2C_ERR_ABORT (-2)
#define I2C_ERR_INIT  (-3)

/* GPIO4=SDA, GPIO5=SCL. */
int32_t i2c_init(uint32_t baudrate);


int32_t i2c_xfer(uint8_t address, const uint8_t *tx, uint32_t tx_len,
                 uint8_t *rx, uint32_t rx_len);
int32_t i2c_write(uint8_t address, const uint8_t *data, uint32_t len);

int32_t i2c_read(uint8_t address, uint8_t *data, uint32_t len);

int32_t i2c_reg_read(uint8_t address, uint8_t reg,
    
                     uint8_t *data, uint32_t len);
