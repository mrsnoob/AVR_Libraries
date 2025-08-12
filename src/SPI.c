#include "../header/SPI.h"
#include <util/delay.h>


void spi_enable(uint8_t enable){
	if (enable){
		SPCR |= (1<<SPE);
	}
}


void spi_init(uint8_t div ,uint8_t mode, uint8_t master, uint8_t dord){

	// Selección del divisor (velocidad o frecuencia)
	switch(div){
		case DIV_2:
			SPSR |= (1<<SPI2X);
			SPCR &=~ ((1<<SPR1)|(1<<SPR0));
			break;
		case DIV_4:
			SPSR &=~ (1<<SPI2X);
			SPCR &=~ ((1<<SPR1)|(1<<SPR0));
			break;
		case DIV_8:
			SPSR |= (1<<SPI2X);
			SPCR |= (1<<SPR0);
			SPCR &=~ (1<<SPR1);
			break;
		case DIV_16:
			SPSR &=~ (1<<SPI2X);
			SPCR |= (1<<SPR0);
			SPCR &=~ (1<<SPR1);
			break;
		case DIV_32:
			SPSR |= (1<<SPI2X);
			SPCR &=~ (1<<SPR0);
			SPCR |= (1<<SPR1);
			break;
		case DIV_64:
			SPSR |= (1<<SPI2X);
			SPCR |= (1<<SPR1) | (1<<SPR0);
			break;
		case DIV_128:
			SPSR &=~ (1<<SPI2X);
			SPCR |= (1<<SPR1) | (1<<SPR0);
			break;
	}

	//*************************************
	// Selección del modo
	/* 
	 * 
	 * 
	 * 
	 * 
	 * 
	 * 
	 * 
	 */

	switch (mode){
		case MODE_0:
			SPCR &=~ ((1<<CPOL)|(1<<CPHA));
			break;
		case MODE_1:
			SPCR |= (1<<CPHA);
			SPCR &=~ (1<<CPOL);
			break;
		case MODE_2:
			SPCR |= (1<<CPOL);
			SPCR &=~ (1<<CPHA);
			break;
		case MODE_3:
			SPCR |= (1<<CPOL);
			SPCR |= (1<<CPHA);
			break;
	}

	// Configurar como maestro o esclavo
	if (master) SPCR |= (1<<MSTR); // Configurar como maestro
	else SPCR &=~ (1<<MSTR);		// Configurar como esclavo

	// Orden de los bits
	if (dord) SPCR |= (1<<DORD); // LSB primero 
	else SPCR &=~ (1<<DORD);	// MSB primero

	spi_enable(1); //Habilitar SPI
}


uint8_t spi_write(uint8_t data){
	/* Función para el envio de datos a través de SPI
	 *
	 *
	 *
	 */
	SPDR = data;
	while(!(SPSR & (1<<SPIF)));
	_delay_ms(1);
	return SPDR;
}