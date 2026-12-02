#include "adc_hal.h"
int adc_hal_transfer(void *ctx, uint8_t rx[2]) {
    adc_hal_context *bus = ctx;
    uint8_t tx[2] = {0,0};
    HAL_GPIO_WritePin(bus->cs_port,bus->cs_pin,GPIO_PIN_RESET);
    HAL_StatusTypeDef status = HAL_SPI_TransmitReceive(bus->spi,tx,rx,2,100);
    HAL_GPIO_WritePin(bus->cs_port,bus->cs_pin,GPIO_PIN_SET);
    return status == HAL_OK ? 0 : -1;
}
