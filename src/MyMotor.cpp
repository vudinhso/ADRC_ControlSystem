#include "MyMotor.h"

Motor::Motor(byte MOTA, byte MOTB, byte ENCA, byte ENCB)
{
    _MOTA = MOTA;
    _MOTB = MOTB;
    _ENCA = ENCA; 
    _ENCB = ENCB; 
}

void Motor::begin()
{
    ledcAttach(_MOTA, _PWM_FREQ, _PWM_RES);
    ledcAttach(_MOTB, _PWM_FREQ, _PWM_RES);
    _encoder.attachFullQuad(_ENCA, _ENCB); // Attach the encoder to the specified pins
    _encoder.setCount(0);                  // Set the initial count to 0
}

int64_t Motor::getCount()
{
    return _encoder.getCount();
}

double Motor::getVelocity() // Get the velocity of the encoder
{
    unsigned long current_time = micros();
    unsigned long dt = current_time - w_time;
    if (dt >= 10 * 1e3)           
    {
        th = (_encoder.getCount()/4.0) * (2*PI) / _ENC_RES;
        w_raw = (th - th_prev) / (dt * 1e-6); 
        w = alpha * w_raw + (1 - alpha) * w;                   
        w_time = current_time;
        th_prev = th;
    }
    return w;
}

void Motor::send_pwm(double motor_cmd)
{
    if (motor_cmd < 0)
    {
        ledcWrite(_MOTA, 0);
        ledcWrite(_MOTB, abs(motor_cmd));
    }
    else
    {
        ledcWrite(_MOTB, 0);
        ledcWrite(_MOTA, abs(motor_cmd));
    }
}