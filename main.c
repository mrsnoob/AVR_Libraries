#include <avr/io.h>
#include <util/delay.h>
#include "header/SPI.h"
#include "header/UART.h"


int main(void){
	DDRB = 0;
	DDRB |= (1<<DDB2)|(1<<DDB3)|(1<<DDB5);
	PORTB = 0x04;



	spi_init(DIV_128, MODE_0, 1, MSB);
	uart_init(DISABLE_Parity, 9600);
	uint8_t respuesta = 0;

	while(1){
		PORTB &=~ (1<<PB2);
		respuesta = spi_write(0x3C);
		PORTB |= (1<<PB2);
		
		//----------------------------
		PORTB &=~ (1<<PB2);
		respuesta = spi_write(0xF0);
		PORTB |= (1<<PB2);
		uart_transmit_byte(respuesta);

		_delay_ms(500);
	}
}