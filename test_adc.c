#include "adc.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
typedef struct { uint16_t word; int fail; } mock_t;
static int mock_transfer(void *ctx, uint8_t rx[2]) {
    mock_t *m = ctx;
    if (m->fail) return -1;
    rx[0] = (uint8_t)(m->word >> 8);
    rx[1] = (uint8_t)m->word;
    return 0;
}
int main(void) {
    mock_t m = {0,0};
    adc_t d = {mock_transfer,&m,3.3f};
    uint16_t code; float volts;
    for (unsigned i=0;i<4096;i++) {
        m.word=(uint16_t)i;
        assert(adc_read(&d,&code,&volts)==0);
        assert(code==i);
        assert(fabsf(volts-i*3.3f/4096.0f)<1e-6f);
    }
    m.word=0xF123; assert(adc_read(&d,&code,&volts)==-3);
    m.fail=1; assert(adc_read(&d,&code,&volts)==-2);
    assert(adc_read(NULL,&code,&volts)==-1);
    d.vref=0; assert(adc_read(&d,&code,&volts)==-1);
    puts("All ADC tests passed");
    return 0;
}
