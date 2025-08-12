#ifndef SPI_H
#define SPI_H

#include <avr/io.h>
#include <stdint.h>


#define MODE_0 0
#define MODE_1 1
#define MODE_2 2
#define MODE_3 3

#define DIV_2   0
#define DIV_4   1
#define DIV_8   2
#define DIV_16  3
#define DIV_32  4
#define DIV_64  5
#define DIV_128 6

#define LSB 1
#define MSB 0

void spi_enable(uint8_t);
void spi_init(uint8_t div,uint8_t mode, uint8_t master, uint8_t dord);
uint8_t spi_write(uint8_t data);
uint8_t spi_read(uint8_t data);
#endif








