#include "spi/spi.h"

#include <stdbool.h>
#include <stdint.h>

#define SPI_BASE 0x40080000u
#define IO_BANK0 0x40028000u
#define PADS_BANK0 0x40038000u
#define RESETS 0x40020000u
#define SIO 0xd0000000u

#define REG(base, offset) (*(volatile uint32_t *)(uintptr_t)((base) + (offset)))

#define SPI_CR0 0x00u
#define SPI_CR1 0x04u
#define SPI_DR 0x08u
#define SPI_SR 0x0cu
#define SPI_CPSR 0x10u

#define SPI_ENABLE (1u << 1)
#define SPI_TNF (1u << 1)
#define SPI_RNE (1u << 2)
#define SPI_BUSY (1u << 4)

#define SPI0_RESET (1u << 18)
#define IO_BANK_RESET (1u << 6)
#define PADS_BANK_RESET (1u << 9)

#define SPI_FUNC 1u
#define SIO_FUNC 5u
#define SIO_OUT_SET 0x14u
#define SIO_OUT_CLR 0x18u
#define SIO_OE_SET 0x24u

static bool ready;

static void reset_release(void)
{
    uint32_t mask = SPI0_RESET | IO_BANK_RESET | PADS_BANK_RESET;
    REG(RESETS, 0x00u) &= ~mask;
    while ((REG(RESETS, 0x08u) & mask) != mask) {
    }
}

static void spi_pin(uint32_t pin, uint32_t function, bool input)
{
    if (input) {
        REG(PADS_BANK0, 0x04u + pin * 4u) |= 1u << 6;
    }
    REG(IO_BANK0, 0x04u + pin * 8u) =
        (REG(IO_BANK0, 0x04u + pin * 8u) & ~0x1fu) | function;
}

static bool divider(uint32_t baudrate, uint32_t *prescale,
                    uint32_t *serial_rate)
{
    uint32_t wanted;
    uint32_t cpsr;

    if (baudrate == 0u || SPI_CLOCK_HZ == 0u) {
        return false;
    }

    wanted = SPI_CLOCK_HZ / baudrate;
    if ((SPI_CLOCK_HZ % baudrate) != 0u) {
        ++wanted;
    }
    if (wanted < 2u) {
        wanted = 2u;
    }

    for (cpsr = 2u; cpsr <= 254u; cpsr += 2u) {
        uint32_t scr_div = wanted / cpsr;
        if ((wanted % cpsr) != 0u) {
            ++scr_div;
        }
        if (scr_div == 0u) {
            scr_div = 1u;
        }
        if (scr_div <= 256u) {
            *prescale = cpsr;
            *serial_rate = scr_div - 1u;
            return true;
        }
    }
    return false;
}

int32_t spi_init(uint32_t baudrate)
{
    uint32_t prescale;
    uint32_t serial_rate;
    uint32_t actual_baudrate;
    uint32_t cs_mask = 1u << 17;

    if (baudrate == 0u) {
        baudrate = SPI_BAUDRATE;
    }
    if (!divider(baudrate, &prescale, &serial_rate)) {
        return SPI_ERR;
    }

    reset_release();
    spi_pin(16u, SPI_FUNC, true);  /* MISOo */
    spi_pin(18u, SPI_FUNC, false); /* SCK */
    spi_pin(19u, SPI_FUNC, false); /* MoSI */
    spi_pin(17u, SIO_FUNC, false); /* cs */
    REG(SIO, SIO_OUT_SET) = cs_mask;
    REG(SIO, SIO_OE_SET) = cs_mask;

    REG(SPI_BASE, SPI_CR1) = 0u;
    while ((REG(SPI_BASE, SPI_SR) & SPI_RNE) != 0u) {
        (void)REG(SPI_BASE, SPI_DR);
    }
    REG(SPI_BASE, SPI_CPSR) = prescale;
    REG(SPI_BASE, SPI_CR0) = 7u | (serial_rate << 8); /* 8-bit, mode 0 */
    REG(SPI_BASE, SPI_CR1) = SPI_ENABLE;

    actual_baudrate = SPI_CLOCK_HZ / (prescale * (serial_rate + 1u));
    ready = true;
    return (int32_t)actual_baudrate;
}

int32_t spi_xfer(const uint8_t *tx, uint8_t *rx, uint32_t len)
{
    uint32_t i;
    uint32_t cs_mask = 1u << 17;

    if (!ready) {
        return SPI_ERR_INIT;
    }
    if (len > 0x7fffffffu) {
        return SPI_ERR;
    }
    if (len == 0u) {
        return 0;
    }

    REG(SIO, SIO_OUT_CLR) = cs_mask;
    for (i = 0u; i < len; ++i) {
        uint8_t out = tx == 0 ? 0xffu : tx[i];

        while ((REG(SPI_BASE, SPI_SR) & SPI_TNF) == 0u) {
        }
        REG(SPI_BASE, SPI_DR) = out;
        while ((REG(SPI_BASE, SPI_SR) & SPI_RNE) == 0u) {
        }
        if (rx != 0) {
            rx[i] = (uint8_t)REG(SPI_BASE, SPI_DR);
        } else {
            (void)REG(SPI_BASE, SPI_DR);
        }
    }

    while ((REG(SPI_BASE, SPI_SR) & SPI_BUSY) != 0u) {
    }
    REG(SIO, SIO_OUT_SET) = cs_mask;
    return 0;
}

int32_t spi_write(const uint8_t *data, uint32_t len)
{
    return spi_xfer(data, 0, len);
}

int32_t spi_read(uint8_t *data, uint32_t len)
{
    return spi_xfer(0, data, len);
}
