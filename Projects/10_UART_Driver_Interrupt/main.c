#include <stdint.h>
#include <stm32f411xe.h>

#include "uart.h"

int main(void){
    uart_init();
    while(1){
        if(data_ready == 1){
            transmit_data(received_data+1);
            data_ready = 0 ;
        }
    }
}