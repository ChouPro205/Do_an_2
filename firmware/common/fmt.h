/*
 * fmt.h - doi so sang chuoi (thay printf de tiet kiem flash/RAM)
 */
#ifndef FMT_H
#define FMT_H

#include <stdint.h>

/* Ghi v ra buf, can phai trong 'width' ky tu (width = 0: khong dem).
 * buf can it nhat max(width, 5) + 1 byte. Tra ve con tro toi ky tu '\0'. */
char *fmt_u16(char *buf, uint16_t v, uint8_t width, char pad);

/* mV -> "x.yy" (vd 2504 -> "2.50"). buf >= 6 byte. */
char *fmt_volt(char *buf, uint16_t mv);

#endif
