#ifndef TIMER1_H
#define TIMER1_H

// Timer1 Modes
#define TIMER1_NORMAL   0
#define TIMER1_CTC      1
#define TIMER1_PWM      2

// Timer1 Clock Select (Prescaler values)
#define TIMER1_DISABLE  0x00
#define TIMER1_NO_PRE   0x01  // CS10 = 1
#define TIMER1_PRE_8    0x02  // CS11 = 1
#define TIMER1_PRE_64   0x03  // CS11 = 1, CS10 = 1
#define TIMER1_PRE_256  0x04  // CS12 = 1
#define TIMER1_PRE_1024 0x05  // CS12 = 1, CS10 = 1

void init_TIMER1(char mode, char CLOCK_SELECT);
void TIMER1_MODE(char mode);
void TIMER1_clock_SELECT(char CLOCK_SELECT);
void Timer1_OVF_INT(char state);
void Timer1_OCF_INT(char state);
void Timer1_ICPF_INT(char state);

#endif