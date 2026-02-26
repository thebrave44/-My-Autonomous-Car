#include <avr/io.h>
#include "DIO.h"
#define F_CPU 16000000UL
#include <util/delay.h>
#include <avr/interrupt.h>
#include "TIMER1.h"

void init_TIMER1(char mode, char CLOCK_SELECT) {
    TIMER1_MODE(mode);
    TIMER1_clock_SELECT(CLOCK_SELECT);
}

void TIMER1_MODE(char mode) {
    
    if(mode == TIMER1_NORMAL) {
        TCCR1A = 0;
        TCCR1B &= ~(1 << WGM12);
        
    } else if(mode == TIMER1_CTC) {
        TCCR1B |= (1 << WGM12);
        OCR1A = 15625;
    }
    else if (mode == TIMER1_PWM) {
        // Clear registers
        TCCR1A = 0;
        TCCR1B = 0;
        
        // Set WGM10 for 8-bit Fast PWM
        TCCR1A = (1 << WGM10);
        TCCR1B = (1 << WGM12);
        
        // Non-inverting mode on OC1B: COM1B1=1, COM1B0=0
        TCCR1A |= (1 << COM1B1);
        TCCR1A &= ~(1 << COM1B0);
        
        // Set PD4 as output
        setPIND_DIR(PD4, OUT);
        
        OCR1B = 0;
    }
}

void TIMER1_clock_SELECT(char CLOCK_SELECT) {
    TCCR1B &= 0xF8;
    TCCR1B |= CLOCK_SELECT;
}

void Timer1_OVF_INT(char state) {
    if (state) {
        TIMSK |= (1 << TOIE1);
    } else {
        TIMSK &= ~(1 << TOIE1);
    }
}

void Timer1_OCF_INT(char state) {
    if (state) {
        TIMSK |= (1 << OCIE1A);
    } else {
        TIMSK &= ~(1 << OCIE1A);
    }
}

void Timer1_ICPF_INT(char state) {
    if (state) {
        TIMSK |= (1 << TICIE1);
    } else {
        TIMSK &= ~(1 << TICIE1);
    }
}