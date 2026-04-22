#ifndef UART_H_
#define UART_H_

#include <stdint.h>
#include <stm32f411xe.h>

#define BufferSize 64

void uart_init(void);
void transmit_data(int data);
void buffer_write(char data);
extern volatile char buffer[BufferSize];
extern volatile uint8_t head;
extern volatile uint8_t tail;
char buffer_read(void);

#endif /* C1FA686C_BBA8_491D_A9F8_330AA2EDC2C9 */