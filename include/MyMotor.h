#ifndef MY_MOTOR_H // Include guard to prevent multiple inclusions of this header file
#define MY_MOTOR_H

#include <Arduino.h>
#include <ESP32Encoder.h>

#define MOT1_A 25 
#define MOT1_B 33 
#define ENC1_A 36 
#define ENC1_B 39 

inline volatile long EncoderTick1;
inline double w1;

class Motor
{
public:
    Motor(byte MOTA, byte MOTB, byte ENCA, byte ENCB); // Constructor to initialize the motor object
    void begin();                    // Method to set the pin mode and enable the motors
    int64_t getCount(); 
    double getVelocity(); 
    void send_pwm(double motor_cmd); // Method to send the PWM signal to the motors

private:
    byte _MOTA, _MOTB, _ENCA, _ENCB;     // Pin used on ESP32 for the MOT_A
    int _ENC_RES = 330; 
    unsigned long w_time; 
    double th, th_prev, w, w_prev, w_raw, alpha = .375; 
    int _PWM_FREQ = 12000; // Frequency of the PWM signal
    int _PWM_RES = 12;      // Resolution of the PWM signal
    ESP32Encoder _encoder; 
};

#endif