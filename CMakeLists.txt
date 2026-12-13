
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
    platforms/rp2350/i2c.c
    platforms/rp2350/spi.c
    platforms/rp2350/ram.c
    hal/memory_manager.c
    hal/io.c
    lib/vector.c
    lib/memcpy.c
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

add_executable(protocol-test.elf
    tests/protocol_test.c
    arch/arm/cortex_m33/startup.S
    arch/arm/cortex_m33/svc.c
    platforms/rp2350/uart.c
    platforms/rp2350/i2c.c
    platforms/rp2350/spi.c
    hal/io.c
    src/syscall.c
)
target_compile_options(protocol-test.elf PRIVATE
    -mcpu=cortex-m33 -mthumb -ffreestanding -fno-builtin
    -ffunction-sections -fdata-sections -Wall -Wextra -O0 -g3
)
target_link_options(protocol-test.elf PRIVATE
    -mcpu=cortex-m33 -mthumb -nostdlib
    -T${CMAKE_SOURCE_DIR}/linker.ld
    -Wl,--gc-sections -Wl,--build-id=none
)
target_include_directories(protocol-test.elf PRIVATE
    ${CMAKE_SOURCE_DIR}/drivers ${CMAKE_SOURCE_DIR}/hal
    ${CMAKE_SOURCE_DIR}/lib
)
target_link_libraries(protocol-test.elf PRIVATE gcc)
set_target_properties(protocol-test.elf PROPERTIES SUFFIX "")

# Build Bramble with the host compiler, separately from the ARM cross-build.
include(ExternalProject)

set(BRAMBLE_SOURCE_DIR "${CMAKE_SOURCE_DIR}/third_party/Bramble")
set(BRAMBLE_BUILD_DIR "${CMAKE_BINARY_DIR}/bramble-host")
set(BRAMBLE_HOST_C_COMPILER "" CACHE FILEPATH
    "Native host GCC used to build Bramble")
if(CMAKE_HOST_WIN32)
    set(BRAMBLE_EXECUTABLE "${BRAMBLE_BUILD_DIR}/bramble.exe")
    set(BRAMBLE_COMPAT_DIR "${CMAKE_BINARY_DIR}/bramble-compat")
    file(MAKE_DIRECTORY "${BRAMBLE_COMPAT_DIR}")
    if(NOT EXISTS "${BRAMBLE_COMPAT_DIR}/BaseTdefs.h")
        file(WRITE "${BRAMBLE_COMPAT_DIR}/BaseTdefs.h"
            "#include <stdint.h>\ntypedef intptr_t SSIZE_T;\n")
    endif()
    set(BRAMBLE_HOST_C_FLAGS "-I${BRAMBLE_COMPAT_DIR}")
else()
    set(BRAMBLE_EXECUTABLE "${BRAMBLE_BUILD_DIR}/bramble")
    set(BRAMBLE_HOST_C_FLAGS "")
endif()

set(BRAMBLE_HOST_CMAKE_ARGS
    -DCMAKE_BUILD_TYPE=Release
    -DENABLE_FUSE=OFF
    "-DCMAKE_C_FLAGS=${BRAMBLE_HOST_C_FLAGS}"
)
if(BRAMBLE_HOST_C_COMPILER)
    list(APPEND BRAMBLE_HOST_CMAKE_ARGS
        "-DCMAKE_C_COMPILER:FILEPATH=${BRAMBLE_HOST_C_COMPILER}")
endif()

ExternalProject_Add(bramble_host
    SOURCE_DIR "${BRAMBLE_SOURCE_DIR}"
    BINARY_DIR "${BRAMBLE_BUILD_DIR}"
    CMAKE_GENERATOR "${CMAKE_GENERATOR}"
    CMAKE_ARGS ${BRAMBLE_HOST_CMAKE_ARGS}
    BUILD_COMMAND ${CMAKE_COMMAND} --build <BINARY_DIR> --target bramble --parallel
    BUILD_ALWAYS TRUE
    UPDATE_DISCONNECTED TRUE
    INSTALL_COMMAND ""
    BUILD_BYPRODUCTS "${BRAMBLE_EXECUTABLE}"
    USES_TERMINAL_BUILD TRUE
)

add_custom_target(bramble_emulator DEPENDS bramble_host)

add_custom_target(run-emulator
    COMMAND "${BRAMBLE_EXECUTABLE}" "$<TARGET_FILE:kernel.elf>" -arch m33
    DEPENDS kernel.elf bramble_emulator
    USES_TERMINAL
    VERBATIM
)

add_custom_target(test-protocols
    COMMAND "${CMAKE_COMMAND}"
        "-DEMU=${BRAMBLE_EXECUTABLE}"
        "-DFIRMWARE=$<TARGET_FILE:protocol-test.elf>"
        -P "${CMAKE_SOURCE_DIR}/cmake/test_protocols.cmake"
    DEPENDS protocol-test.elf bramble_emulator
    USES_TERMINAL
    VERBATIM
)

