#include <stdint.h>
#include <stm32f411xe.h>

#include "uart.h"

int main(void){
    uart_init();
    while(1){
        transmit_data('F');
    }
}
