/*
 * Lab6.c
 *
 * Created: 20/04/2026 17:02:03
 * Author: Sebastian Ruano 
 * Description: Laboratorio 6, cadena de caracteres puerto UART
 */
/****************************************/
// Encabezado (Libraries)
#include <avr/io.h>
#include "UART.h"
/****************************************/
// Function prototypes

/****************************************/
// Main Function
int main(void)
{
	initUART();

	cadena("Aprendiendo UART");
	writeChar('\r');
	writeChar('\n');

	while (1)
	{
	}
}
/****************************************/
// NON-Interrupt subroutines

/****************************************/
// Interrupt routines
