#include "uart.h"
#include "defs.h"

void kmain(void)
{
	int adr = 123;
	printk("hello digits %d\n", 123);
	printk("negative digits %d\n", -123);
	printk("ptr: %p\n", &adr);
	printk("string: %s\n", "hello world");
}
