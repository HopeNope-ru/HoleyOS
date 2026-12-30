#include "uart.h"
#include "printk.h"
#include "dtb.h"
#include "riscv/defs.h"

void kmain(void)
{
	int adr = 123;
	uint64_t hex = 2279604224;
	printk("hex: %d\n", hex);
	printk("hex: %p\n", &hex);
	printk("hello digits %d\n", adr);
	printk("negative digits %d\n", -adr);
	printk("ptr: %p\n", &adr);
	printk("string: %s\n", "hello world");

	printk("boot stack start\t: %p\n", BOOT_STACK_DOWN);
	printk("boot stack top\t\t: %p\n", BOOT_STACK_TOP);

	printk("\n\n");

	uintptr_t dtb = 0x87e00000ULL;
	printk("dtb\t: %p\n", dtb);
	fdt_header header = extract_header(dtb);

	printk("magic: %x\n", (uint64_t)header.magic);
	printk("totalsize: %u\n", header.totalsize);
	printk("off_dt_strings: %u\n", header.off_dt_strings);
	printk("off_dt_struct: %u\n", header.off_dt_struct);
	printk("version: %u\n", header.version);
	printk("last_comp_version: %u\n", header.last_comp_version);
	printk("boot_cpuid_phys: %u\n", header.boot_cpuid_phys);
	printk("off_mem_rsvmap: %u\n", header.off_mem_rsvmap);
	printk("size_dt_strings: %u\n", header.size_dt_strings);
	printk("size_dt_struct: %u\n", header.size_dt_struct);
}
