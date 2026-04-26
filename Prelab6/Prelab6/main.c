/*
 * Prelab6.c
 *
 * Created:  18/04/2026 18:57:37
 * Author: Sebastian Ruano
 * Description: Prelab, mandar caracter ida y vuelta
 */
/****************************************/
// Encabezado (Libraries)

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

/****************************************/
// Function prototypes

void initUART(void);
void writeChar(char caracter);
void showASCII(uint8_t value);

/****************************************/
// Main Function

int main(void)
{
	cli();

	// D6 y D7 como salida
	DDRD |= (1 << DDD6) | (1 << DDD7);
	PORTD &= ~((1 << PORTD6) | (1 << PORTD7));

	// D8 a D13 como salida
	DDRB = 0x3F;
	PORTB = 0x00;

	initUART();

	sei();

	_delay_ms(3000);

	// Enviar solo un carácter al iniciar
	writeChar('a');

	while (1)
	{
	}
}

/****************************************/
// NON-Interrupt subroutines

void initUART(void)
{
	// PD0 = RX entrada
	DDRD &= ~(1 << DDD0);

	// PD1 = TX salida
	DDRD |= (1 << DDD1);

	// USART asíncrono normal
	UCSR0A = 0x00;

	// Habilitar interrupción RX, receptor y transmisor
	UCSR0B = (1 << RXCIE0) | (1 << RXEN0) | (1 << TXEN0);

	// 8 bits, sin paridad, 1 stop bit
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

	// 9600 baud para 16 MHz
	UBRR0H = 0x00;
	UBRR0L = 103;
}

void writeChar(char caracter)
{
	while (!(UCSR0A & (1 << UDRE0)));
	UDR0 = caracter;
}

void showASCII(uint8_t value)
{
	// Bits 0 y 1 -> D6 y D7
	PORTD &= ~((1 << PORTD6) | (1 << PORTD7));
	PORTD |= ((value & 0x01) << PORTD6);
	PORTD |= (((value >> 1) & 0x01) << PORTD7);

	// Bits 2 a 7 -> D8 a D13
	PORTB = (value >> 2) & 0x3F;
}

/****************************************/
// Interrupt routines

ISR(USART_RX_vect)
{
	uint8_t bufferRX;

	bufferRX = UDR0;

	// Mostrar el carácter recibido en los LEDs
	showASCII(bufferRX);
}