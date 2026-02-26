///* 
// * File:   Motor1.h
// * Author: arabm
// *
// * Created on November 25, 2025, 3:41 PM
// */

#ifndef MOTORS_PWM_H
#define	MOTORS_PWM_H

#define MotorEN1 PB3
#define MotorEN2 PD4

#define MotorINPUT1 PC3
#define MotorINPUT2 PC4

#define MotorINPUT3 PC5
#define MotorINPUT4 PC6

void init_Motors_PWM();


void Motor1_PWM_DISABLE();
void Motor1_PWM_Forward();
void Motor1_PWM_Backward();


void Motor2_PWM_DISABLE();
void Motor2_PWM_Forward();
void Motor2_PWM_Backward();

void Motors_PWM_spin_right();
void Motors_PWM_spin_left();

void Motors_PWM_stop();
void Motors_PWM_Forward();
void Motors_PWM_Backward();

#endif	/* MOTORS_PWM_H */