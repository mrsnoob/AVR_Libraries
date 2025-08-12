#include "../header/UART.h"


void tx_enable(uint8_t status){
	if (status)	UCSR0B |= (1<<TXEN0); // Habilitar modulo UART para transmisión
	else UCSR0B &=~(1<<TXEN0); //Desactiva el modulo UART para transmisión

}


void uart_init(uint8_t parity, uint32_t baudrate){
	/* Función para inicializar el modulo de transmisión y recepción
	*
	*
	*/
	// Modo asincrono
	UCSR0C &=~ ((1<<UMSEL01) | (1<<UMSEL00));

	// Selección de la paridad
	if(parity == ODD_Parity) UCSR0C |= (1<<UPM01) | (1<<UPM00);
	else if(parity == EVEN_Parity){
		UCSR0C |= (1<<UPM01);
		UCSR0C &=~ (1<<UPM00);
	}
	else UCSR0C &=~ ((1<<UPM01)|(1<<UPM00));

	// Configuración de stop bits
	UCSR0C &=~ (1<<USBS0);

	// Tamaño de la cadena de datos (8 bits)
	UCSR0C |= (1<<UCSZ01) | (1<<UCSZ00);
	UCSR0B &=~ (1<<UCSZ02);

	// Selección de doble velocidad
	UCSR0A |= (1<<U2X0);
	
	UBRR0 = (F_CPU/(8*baudrate))-1;

	tx_enable(1); //Habilitamos el modulo
}

void uart_transmit_byte(uint8_t byte){
	// Espera hasta que el buffer de transmisión este vacio
	while(!(UCSR0A & (1<<UDRE0)));
	UDR0 = byte;
}

void uart_transmit(char *data){
	uint8_t i = 0;
	while(data[i] != '\0'){
		uart_transmit_byte(data[i]);
		i++;
	}
}