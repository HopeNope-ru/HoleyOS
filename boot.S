.section .bss
.balign(16)
boot_stack:
    .skip 16*1024

boot_stack_top:

.section .text
.global _entry
_entry:
    la sp, boot_stack_top
    call kmain

_halt:
    j _halt
