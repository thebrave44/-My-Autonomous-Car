#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include <stdint.h>

void MotorDriver_Init(void);
void Motor1_Forward(uint8_t speed);
void Motor1_Backward(uint8_t speed);
void Motor2_Forward(uint8_t speed);
void Motor2_Backward(uint8_t speed);
void Motors_stop(void);
void Motors_spin_right(uint8_t speed);
void Motors_spin_left(uint8_t speed);

#endif
