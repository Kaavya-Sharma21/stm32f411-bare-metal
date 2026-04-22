#ifndef SPI_H_
#define SPI_H_

#include <stdint.h>

#define SPI1_NSS 4

void spi_init(void);
uint8_t spi_transmit(uint8_t data);

#endif /* B8C657C7_74F0_40BD_9C44_A8B8352B36C5 */
