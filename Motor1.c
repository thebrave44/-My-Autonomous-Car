#define F_CPU 16000000UL        
#include <util/delay.h>
#include <avr/io.h>
#include "DIO.h"
#include "Motor1.h"
#include "Timer0.h"
#include "TIMER1.h"

#define MOTOR_SPEED 160

void init_Motors_PWM() {
    // Motor 1: Timer0 Fast PWM on PB3 (OC0)
    init_Timer0(TIMER0_NO_PRE, TIMER0_FPWM);
    Timer0_FPWM_Modes(TIMER0_NON_INV_FPWM);
    
    // Motor 2: Timer1 Fast PWM on PD4 (OC1B) - Use PRESCALER 1 (NO_PRE)
    init_TIMER1(TIMER1_PWM, TIMER1_NO_PRE);
    
    // Set direction pins as outputs
    setPINC_DIR(MotorINPUT1, OUT);
    setPINC_DIR(MotorINPUT2, OUT);
    setPINC_DIR(MotorINPUT3, OUT);
    setPINC_DIR(MotorINPUT4, OUT);
    
    _delay_ms(300);
}

void Motor1_PWM_Forward() {
    setPINC(MotorINPUT1, HIGH);
    setPINC(MotorINPUT2, LOW);
    OCR0 = MOTOR_SPEED;
}

void Motor1_PWM_Backward() {
    setPINC(MotorINPUT1, LOW);
    setPINC(MotorINPUT2, HIGH);
    OCR0 = MOTOR_SPEED;
}

void Motor2_PWM_Forward() {
    setPINC(MotorINPUT3, HIGH);
    setPINC(MotorINPUT4, LOW);
    OCR1B = MOTOR_SPEED;  // Hardware PWM on PD4
}

void Motor2_PWM_Backward() {
    setPINC(MotorINPUT3, LOW);
    setPINC(MotorINPUT4, HIGH);
    OCR1B = MOTOR_SPEED;  // Hardware PWM on PD4
}

void Motors_PWM_spin_right() {
    Motor1_PWM_Forward();
    Motor2_PWM_Backward();
}

void Motors_PWM_spin_left() {
    Motor2_PWM_Forward();
    Motor1_PWM_Backward();
}

void Motors_PWM_stop() {
    OCR0 = 0;
    OCR1B = 0;
    
    setPINC(MotorINPUT1, LOW);
    setPINC(MotorINPUT2, LOW);
    setPINC(MotorINPUT3, LOW);
    setPINC(MotorINPUT4, LOW);
}

void Motors_PWM_Forward() {
    Motor1_PWM_Forward();
    Motor2_PWM_Forward();
}

void Motors_PWM_Backward() {
    Motor1_PWM_Backward();
    Motor2_PWM_Backward();
}