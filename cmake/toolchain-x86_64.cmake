set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# Prefer a native x86-64 GCC toolchain. The kernel is freestanding, so a
# cross-compiler is not required for this initial x86-64 build.
if(NOT DEFINED CMAKE_C_COMPILER)
    find_program(EONE_C_COMPILER NAMES x86_64-elf-gcc gcc REQUIRED)
    set(CMAKE_C_COMPILER "${EONE_C_COMPILER}" CACHE FILEPATH "E-ONE OS C compiler")
endif()

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
