list(APPEND CMAKE_MESSAGE_CONTEXT ${arch}) # when enabled by the cmake --log-context
message(STATUS "proccessed ${arch}...")

set(qemu_executable "qemu-system-riscv64" PARENT_SCOPE)

add_library(arch_config INTERFACE)

target_compile_options(arch_config INTERFACE
    -march=rv64gc
    -mabi=lp64
    -mcmodel=medany
)

target_link_options(arch_config INTERFACE
    -march=rv64gc
    -mabi=lp64
    -mcmodel=medany
)

target_link_libraries(kernel PRIVATE arch_config)

target_link_options(kernel PRIVATE
    -nostdlib
    -Wl,--no-relax
    -T ${CMAKE_SOURCE_DIR}/linker.ld
)

target_sources(kernel PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/boot.S
    ${CMAKE_CURRENT_SOURCE_DIR}/entry.c
    ${CMAKE_CURRENT_SOURCE_DIR}/printk.c
)

list(POP_BACK CMAKE_MESSAGE_CONTEXT)
