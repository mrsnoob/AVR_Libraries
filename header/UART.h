#ifndef UART_H
#define UART_H
#include <avr/io.h>
#include <stdint.h>


#ifndef F_CPU
	#define F_CPU 16000000UL
	#warning "No F_CPU define, so it will be set to 16000000"
#endif

#define ODD_Parity 0
#define EVEN_Parity 1
#define DISABLE_Parity 2

void uart_init(uint8_t parity, uint32_t baudrate0);
void uart_transmit_byte(uint8_t byte);
void uart_transmit(char *data);
//void rx_enable(uint8_t status);
void tx_enable(uint8_t status);


#endif