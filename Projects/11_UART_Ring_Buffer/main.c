#include <stdint.h>
#include <stm32f411xe.h>

#include "uart.h"

int main(void){
    uart_init();
    while(1){
        char c = buffer_read();
        if(c != '\0'){
            transmit_data(c);
        }
    }
}
