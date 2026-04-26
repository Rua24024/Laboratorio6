#ifndef UART_H_
#define UART_H_

#include <avr/io.h>

void initUART(void);
void writeChar(char caracter);
void cadena(char txt[]);
char readChar(void);

#endif