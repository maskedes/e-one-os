set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# Override with -DCMAKE_C_COMPILER=... if your cross-compiler has another name.
if(NOT DEFINED CMAKE_C_COMPILER)
    find_program(EONE_C_COMPILER NAMES x86_64-elf-gcc x86_64-linux-gnu-gcc REQUIRED)
    set(CMAKE_C_COMPILER "${EONE_C_COMPILER}" CACHE FILEPATH "E-ONE OS C compiler")
endif()

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
