#include "buttons.h"

static uint8_t stable;
static uint8_t last_raw;

uint8_t btn_raw(void)
{
    return (uint8_t)(~BTN_PIN & BTN_MASK);   /* nhan = muc 0 */
}

uint8_t btn_poll(void)
{
    uint8_t raw = btn_raw();
    uint8_t pressed = 0;

    if (raw == last_raw) {
        pressed = (uint8_t)(raw & ~stable);
        stable = raw;
    }
    last_raw = raw;
    return pressed;
}

uint8_t btn_state(void)
{
    return stable;
}
