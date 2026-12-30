cmake_minimum_required(VERSION 3.20)

project(HoleyOS LANGUAGES C ASM)

set(CMAKE_C_FLAGS "-Wall -Wextra")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

list(APPEND CMAKE_MESSAGE_CONTEXT "root") # when enabled by the cmake --log-context

set(CACHE{arch} TYPE STRING VALUE "")

# ---- checker variables
# Add here user variables for cmake
message(CHECK_START "Checking variables")
list(APPEND CMAKE_MESSAGE_INDENT "  ")
set(missing_variables)

message(CHECK_START "Variable arch")
if(DEFINED arch)
    message(CHECK_PASS "found")
else()
    message(CHECK_FAIL "not found")
    list(APPEND missing_variables "arch")
endif()

list(POP_BACK CMAKE_MESSAGE_INDENT "  ")

if(missing_variables)
    message(CHECK_FAIL "missing variables: ${missing_variables}")
    list(TRANSFORM missing_variables PREPEND "-D")
    message(FATAL_ERROR "define variables in cmake: ${missing_variables}")
else()
    message(CHECK_PASS "all variables found")
endif()

unset(missing_variables)
# ----

add_executable(kernel)

target_compile_options(kernel PRIVATE
    -mno-relax
    -ffreestanding
    $<$<CONFIG:Debug>:-O0>
)

target_link_options(kernel PRIVATE
    -nostdlib
    -Wl,--no-relax
)

set_target_properties(kernel PROPERTIES
    OUTPUT_NAME "kernel"
    SUFFIX ".elf"
)


set(include ${CMAKE_SOURCE_DIR}/src/include)

target_include_directories(kernel PRIVATE
    # ${CMAKE_SOURCE_DIR}/src/include
    ${include}
)

add_subdirectory("${CMAKE_SOURCE_DIR}/src/arch/${arch}")
add_subdirectory("${CMAKE_SOURCE_DIR}/src/drivers")
add_subdirectory("${CMAKE_SOURCE_DIR}/src/lib")

message(CHECK_START "QEMU command")
if(NOT qemu_executable)
    message(CHECK_FAIL "not found qemu_executable")
    message(FATAL_ERROR 
    "define variable in src/${arch}/CMakeLists.txt qemu_executable:\n"
    "  set(qemu_executable \"qemu-command-exec\" PARENT_SCOPE)"
    )
else()
    message(CHECK_PASS "found qemu_executable")
endif()

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/${arch}/command-runner-build.cmake")
