
ENTRY(Reset_Handler)

/* RP2350 memory layout */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x10000000, LENGTH = 4M
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 520K
}

/* ELF loadable segments */
PHDRS
{
    flash PT_LOAD FLAGS(5);
    ram   PT_LOAD FLAGS(6);
}

/* Initial stack pointer */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /* Vector table */
    .vectors :
    {
        . = ALIGN(512);
        KEEP(*(.vectors))
    } > FLASH :flash

    /* Kernel code and read-only data */
    .text :
    {
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH :flash

    /* Initialized variables */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH :ram

    _sidata = LOADADDR(.data);

    /* Zero-initialized variables */
    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM :ram

    /* Discard unnecessary metadata */
    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
    }
}

