#include "stddef.h"
#include "stdint.h"

#define UART0 0x10000000

#define Reg(reg) ((volatile uint8_t *)(UART0 + reg))

#define ReadReg(reg) (*(Reg(reg)))
#define WriteReg(reg, value) (*(Reg(reg)) = (value))

#define THR 0
#define LSR 5
#define LSR_TX_IDLE (1 << 5)

void uart_putchar(char ch);
void uart_write(const char *str);
