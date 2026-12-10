cmake_minimum_required(VERSION 3.20)

project(EOneOS VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

add_executable(e-one-kernel.elf
    kernel/entry.c
)

target_include_directories(e-one-kernel.elf PRIVATE include)

target_compile_options(e-one-kernel.elf PRIVATE
    -O2
    -Wall
    -Wextra
    -Werror
    -ffreestanding
    -fno-stack-protector
    -fno-pic
    -fno-pie
    -m64
    -mno-red-zone
    -mcmodel=kernel
)

target_link_options(e-one-kernel.elf PRIVATE
    -nostdlib
    -no-pie
    -Wl,-z,max-page-size=0x1000
    -Wl,-T,${CMAKE_SOURCE_DIR}/linker/kernel.ld
)

set_target_properties(e-one-kernel.elf PROPERTIES
    OUTPUT_NAME "e-one-kernel"
    SUFFIX ".elf"
    LINK_DEPENDS "${CMAKE_SOURCE_DIR}/linker/kernel.ld"
)

add_custom_target(kernel DEPENDS e-one-kernel.elf)
