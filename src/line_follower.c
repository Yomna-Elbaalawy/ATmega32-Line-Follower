#include "line_follower.h"
#include "motor.h"

#include <avr/io.h>

#define SENSOR_LEFT   PA0
#define SENSOR_CENTER PA1
#define SENSOR_RIGHT  PA2
#define SENSOR_MASK   ((1U << SENSOR_LEFT) | (1U << SENSOR_CENTER) | \
                      (1U << SENSOR_RIGHT))

/* Speeds are 0..255 PWM duty values; tune for the chassis and battery. */
#define SPEED_CRUISE       165
#define SPEED_TURN_OUTER   190
#define SPEED_TURN_INNER    85
#define SPEED_TURN_HARD    175
#define SPEED_SEARCH       115

/* The sensor modules are assumed to output LOW over the dark line. */
static int8_t last_turn = 0; /* -1: left, +1: right, 0: not yet known */

static uint8_t read_line_pattern(void)
{
    const uint8_t pins = PINA;
    uint8_t pattern = 0;

    if ((pins & (1U << SENSOR_LEFT)) == 0) {
        pattern |= (1U << 0);
    }
    if ((pins & (1U << SENSOR_CENTER)) == 0) {
        pattern |= (1U << 1);
    }
    if ((pins & (1U << SENSOR_RIGHT)) == 0) {
        pattern |= (1U << 2);
    }

    return pattern;
}

void line_follower_init(void)
{
    DDRA &= (uint8_t)~SENSOR_MASK;
    PORTA &= (uint8_t)~SENSOR_MASK; /* External digital sensor outputs. */

    motor_init();
    last_turn = 0;
}

void line_follower_step(void)
{
    const uint8_t pattern = read_line_pattern();

    switch (pattern) {
    case 0x02: /* Center sensor sees line. */
        motor_set_speed(SPEED_CRUISE, SPEED_CRUISE);
        break;

    case 0x07: /* All sensors see line: cross/intersection; continue slowly. */
        motor_set_speed(SPEED_SEARCH, SPEED_SEARCH);
        break;

    case 0x03: /* Line is left of center. */
        last_turn = -1;
        motor_set_speed(SPEED_TURN_INNER, SPEED_TURN_OUTER);
        break;

    case 0x01: /* Strong left correction. */
        last_turn = -1;
        motor_set_speed(0, SPEED_TURN_HARD);
        break;

    case 0x06: /* Line is right of center. */
        last_turn = 1;
        motor_set_speed(SPEED_TURN_OUTER, SPEED_TURN_INNER);
        break;

    case 0x04: /* Strong right correction. */
        last_turn = 1;
        motor_set_speed(SPEED_TURN_HARD, 0);
        break;

    case 0x00: /* Line lost: search in the last known direction. */
        if (last_turn < 0) {
            motor_set_speed(-SPEED_SEARCH, SPEED_SEARCH);
        } else if (last_turn > 0) {
            motor_set_speed(SPEED_SEARCH, -SPEED_SEARCH);
        } else {
            motor_stop();
        }
        break;

    case 0x05: /* Outer sensors only: proceed cautiously through a gap. */
    default:
        motor_set_speed(SPEED_SEARCH, SPEED_SEARCH);
        break;
    }
}
