#define PAGE_SIZE 0x1000
#define ENTRY_ADDRESS 0x80200000
#define X_FLAGS__PHDRS 1
#define W_FLAGS__PHDRS (1 << 1)
#define R_FLAGS__PHDRS (1 << 2)

#define TEXT_FLAGS (X_FLAGS__PHDRS | R_FLAGS__PHDRS)
#define DATA_FLAGS (W_FLAGS__PHDRS | R_FLAGS__PHDRS)

ENTRY(_entry)

PHDRS
{
        text PT_LOAD FLAGS(TEXT_FLAGS);
        data PT_LOAD FLAGS(DATA_FLAGS);
        rodata PT_LOAD FLAGS(R_FLAGS__PHDRS);
}

SECTIONS 
{
    . = ENTRY_ADDRESS;
    .text ALIGN(PAGE_SIZE) : 
    {
        *(.text .text.*)
    } :text

    .rodata ALIGN(PAGE_SIZE) :
    {
        *(.rodata .rodata.*)
        *(.srodata .srodata.*)
    } :rodata

    .data ALIGN(PAGE_SIZE) :
    {
        *(.data .data.*)
        *(.sdata .sdata.*)
    } :data

    .bss ALIGN(PAGE_SIZE) :
    {
        *(.bss .bss.*)
        *(.sbss .sbss.*)
    } :data
}
