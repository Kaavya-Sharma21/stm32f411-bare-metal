#include <stdint.h>
#include <stm32f411xe.h>
#include "SPI.h"

#define SPI1_BSY (1 << 7)

int main(void){
    spi_init();

    while(1){
        GPIOA -> ODR &= ~(1 << SPI1_NSS);
        spi_transmit(0x8F);
        uint8_t data_received = spi_transmit(0x00);
        while(SPI1 -> SR & SPI1_BSY);
        GPIOA -> ODR |= (1 << SPI1_NSS);
    }
}
