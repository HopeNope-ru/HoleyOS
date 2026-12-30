add_custom_target(debug
    COMMAND ${qemu_executable}
        -machine virt
        -m 128M
        -smp 1
        -nographic
        -bios default
        -kernel $<TARGET_FILE:kernel>
        -S
        -gdb tcp::1234
    DEPENDS kernel
    USES_TERMINAL
)

add_custom_target(run
    COMMAND ${qemu_executable}
        -machine virt
        -m 128M
        -smp 1
        -nographic
        -bios default
        -kernel $<TARGET_FILE:kernel>
    DEPENDS kernel
    USES_TERMINAL
)
