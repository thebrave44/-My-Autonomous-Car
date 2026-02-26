#include "MotorDriver.h"
#include <avr/io.h>

// Initialize motor pins and PWM
void MotorDriver_Init(void) {
    // Direction pins (PB0-PB3)
    DDRB |= 0b00001111;

    // EN pins (PD5 = OC1A, PD4 = OC1B)
    DDRD |= (1 << PD5) | (1 << PD4);

    // Timer1 setup: 8-bit Fast PWM, non-inverting
    TCCR1A = (1 << COM1A1) | (1 << COM1B1) | (1 << WGM10);
    TCCR1B = (1 << WGM12) | (1 << CS11); // prescaler = 8
}

// Motor1 forward
void Motor1_Forward(uint8_t speed) {
    PORTB |= (1 << PB0);
    PORTB &= ~(1 << PB1);
    OCR1A = speed;   // PWM speed
}

// Motor1 backward
void Motor1_Backward(uint8_t speed) {
    PORTB |= (1 << PB1);
    PORTB &= ~(1 << PB0);
    OCR1A = speed;
}

// Motor2 forward
void Motor2_Forward(uint8_t speed) {
    PORTB |= (1 << PB2);
    PORTB &= ~(1 << PB3);
    OCR1B = speed;   // PWM speed
}

// Motor2 backward
void Motor2_Backward(uint8_t speed) {
    PORTB |= (1 << PB3);
    PORTB &= ~(1 << PB2);
    OCR1B = speed;
}

// Stop both motors
void Motors_stop(void) {
    PORTB &= ~((1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB3));
    OCR1A = 0;
    OCR1B = 0;
}

// Spin motors right
void Motors_spin_right(uint8_t speed) {
    Motor1_Forward(speed);
    Motor2_Backward(speed);
}

// Spin motors left
void Motors_spin_left(uint8_t speed) {
    Motor1_Backward(speed);
    Motor2_Forward(speed);
}
