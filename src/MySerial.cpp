#include "MySerial.h"
#include "MyMotor.h"
#include "MyController.h"

void SerialBegin() // Function to initialize the serial communication
{
    Serial.begin(115200);
    while (!Serial)
        ;
}

void SerialDataPrint() // Function to print the data to the Serial Monitor
{
    if (micros() - Serial_time >= 50 * 1e3)
    {
        Serial_time = micros();
        Serial.print('<');
        Serial.print(w1);
        Serial.print("\t");
        Serial.print(w1_ref);
        Serial.print("\t");
        Serial.print(MOT1_cmd);
        Serial.println(">");
    }
}

void SerialDataRead() {}

void SerialDataWrite()
{
    static String received_chars;
    while (Serial.available())
    {
        char inChar = (char)Serial.read();
        received_chars += inChar;
        if (inChar == '\n')
        {
            switch (received_chars[0])
            {
            case 'q':
                received_chars.remove(0, 1);
                w1_ref = received_chars.toFloat();
                break;
            default:
                break;
            }
            received_chars = "";
        }
    }
}
