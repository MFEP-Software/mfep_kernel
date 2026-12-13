#include "i2c/i2c.h"

#include <stdbool.h>
#include <stdint.h>

#define I2C_BASE 0x40090000u
#define IO_BANK0 0x40028000u
#define PADS_BANK0 0x40038000u
#define RESETS 0x40020000u

#define REG(base, offset) (*(volatile uint32_t *)(uintptr_t)((base) + (offset)))

#define I2C_CON 0x00u
#define I2C_TAR 0x04u
#define I2C_DATA_CMD 0x10u
#define I2C_SS_SCL_HCNT 0x14u
#define I2C_SS_SCL_LCNT 0x18u
#define I2C_FS_SCL_HCNT 0x1cu
#define I2C_FS_SCL_LCNT 0x20u
#define I2C_RAW_INTR_STAT 0x34u
#define I2C_RX_TL 0x38u
#define I2C_TX_TL 0x3cu
#define I2C_CLR_TX_ABRT 0x54u
#define I2C_CLR_STOP_DET 0x60u
#define I2C_ENABLE 0x6cu
#define I2C_TXFLR 0x74u
#define I2C_RXFLR 0x78u
#define I2C_TX_ABRT_SOURCE 0x80u
#define I2C_ENABLE_STATUS 0x9cu

#define CON_MASTER (1u << 0)
#define CON_STANDARD (1u << 1)
#define CON_FAST (2u << 1)
#define CON_RESTART (1u << 5)
#define CON_SLAVE_DISABLE (1u << 6)
#define CON_TX_EMPTY_CTRL (1u << 8)

#define INTR_TX_EMPTY (1u << 4)
#define INTR_TX_ABORT (1u << 6)
#define INTR_STOP (1u << 9)
#define CMD_READ (1u << 8)
#define CMD_STOP (1u << 9)
#define CMD_RESTART (1u << 10)

#define I2C0_RESET (1u << 4)
#define IO_BANK_RESET (1u << 6)
#define PADS_BANK_RESET (1u << 9)

static bool ready;

static void reset_release(void)
{
    uint32_t mask = I2C0_RESET | IO_BANK_RESET | PADS_BANK_RESET;
    REG(RESETS, 0x00u) &= ~mask;
    while ((REG(RESETS, 0x08u) & mask) != mask) {
    }
}

static void i2c_pin(uint32_t pin)
{
    REG(PADS_BANK0, 0x04u + pin * 4u) |= (1u << 6) | (1u << 3) | (1u << 1);
    REG(IO_BANK0, 0x04u + pin * 8u) =
        (REG(IO_BANK0, 0x04u + pin * 8u) & ~0x1fu) | 3u;
}

static bool aborted(void)
{
    if ((REG(I2C_BASE, I2C_RAW_INTR_STAT) & INTR_TX_ABORT) == 0u) {
        return false;
    }
    (void)REG(I2C_BASE, I2C_TX_ABRT_SOURCE);
    (void)REG(I2C_BASE, I2C_CLR_TX_ABRT);
    return true;
}

static bool wait_tx(void)
{
    while ((REG(I2C_BASE, I2C_RAW_INTR_STAT) & INTR_TX_EMPTY) == 0u) {
        if (aborted()) {
            return false;
        }
    }
    return !aborted();
}

int32_t i2c_init(uint32_t baudrate)
{
    uint64_t period;
    uint32_t high_count;
    uint32_t low_count;
    uint32_t speed;

    if (baudrate == 0u) {
        baudrate = I2C_BAUDRATE;
    }
    if (baudrate > 1000000u) {
        return I2C_ERR;
    }

    period = ((uint64_t)I2C_CLOCK_HZ + baudrate - 1u) / baudrate;
    low_count = (uint32_t)(period * 3u / 5u);
    high_count = (uint32_t)(period - low_count);
    if (low_count < 8u || high_count < 8u ||
        low_count > 0xffffu || high_count > 0xffffu) {
        return I2C_ERR;
    }

    reset_release();
    i2c_pin(4u); /* SDA */
    i2c_pin(5u); /* SCL */

    REG(I2C_BASE, I2C_ENABLE) = 0u;
    while ((REG(I2C_BASE, I2C_ENABLE_STATUS) & 1u) != 0u) {
    }

    speed = baudrate <= 100000u ? CON_STANDARD : CON_FAST;
    REG(I2C_BASE, I2C_CON) = CON_MASTER | speed | CON_RESTART |
                             CON_SLAVE_DISABLE | CON_TX_EMPTY_CTRL;
    REG(I2C_BASE, I2C_TX_TL) = 0u;
    REG(I2C_BASE, I2C_RX_TL) = 0u;
    if (baudrate <= 100000u) {
        REG(I2C_BASE, I2C_SS_SCL_HCNT) = high_count;
        REG(I2C_BASE, I2C_SS_SCL_LCNT) = low_count;
    } else {
        REG(I2C_BASE, I2C_FS_SCL_HCNT) = high_count;
        REG(I2C_BASE, I2C_FS_SCL_LCNT) = low_count;
    }
    (void)REG(I2C_BASE, I2C_CLR_TX_ABRT);
    (void)REG(I2C_BASE, I2C_CLR_STOP_DET);
    REG(I2C_BASE, I2C_ENABLE) = 1u;

    ready = true;
    return 0;
}

int32_t i2c_xfer(uint8_t address, const uint8_t *tx, uint32_t tx_len,
                 uint8_t *rx, uint32_t rx_len)
{
    uint32_t i;

    if (!ready) {
        return I2C_ERR_INIT;
    }
    if (address >= 0x80u || (tx_len != 0u && tx == 0) ||
        (rx_len != 0u && rx == 0) || (tx_len == 0u && rx_len == 0u)) {
        return I2C_ERR;
    }

    REG(I2C_BASE, I2C_ENABLE) = 0u;
    while ((REG(I2C_BASE, I2C_ENABLE_STATUS) & 1u) != 0u) {
    }
    (void)REG(I2C_BASE, I2C_CLR_TX_ABRT);
    (void)REG(I2C_BASE, I2C_CLR_STOP_DET);
    REG(I2C_BASE, I2C_TAR) = address;
    REG(I2C_BASE, I2C_ENABLE) = 1u;

    for (i = 0u; i < tx_len; ++i) {
        uint32_t command = tx[i];
        if (i + 1u == tx_len && rx_len == 0u) {
            command |= CMD_STOP;
        }
        REG(I2C_BASE, I2C_DATA_CMD) = command;
        if (!wait_tx()) {
            return I2C_ERR_ABORT;
        }
    }

    for (i = 0u; i < rx_len; ++i) {
        uint32_t command = CMD_READ;
        if (i == 0u && tx_len != 0u) {
            command |= CMD_RESTART;
        }
        if (i + 1u == rx_len) {
            command |= CMD_STOP;
        }
        REG(I2C_BASE, I2C_DATA_CMD) = command;

        while (REG(I2C_BASE, I2C_RXFLR) == 0u) {
            if (aborted()) {
                return I2C_ERR_ABORT;
            }
        }
        rx[i] = (uint8_t)REG(I2C_BASE, I2C_DATA_CMD);
    }

    while ((REG(I2C_BASE, I2C_RAW_INTR_STAT) & INTR_STOP) == 0u) {
        if (aborted()) {
            return I2C_ERR_ABORT;
        }
    }
    (void)REG(I2C_BASE, I2C_CLR_STOP_DET);
    return aborted() ? I2C_ERR_ABORT : 0;
}

int32_t i2c_write(uint8_t address, const uint8_t *data, uint32_t len)
{
    return i2c_xfer(address, data, len, 0, 0);
}

int32_t i2c_read(uint8_t address, uint8_t *data, uint32_t len)
{
    return i2c_xfer(address, 0, 0, data, len);
}

int32_t i2c_reg_read(uint8_t address, uint8_t reg,
                     uint8_t *data, uint32_t len)
{
    return i2c_xfer(address, &reg, 1u, data, len);
}
