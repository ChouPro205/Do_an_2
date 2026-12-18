#include "adc.h"

#if F_CPU <= 1600000UL
#define ADC_PS ((1 << ADPS1) | (1 << ADPS0))                 /* /8  : 1 MHz -> 125 kHz */
#elif F_CPU <= 6400000UL
#define ADC_PS ((1 << ADPS2) | (1 << ADPS0))                 /* /32 */
#elif F_CPU <= 12800000UL
#define ADC_PS ((1 << ADPS2) | (1 << ADPS1))                 /* /64 : 8 MHz -> 125 kHz */
#else
#define ADC_PS ((1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0))  /* /128 */
#endif

void adc_init(void)
{
    ADMUX  = (1 << REFS0);               /* AVCC, can phai, kenh 0 */
    ADCSRA = (1 << ADEN) | ADC_PS;
    (void)adc_read(0);                   /* lan doc dau tien sau khi bat ADC bo di */
}

uint16_t adc_read(uint8_t ch)
{
    ADMUX = (uint8_t)((ADMUX & 0xE0) | (ch & 0x07));
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    return ADCW;
}

uint16_t adc_read_avg(uint8_t ch, uint8_t n)
{
    uint32_t sum = 0;
    if (n == 0) n = 1;
    for (uint8_t i = 0; i < n; i++) sum += adc_read(ch);
    return (uint16_t)(sum / n);
}

uint16_t adc_to_mv(uint16_t raw)
{
    return (uint16_t)((uint32_t)raw * 5000UL / 1024UL);
}
