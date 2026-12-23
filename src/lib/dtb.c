#include "dtb.h"
#include "printk.h"
#include "riscv/defs.h"

static void big2little_endian_32(uint8_t *address)
{
	for (size_t i = 0, j = sizeof(uint32_t) - 1; i < j; i++, j--) {
		uint8_t tmp = address[i];
		address[i] = address[j];
		address[j] = tmp;
	}
}

fdt_header extract_header(uintptr_t ph_address)
{
	fdt_header header;

	uint32_t *address = (uint32_t *)ph_address;
	uint32_t *ptr_header = (uint32_t *)&header;

	size_t c_fields = sizeof(fdt_header) / sizeof(uint32_t);

	for (size_t i = 0; i < c_fields; i++) {
		big2little_endian_32((uint8_t *)&address[i]);
		ptr_header[i] = address[i];
	}

	return header;
}
