#include "motor.h"

#include <avr/io.h>
#include <stdlib.h>

/* L298N direction inputs are on PORTB; PWM enables use OC0 and OC2. */
#define LEFT_IN1   PB0
#define LEFT_IN2   PB1
#define RIGHT_IN1  PB2
#define RIGHT_IN2  PB4
#define LEFT_PWM   PB3   /* ATmega32 OC0 -> L298N ENA */
#define RIGHT_PWM  PD7   /* ATmega32 OC2 -> L298N ENB */

#define LEFT_DIRECTION_MASK  ((1U << LEFT_IN1) | (1U << LEFT_IN2))
#define RIGHT_DIRECTION_MASK ((1U << RIGHT_IN1) | (1U << RIGHT_IN2))
#define DIRECTION_MASK ((1U << LEFT_IN1) | (1U << LEFT_IN2) | \
                        (1U << RIGHT_IN1) | (1U << RIGHT_IN2))
#define LEFT_PWM_MASK  (1U << LEFT_PWM)
#define RIGHT_PWM_MASK (1U << RIGHT_PWM)

static int16_t clamp_speed(int16_t speed)
{
    if (speed > MOTOR_MAX_SPEED) {
        return MOTOR_MAX_SPEED;
    }
    if (speed < -MOTOR_MAX_SPEED) {
        return -MOTOR_MAX_SPEED;
    }
    return speed;
}

static void set_left_direction(int16_t speed)
{
    if (speed > 0) {
        PORTB = (PORTB & (uint8_t)~LEFT_DIRECTION_MASK) |
                (1U << LEFT_IN1);
    } else if (speed < 0) {
        PORTB = (PORTB & (uint8_t)~LEFT_DIRECTION_MASK) |
                (1U << LEFT_IN2);
    } else {
        PORTB &= (uint8_t)~LEFT_DIRECTION_MASK;
    }
}

static void set_right_direction(int16_t speed)
{
    if (speed > 0) {
        PORTB = (PORTB & (uint8_t)~RIGHT_DIRECTION_MASK) |
                (1U << RIGHT_IN1);
    } else if (speed < 0) {
        PORTB = (PORTB & (uint8_t)~RIGHT_DIRECTION_MASK) |
                (1U << RIGHT_IN2);
    } else {
        PORTB &= (uint8_t)~RIGHT_DIRECTION_MASK;
    }
}

void motor_init(void)
{
    DDRB |= DIRECTION_MASK | LEFT_PWM_MASK;
    DDRD |= RIGHT_PWM_MASK;

    PORTB &= (uint8_t)~(DIRECTION_MASK | LEFT_PWM_MASK);
    PORTD &= (uint8_t)~RIGHT_PWM_MASK;

    /* Timer0 Fast PWM, non-inverting, prescaler 8 (OC0 / PB3). */
    TCCR0 = (1U << WGM00) | (1U << WGM01) | (1U << COM01) | (1U << CS01);
    OCR0 = 0;

    /* Timer2 Fast PWM, non-inverting, prescaler 8 (OC2 / PD7). */
    TCCR2 = (1U << WGM20) | (1U << WGM21) | (1U << COM21) | (1U << CS21);
    OCR2 = 0;
}

void motor_set_speed(int16_t left_speed, int16_t right_speed)
{
    left_speed = clamp_speed(left_speed);
    right_speed = clamp_speed(right_speed);

    set_left_direction(left_speed);
    set_right_direction(right_speed);

    OCR0 = (uint8_t)abs(left_speed);
    OCR2 = (uint8_t)abs(right_speed);
}

void motor_stop(void)
{
    OCR0 = 0;
    OCR2 = 0;
    PORTB &= (uint8_t)~DIRECTION_MASK;
}
