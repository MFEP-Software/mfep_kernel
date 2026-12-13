#include <stddef.h>
#include <stdint.h>
#include "vector.h"

#pragma once



typedef struct  {
    char ei_mag[4];
    int8_t ei_class;
    int8_t ei_data;
    int8_t ei_version;
    int8_t ei_osabi;
    int8_t ei_abiversion;
    // 7 bytes padding inbetween
    int16_t e_type;
    int16_t e_machine;
    int32_t e_version;
    // 32 bit specific
    int32_t e_entry;
    int32_t e_phoff;
    int32_t e_shoff;
    // end 32 bit specific
    int32_t e_flags;
    int16_t e_ehsize;
    int16_t e_phentsize;
    int16_t e_phnum;
    int16_t e_shentsize;
    int16_t e_shnum;
    int16_t e_shstrndx;
    // END at 0x34
} raw_elf32;

typedef struct {
    char ei_mag[4];
    int8_t ei_class;
    int8_t ei_data;
    int8_t ei_version;
    int8_t ei_osabi;
    int8_t ei_abiversion;
    // 7 bytes padding inbetween
    int16_t e_type;
    int16_t e_machine;
    int32_t e_version;
    // 64 bit specific
    int64_t e_entry;
    int64_t e_phoff;
    int64_t e_shoff;
    // end 64 bit specific
    int32_t e_flags;
    int16_t e_ehsize;
    int16_t e_phentsize;
    int16_t e_phnum;
    int16_t e_shentsize;
    int16_t e_shnum;
    int16_t e_shstrndx;
    // END at 0x40
} raw_elf64;

typedef struct {
    int32_t p_type;
    // 32 bit specific
    int32_t p_offset;
    int32_t p_vaddr;
    int32_t p_paddr;
    int32_t p_filesz;
    int32_t p_memsz;
    int32_t p_flags;
    int32_t p_align;
    // end 32 bit specific
} raw_elf32_program_header;

typedef struct {
    int32_t p_type;
    // 64 bit specific
    int64_t p_offset;
    int64_t p_vaddr;
    int64_t p_paddr;
    int64_t p_filesz;
    int64_t p_memsz;
    int64_t p_flags;
    int64_t p_align;
    // end 64 bit specific
} raw_elf64_program_header;

typedef struct {
    int32_t sh_name;
    int32_t sh_type;
    // start 32 bit specific
    int32_t sh_flags;
    int32_t sh_addr;
    int32_t sh_offset;
    int32_t sh_size;
    // end 32 bit specific
    int32_t sh_link;
    int32_t sh_info;
    // start 32 bit specific
    int32_t sh_addralign;
    int32_t sh_entsize;
    // end 32 bit specific
    // end section header 0x28
} raw_elf32_section_header;

typedef struct {
    int32_t sh_name;
    int32_t sh_type;
    // start 64 bit specific
    int64_t sh_flags;
    int64_t sh_addr;
    int64_t sh_offset;
    int64_t sh_size;
    // end 64 bit specific
    int32_t sh_link;
    int32_t sh_info;
    // start 64 bit specific
    int64_t sh_addralign;
    int64_t sh_entsize;
    // end 64 bit specific
    // end section header 0x40
} raw_elf64_section_header;

void raw_elf32_create(void *, raw_elf32 *);
