#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define TRIGGER_PIN PA0
#define ECHO_PIN    PA1

void ultrasonic_init(void) {
    DDRA |= (1 << TRIGGER_PIN);
    DDRA &= ~(1 << ECHO_PIN);
}

void trig_pulse(void) {
    PORTA &= ~(1 << TRIGGER_PIN);
    _delay_us(2);
    PORTA |= (1 << TRIGGER_PIN);
    _delay_us(10);
    PORTA &= ~(1 << TRIGGER_PIN);
}

unsigned int ultrasonic_get_distance_cm(void) {
    unsigned long pulse_width = 0;
    unsigned long timeout = 0;

    trig_pulse();

    // Wait for echo HIGH
    while (!(PINA & (1 << ECHO_PIN))) {
        timeout++;
        if (timeout > 30000) return 0;
        _delay_us(1);
    }

    // Pulse HIGH ? start counting manually
    pulse_width = 0;
    timeout = 0;

    while (PINA & (1 << ECHO_PIN)) {
        pulse_width++;
        _delay_us(1);

        if (pulse_width > 30000)
            return 0;
    }

    // Convert to distance
    unsigned int distance_cm = pulse_width / 58;
    return distance_cm;
}
