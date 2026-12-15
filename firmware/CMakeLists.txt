cmake_minimum_required(VERSION 3.16)
project(test_dummy_soc C)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_C_COMPILER riscv64-unknown-elf-gcc)

set(CMAKE_C_FLAGS "-march=rv32im -mabi=ilp32 -O2 -ffreestanding -nostdlib")
set(CMAKE_EXE_LINKER_FLAGS "-T${CMAKE_CURRENT_SOURCE_DIR}/link.ld -nostdlib")

add_executable(test.elf test.c)
