#include <stdint.h>
#include <stm32f411xe.h>

#include "SPI.h"

#define SPI1EN (1 << 12)
#define GPIOAEN (1 << 0)
#define SPI1_SPE (1 << 6)
#define SPI1_DFF (1 << 11)
#define SPI1_SSM (1 << 9)
#define SPI1_SSI (1 << 8)
#define SPI1_MSTR (1 << 2)
#define SPI1_CPOL (1 << 1)
#define SPI1_CPHA (1 << 0)
#define SPI1_TXE (1 << 1)
#define SPI1_RXNE (1 << 0)

#define SPI1_NSS 4
#define SPI1_SCK 5
#define SPI1_MISO 6
#define SPI1_MOSI 7


void spi_init(void){
    //Enable clock
    RCC -> APB2ENR |= SPI1EN;
    RCC -> AHB1ENR |= GPIOAEN;

    //GPIO Setup
    GPIOA -> MODER &= ~((3 << (2*SPI1_NSS))
                       |(3 << (2*SPI1_SCK))
                       |(3 << (2*SPI1_MISO))
                       |(3 << (2*(SPI1_MOSI)))
                       );
    GPIOA -> MODER |= ((1 << (2*SPI1_NSS))
                      |(2 << (2*SPI1_SCK))
                      |(2 << (2*SPI1_MISO))
                      |(2 << (2*(SPI1_MOSI)))
                      );
    GPIOA -> AFR[0] &= ~((0xf << 20)
                        |(0xf << 24)
                        |(0xf << 28)
                        );
    GPIOA -> AFR[0] |= ((5 << 20)
                      |(5 << 24)
                      |(5 << 28)
                      );
    GPIOA -> ODR |= (1 << SPI1_NSS);

    //SPI Setup
    SPI1 -> CR1 &= ~SPI1_DFF;
    SPI1 -> CR1 |= SPI1_SSM;
    SPI1 -> CR1 |= SPI1_SSI;
    SPI1 -> CR1 &= ~(7 << 3);
    SPI1 -> CR1 |= (3 << 3);
    SPI1 -> CR1 |= SPI1_MSTR;
    SPI1 -> CR1 &= ~SPI1_CPHA;
    SPI1 -> CR1 &= ~SPI1_CPOL;
    SPI1 -> CR1 |= SPI1_SPE;

}

uint8_t spi_transmit(uint8_t data){
    while(!(SPI1 -> SR & SPI1_TXE));
    SPI1 -> DR = data;
    while(!(SPI1 -> SR & SPI1_RXNE));
    return SPI1 -> DR;
}

