#ifndef ADC_H
#define ADC_H
#include <stdint.h>
typedef int (*adc_transfer)(void *ctx, uint8_t rx[2]);
typedef struct { adc_transfer transfer; void *ctx; float vref; } adc_t;
int adc_read(const adc_t *dev, uint16_t *code, float *volts);
#endif
