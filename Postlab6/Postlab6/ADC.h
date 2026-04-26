#ifndef ADC_H_
#define ADC_H_

#include <avr/io.h>
#include <stdint.h>

void initADC(void);
uint16_t readADC(uint8_t channel);

#endif