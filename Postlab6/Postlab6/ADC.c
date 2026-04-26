#include "ADC.h"

void initADC(void)
{
	ADMUX = 0;
	ADMUX |= (1 << REFS0);   // AVcc como referencia

	ADCSRA = 0;
	ADCSRA |= (1 << ADEN);   // habilitar ADC
	ADCSRA |= (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // prescaler 128
}

uint16_t readADC(uint8_t channel)
{
	ADMUX &= 0xF0;
	ADMUX |= (channel & 0x0F);

	ADCSRA |= (1 << ADSC);

	while (ADCSRA & (1 << ADSC));

	return ADC;
}