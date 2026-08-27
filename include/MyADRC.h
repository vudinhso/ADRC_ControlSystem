#ifndef MY_ADRC_H // Include guard to prevent multiple inclusions of this header file
#define MY_ADRC_H

#include <Arduino.h> // Arduino library for basic functions

// ==========================================
// TUNING PARAMETERS
// ==========================================

inline double b0 = 0.06;      // Estimated system gain (how much 'u' affects speed)
inline double w_c = 3.0;      // Controller bandwidth (how fast it responds to error)
inline double w_o = 10 * w_c; // Observer bandwidth (usually 3 to 10 times larger than w_c)

double ADRC_Controller(double r, double y);

#endif