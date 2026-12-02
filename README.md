# STM32 SPI ADC Driver

A modular C driver for a 12-bit SPI ADC model, with an STM32F4 HAL transport adapter.

## Architecture
Application → ADC driver → SPI callback → mock transport or STM32 HAL.

The model uses a 16-bit MSB-first frame with four leading zero bits and 12 data bits. It is a generic protocol model, not a specific commercial ADC.

## Host tests
```sh
gcc -std=c11 -Wall -Wextra -Werror adc.c test_adc.c -lm -o test_adc
./test_adc
```
The test suite covers all 4096 ADC codes, invalid frames, transport failure and invalid arguments. Expected output: All ADC tests passed.

## STM32CubeIDE integration
Create an STM32F401RE project. Configure SPI1 as master, full duplex, 8-bit, MSB first, software NSS, mode 0, and a conservative clock. Configure a GPIO output for CS, initially high. Copy adc.c and stm32/adc_hal.c to Core/Src and the corresponding headers to Core/Inc. After peripheral initialization, use:
```c
adc_hal_context bus = {&hspi1, GPIOB, GPIO_PIN_0};
adc_t dev = {adc_hal_transfer, &bus, 3.3f};
uint16_t code;
float volts;
int status = adc_read(&dev, &code, &volts);
```
Adjust CS port/pin to match your configuration. Select the actual ADC protocol and timing from its datasheet before physical integration.

## Conversion
LSB = Vref / 4096. Estimated voltage = code × LSB (ideal bin lower edge). At 3.3 V, code 2048 represents 1.65 V.

## Validation scope
Host mock test suite and HAL integration example. Target firmware build and physical timing verification are separate steps.

## Host unit test results

Executed using OnlineGDB C compiler on 2 December 2026.

```text
All ADC tests passed
Program finished with exit code 0
```

The test suite exercises all 4096 ADC codes and voltage conversions, malformed frames, mock transport failure, a null device argument and zero reference voltage. The reported execution completed successfully. STM32 target compilation remains a separate validation step.
