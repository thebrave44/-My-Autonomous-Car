#include <avr/io.h>
#define F_CPU 16000000UL
#include <util/delay.h>
#include "DIO.h"
#include "Motor1.h"
#include "Timer0.h"
#include "TIMER1.h"
#include "MLCD4.h"
#include "ultrasonic_sensor.h"
#include "SERVO.h"

#define SAFE_DISTANCE 20

int main(void) {

    unsigned int distance;

    // --- Initialize modules ---
    init_Motors_PWM();         // initialize motor pins
    ultrasonic_init();
    init_LCD4();
    SERVO_Init_Timer2();

    while (1) {

        // Center the servo
        SERVO_SetAngle_Timer2(90);
        _delay_ms(300);

        // Measure distance in front
        distance = ultrasonic_get_distance_cm();

        // Display distance
        LCD4_cmd(0x01);
        LCD4_str("Distance: ");
        LCD4_num(distance);

        if (distance > SAFE_DISTANCE) {
            // Path is clear, move forward
            LCD4_cmd(0xC0);
            LCD4_str("Moving Forward");
            Motors_PWM_Forward();
        } else {
            // Obstacle detected, stop first
            Motors_PWM_stop();
            LCD4_cmd(0xC0);
            LCD4_str("Obstacle");

            // Scan right
            SERVO_SetAngle_Timer2(0);
            _delay_ms(500);
            distance = ultrasonic_get_distance_cm();

            if (distance > SAFE_DISTANCE) {
                Motors_PWM_spin_right();
                _delay_ms(600);
                // Move forward after spinning
                Motors_PWM_Forward();
                LCD4_cmd(0xC0);
                LCD4_str("Moving Right");
            } else {
                // Scan left
                SERVO_SetAngle_Timer2(180);
                _delay_ms(500);
                distance = ultrasonic_get_distance_cm();

                if (distance > SAFE_DISTANCE) {
                    Motors_PWM_spin_left();
                    _delay_ms(600);
                    // Move forward after spinning
                    Motors_PWM_Forward();
                    LCD4_cmd(0xC0);
                    LCD4_str("Moving Left");
                } else {
                    // Both sides blocked
                    Motors_PWM_Backward();
                    LCD4_cmd(0xC0);
                    LCD4_str("Blocked");
                }
            }

            // Return servo to center
            SERVO_SetAngle_Timer2(90);
            _delay_ms(300);
        }

        _delay_ms(300);
    }

    return 0;
}



 