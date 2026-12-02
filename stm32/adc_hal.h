#ifndef ADC_HAL_H
#define ADC_HAL_H
#include "stm32f4xx_hal.h"
typedef struct {
    SPI_HandleTypeDef *spi;
    GPIO_TypeDef *cs_port;
    uint16_t cs_pin;
} adc_hal_context;
int adc_hal_transfer(void *ctx, uint8_t rx[2]);
#endif
