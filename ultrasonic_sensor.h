#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

// Initialize the ultrasonic sensor (TRIGGER = output, ECHO = input)
void ultrasonic_init(void);

// Get distance in centimeters
unsigned int ultrasonic_get_distance_cm(void);

#endif
