#include "uart.h"

void uart_putchar(char ch)
{
	while ((ReadReg(LSR) & LSR_TX_IDLE) == 0)
		;

	WriteReg(THR, ch);
}

void uart_write(const char *str)
{
	if (str == NULL)
		return;

	for (size_t i = 0; str[i] != '\0'; i++) {
		uart_putchar(str[i]);
	}
}
