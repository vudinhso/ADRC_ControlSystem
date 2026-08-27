#include <Arduino.h>
#include "MyMotor.h"
#include "MyController.h"
#include "MyADRC.h"
#include "MySerial.h"

Motor motor1(MOT1_A, MOT1_B, ENC1_A, ENC1_B);    
Controller controller1(&w1, &MOT1_cmd, &w1_ref); 

void setup()
{
  SerialBegin(); 
  motor1.begin();
  controller1.begin();
}

void loop()
{
  w1 = motor1.getVelocity(); 
  controller1.compute();       // Compute the PID control output
  // MOT1_cmd = ADRC_Controller(w1_ref, w1); 
  motor1.send_pwm(MOT1_cmd);   // Send the PWM command to the motor
  // motor1.send_pwm(w1_ref);
  SerialDataPrint();           // Print the data to the Serial Monitor
  SerialDataWrite();            // Write the data to the Serial Monitor
}

