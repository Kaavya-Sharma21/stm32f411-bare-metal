#include <stdint.h>
#include <stm32f411xe.h>

#include "uart.h"

char key;

int main(void){
    uart_init();
    while(1){
        key = receive_data();
        transmit_data(key + 1);
    }
}