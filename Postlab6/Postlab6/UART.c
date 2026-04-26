#include "UART.h"

void initUART(void)
{
	// PD0 = RX entrada
	DDRD &= ~(1 << DDD0);

	// PD1 = TX salida
	DDRD |= (1 << DDD1);

	// USART asíncrono normal
	UCSR0A = 0x00;

	// Habilitar RX y TX
	UCSR0B = (1 << RXEN0) | (1 << TXEN0);

	// 8 bits, sin paridad, 1 stop bit
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

	// Baud rate = 9600 para 16 MHz
	UBRR0H = 0x00;
	UBRR0L = 103;
}

void writeChar(char caracter)
{
	while (!(UCSR0A & (1 << UDRE0)));
	UDR0 = caracter;
}

void cadena(char txt[])
{
	uint8_t i = 0;

	while (txt[i] != '\0')
	{
		writeChar(txt[i]);
		i++;
	}
}

char readChar(void)
{
	while (!(UCSR0A & (1 << RXC0)));
	return UDR0;
}