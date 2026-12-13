#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include "line_follower.h"

#include <util/delay.h>

int main(void)
{
    line_follower_init();

    for (;;) {
        line_follower_step();
        _delay_ms(10);
    }
}
