.section .bss
.balign(16)
.global boot_stack
boot_stack:
    .skip 16*1024
    .global boot_stack_top 
boot_stack_top:

.section .text
.global _entry
_entry:
    la sp, boot_stack_top
    call kmain

_halt:
    j _halt
