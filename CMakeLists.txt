
cmake_minimum_required(VERSION 3.20)

project(rp2350_kernel C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(kernel.elf
    src/main.c
    src/kernel.c
    src/syscall.c
    src/process_manager.c
    arch/arm/cortex_m33/startup.S
    arch/arm/cortex_m33/svc.c
    platforms/rp2350/uart.c
    platforms/rp2350/ram.c
    hal/memory_manager.c
    hal/io.c
    lib/vector.c
    lib/memcpy.c
    lib/elf.c
    filesystem/vfs.c
)

target_compile_options(kernel.elf PRIVATE
    -mcpu=cortex-m33
    -mthumb
    -ffreestanding
    -fno-builtin
    -ffunction-sections
    -fdata-sections
    -Wall
    -Wextra
    -O0
    -g3
)

target_link_options(kernel.elf PRIVATE
    -mcpu=cortex-m33
    -mthumb
    -nostdlib
    -T${CMAKE_SOURCE_DIR}/linker.ld
    -Wl,--gc-sections
    -Wl,--build-id=none
)

target_include_directories(kernel.elf PRIVATE
    ${CMAKE_SOURCE_DIR}/drivers
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/hal
    ${CMAKE_SOURCE_DIR}/lib
    ${CMAKE_SOURCE_DIR}/filesystem
)

target_link_libraries(kernel.elf PRIVATE gcc)

set_target_properties(kernel.elf PROPERTIES
    SUFFIX ""
)

