#include "fmt.h"

char *fmt_u16(char *buf, uint16_t v, uint8_t width, char pad)
{
    char tmp[5];
    uint8_t n = 0;

    do {
        tmp[n++] = (char)('0' + v % 10);
        v /= 10;
    } while (v);

    while (width > n) {
        *buf++ = pad;
        width--;
    }
    while (n) *buf++ = tmp[--n];
    *buf = '\0';
    return buf;
}

char *fmt_volt(char *buf, uint16_t mv)
{
    uint16_t cv = (uint16_t)((mv + 5) / 10);     /* centivolt, lam tron */
    buf = fmt_u16(buf, cv / 100, 0, ' ');
    *buf++ = '.';
    return fmt_u16(buf, cv % 100, 2, '0');
}
