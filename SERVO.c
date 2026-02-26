#include "SERVO.h"
#include <util/delay.h>

#define SERVO_PIN PD7


void SERVO_Init_Timer2(void) {
   
    DDRD |= (1 << SERVO_PIN); // Set PD7 (OC2) as output
    
   
    TCCR2 = 0;
    
    // 1. Fast PWM mode (WGM21:0 = 11, TOP = 0xFF)
    TCCR2 |= (1 << WGM20) | (1 << WGM21);
    
    // 2. Non-inverting mode (Clear OC2 on Compare Match, Set at BOTTOM)
    TCCR2 |= (1 << COM21);
    
    // 3. Prescaler = 1024
    // F_PWM = 16MHz / (1024 * 256) = 61.03Hz (???? ?? 50Hz ???????)
    TCCR2 |= (1 << CS22) | (1 << CS21) | (1 << CS20);
    
    
    OCR2 = 24;
}


void SERVO_SetAngle_Timer2(uint8_t angle) {
    if(angle > 180) angle = 180;
    
    
    uint8_t ocr_value = 8 + ((uint16_t)angle * 31) / 180;
    OCR2 = ocr_value;
}
