#include "adc.h"
#include <stddef.h>
int adc_read(const adc_t *dev, uint16_t *code, float *volts) {
    uint8_t rx[2];
    if (!dev || !dev->transfer || !code || !volts || !(dev->vref > 0)) return -1;
    if (dev->transfer(dev->ctx, rx) != 0) return -2;
    uint16_t word = ((uint16_t)rx[0] << 8) | rx[1];
    if (word & 0xF000u) return -3;
    *code = word & 0x0FFFu;
    *volts = (*code) * dev->vref / 4096.0f;
    return 0;
}
