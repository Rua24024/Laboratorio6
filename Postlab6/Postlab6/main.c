/*
 * Postlab6.c
 *
 * Created: 26/04/2026 13:26:35
 * Author: Sebastian Ruano
 * Description: Menu en la hiperterminal 
 */
/****************************************/
// Encabezado (Libraries)

#include <avr/io.h>
#include <stdint.h>
#include "UART.h"
#include "ADC.h"

/****************************************/
// Function prototypes

void enviarNumero(uint16_t valor);
void mostrarMenu(void);
void showASCII(uint8_t value);

/****************************************/
// Main Function

int main(void)
{
	char opcion;
	char asciiRecibido;
	uint16_t potValue;

	// D6 y D7 como salida
	DDRD |= (1 << DDD6) | (1 << DDD7);
	PORTD &= ~((1 << PORTD6) | (1 << PORTD7));

	// D8 a D13 como salida
	DDRB = 0x3F;
	PORTB = 0x00;

	initUART();
	initADC();

	while (1)
	{
		mostrarMenu();

		opcion = readChar();
		writeChar(opcion);
		writeChar('\r');
		writeChar('\n');

		if (opcion == '1')
		{
			potValue = readADC(0);   // A0
			cadena("Valor del potenciometro: ");
			enviarNumero(potValue);
			writeChar('\r');
			writeChar('\n');
		}
		else if (opcion == '2')
		{
			cadena("Ingrese un caracter ASCII: ");
			asciiRecibido = readChar();
			writeChar(asciiRecibido);
			writeChar('\r');
			writeChar('\n');

			cadena("Caracter enviado: ");
			writeChar(asciiRecibido);
			writeChar('\r');
			writeChar('\n');

			// Mostrar el ASCII en los LEDs D6-D13
			showASCII(asciiRecibido);
		}
		else
		{
			cadena("Opcion invalida");
			writeChar('\r');
			writeChar('\n');
		}

		writeChar('\r');
		writeChar('\n');
	}
}

/****************************************/
// NON-Interrupt subroutines

void mostrarMenu(void)
{
	cadena("Menu UART");
	writeChar('\r');
	writeChar('\n');

	cadena("1. Leer Potenciometro");
	writeChar('\r');
	writeChar('\n');

	cadena("2. Enviar ASCII");
	writeChar('\r');
	writeChar('\n');

	cadena("Seleccione una opcion: ");
}

void enviarNumero(uint16_t valor)
{
	char buffer[6];
	uint8_t i = 0;
	uint8_t j;
	char temp;

	if (valor == 0)
	{
		writeChar('0');
		return;
	}

	while (valor > 0)
	{
		buffer[i] = (valor % 10) + '0';
		valor = valor / 10;
		i++;
	}

	for (j = 0; j < i / 2; j++)
	{
		temp = buffer[j];
		buffer[j] = buffer[i - 1 - j];
		buffer[i - 1 - j] = temp;
	}

	buffer[i] = '\0';
	cadena(buffer);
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