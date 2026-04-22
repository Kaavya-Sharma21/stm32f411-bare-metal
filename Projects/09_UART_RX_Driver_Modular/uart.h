#ifndef UART_H_
#define UART_H_

#include <stdint.h>
#include <stm32f411xe.h>

void uart_init(void);
void transmit_data(int data);
char receive_data(void);

#endif /* C1FA686C_BBA8_491D_A9F8_330AA2EDC2C9 */
