set(CMAKE_HOST_SYSTEM "Linux-7.3.7-2-cachyos")
set(CMAKE_HOST_SYSTEM_NAME "Linux")
set(CMAKE_HOST_SYSTEM_VERSION "7.3.7-2-cachyos")
set(CMAKE_HOST_SYSTEM_PROCESSOR "x86_64")

set(_CMAKE_INPUT_TOOLCHAIN_FILE [==[cmake/arm-none-eabi.cmake]==])
set(_CMAKE_SYSTEM_TOOLCHAIN_FILE "/home/marlo3110/coding/mfep_software_suite/rp2350b_kernel/cmake/arm-none-eabi.cmake")
include("${_CMAKE_SYSTEM_TOOLCHAIN_FILE}")

set(CMAKE_SYSTEM "Generic")
set(CMAKE_SYSTEM_NAME "Generic")
set(CMAKE_SYSTEM_VERSION "")
set(CMAKE_SYSTEM_PROCESSOR "arm")

set(CMAKE_CROSSCOMPILING "TRUE")

set(CMAKE_SYSTEM_LOADED 1)
