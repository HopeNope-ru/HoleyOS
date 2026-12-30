#include "common.h"

void big2little_endian_32(uint8_t *address)
{
	for (size_t i = 0, j = sizeof(uint32_t) - 1; i < j; i++, j--) {
		uint8_t tmp = address[i];
		address[i] = address[j];
		address[j] = tmp;
	}
}
