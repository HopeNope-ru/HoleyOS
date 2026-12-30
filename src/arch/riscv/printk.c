#include "uart.h"
#include "riscv/defs.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

static const char *digits = "0123456789abcdef";

static void uputchar(uint8_t ch)
{
	uart_putchar((char)ch);
}

static void printint(long long number, int base, int sign)
{
	char buff[20];
	uint64_t x;

	if (sign && (sign = number < 0))
		x = -number; // - на - дает плюс:)
	else
		x = number;

	int i = 0;
	do {
		buff[i++] = digits[x % base];
	} while (x /= base);

	if (sign)
		buff[i++] = '-';

	while (i > 0)
		uputchar(buff[--i]);
}

static void printhex(uint64_t x)
{
	uputchar('0');
	uputchar('x');
	printint(x, 16, 0);
}

static void printptr(uintptr_t x)
{
	size_t i;
	uputchar('0');
	uputchar('x');
	for (i = 0; i < (sizeof(uint64_t) * 2); i++, x <<= 4)
		uputchar(digits[x >> (sizeof(uint64_t) * 8 - 4)]);
}

void printk(const char *fmt, ...)
{
	if (fmt == NULL)
		return;

	va_list ap;
	va_start(ap, fmt);

	uint8_t ch;
	for (size_t i = 0; (ch = fmt[i] & 0xFF) != 0; i++) {
		if (ch != '%') {
			uputchar(ch);
			continue;
		}
		i++;
		uint8_t ch_0 = fmt[i + 0] & 0xFF;
		uint8_t ch_1 = 0;
		if (ch_0)
			ch_1 = fmt[i + 1] & 0xFF;

		if (ch_0 == 'd')
			printint(va_arg(ap, int), 10, 1);
		else if (ch_0 == 's')
			printk(va_arg(ap, char *));
		else if (ch_0 == 'u' && ch_1 == 'l')
			printint(va_arg(ap, uint64_t), 10, 0);
		else if (ch_0 == 'l')
			printint(va_arg(ap, int64_t), 10, 1);
		else if (ch_0 == 'u')
			printint(va_arg(ap, uint32_t), 10, 0);
		else if (ch_0 == 'p')
			printptr((uintptr_t)va_arg(ap, void *));
		else if (ch_0 == 'l' && ch_1 == 'x')
			printint(va_arg(ap, uint64_t), 16, 0);
		else if (ch_0 == 'x')
			printhex(va_arg(ap, uint64_t));
		else if (ch_0 == '%')
			uputchar(ch_0);
		else if (ch_0 == 0)
			break;
		else {
			uart_write("not supported symbol: ");
			uputchar(ch_0);
			uputchar('\n');
		}
	}
	va_end(ap);
}

void panic(const char *str)
{
	printk("Kernel panic: %s", str);
	while (1)
		;
}
