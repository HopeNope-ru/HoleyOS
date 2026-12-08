#define PAGE_SIZE 0x1000
#define ENTRY_ADDRESS 0x80200000

ENTRY(_entry)

SECTIONS 
{
    . = ENTRY_ADDRESS;
    .text ALIGN(PAGE_SIZE) : 
    {
        *(.text .text.*)
        *(.rodata .rodata.*)
        *(.srodata .srodata.*)
    }

    .data ALIGN(PAGE_SIZE) :
    {
        *(.data .data.*)
        *(.sdata .sdata.*)
    }

    .bss ALIGN(PAGE_SIZE) :
    {
        *(.bss .bss.*)
        *(.sbss .sbss.*)
    }
}
