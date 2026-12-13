#include "elf.h"

void raw_elf32_create(void *ptr, raw_elf32 *elf_ptr) {
    if (ptr == NULL) {
        return;
    }
    
    elf_ptr->ei_mag[0] = *(char*)ptr;
    elf_ptr->ei_mag[1] = *((char*)ptr+1);
    elf_ptr->ei_mag[2] = *((char*)ptr+2);
    elf_ptr->ei_mag[3] = *((char*)ptr+3);
    ptr += 4;
    elf_ptr->ei_class = *(int8_t*)ptr;
    ptr += 1;
    elf_ptr->ei_data = *(int8_t*)ptr;
    ptr += 1;
    elf_ptr->ei_version = *(int8_t*)ptr;
    ptr += 1;
    elf_ptr->ei_osabi = *(int8_t*)ptr;
    ptr += 1;
    elf_ptr->ei_abiversion = *(int8_t*)ptr;
    ptr += 8; // 1 + ei_pad
    elf_ptr->e_type = *(int16_t*)ptr;
    ptr += 2;
    elf_ptr->e_machine = *(int16_t*)ptr;
    ptr += 2;
    elf_ptr->e_version = *(int32_t*)ptr;
    ptr += 4;
    // start 32 bit specific
    elf_ptr->e_entry = *(int32_t*)ptr;
    ptr += 4;
    elf_ptr->e_phoff = *(int32_t*)ptr;
    ptr += 4;
    elf_ptr->e_shoff = *(int32_t*)ptr;
    ptr += 4;
    // end 32 bit specific
    elf_ptr->e_flags = *(int32_t*)ptr;
    ptr += 4;
    elf_ptr->e_ehsize= *(int16_t*)ptr;
    ptr += 2;
    elf_ptr->e_phentsize = *(int16_t*)ptr;
    ptr += 2;
    elf_ptr->e_phnum = *(int16_t*)ptr;
    ptr += 2;
    elf_ptr->e_shentsize = *(int16_t*)ptr;
    ptr += 2;
    elf_ptr->e_shnum = *(int16_t*)ptr;
    ptr += 2;
    elf_ptr->e_shstrndx = *(int16_t*)ptr;
}

void raw_elf32_program_header_create(void *ptr, raw_elf32_program_header *elf_ph_ptr) {
    if (ptr == NULL) {
        return;
    }

    elf_ph_ptr->p_type = *(int32_t*)ptr;
    ptr += 4;
    // start 32 bit specific
    elf_ph_ptr->p_offset = *(int32_t*)ptr;
    ptr += 4;
    elf_ph_ptr->p_vaddr = *(int32_t*)ptr;
    ptr += 4;
    elf_ph_ptr->p_paddr = *(int32_t*)ptr;
    ptr += 4;
    elf_ph_ptr->p_filesz = *(int32_t*)ptr;
    ptr += 4;
    elf_ph_ptr->p_memsz = *(int32_t*)ptr;
    ptr += 4;
    elf_ph_ptr->p_flags = *(int32_t*)ptr;
    ptr += 4;
    elf_ph_ptr->p_align = *(int32_t*)ptr;
    ptr += 4;
}

void raw_elf32_section_header_create(void *ptr, raw_elf32_section_header *elf_sh_ptr) {
    if (ptr == NULL) {
        return;
    }

    elf_sh_ptr->sh_name = *(int32_t*)ptr;
    ptr += 4;
    elf_sh_ptr->sh_type = *(int32_t*)ptr;
    ptr += 4;
    elf_sh_ptr->sh_flags = *(int32_t*)ptr;
    ptr += 4;
    elf_sh_ptr->sh_addr = *(int32_t*)ptr;
    ptr += 4;
    elf_sh_ptr->sh_offset = *(int32_t*)ptr;
    ptr += 4;
    elf_sh_ptr->sh_size = *(int32_t*)ptr;
    ptr += 4;
    elf_sh_ptr->sh_link = *(int32_t*)ptr;
    ptr += 4;
    elf_sh_ptr->sh_info = *(int32_t*)ptr;
    ptr += 4;
    elf_sh_ptr->sh_addralign = *(int32_t*)ptr;
    ptr += 4;
    elf_sh_ptr->sh_entsize = *(int32_t*)ptr;
    ptr += 4;
}
