#include "MyADRC.h"

double ADRC_Controller(double r, double y)
{
    static double z1 = 0.0; // Estimated speed
    static double z2 = 0.0; // Estimated total disturbance
    static double u_prev = 0.0; // The actual command sent to the motor last loop
    
    static unsigned long last_time = 0;

    // 1. Calculate time step (dt)
    unsigned long current_time = micros();
    double dt = (current_time - last_time) * 1e-6; // Convert to seconds
    if (last_time == 0) dt = 0.01; // Prevent division by zero on startup
    last_time = current_time;

    // Calculate ESO gains using the bandwidth parameterization method
    double beta1 = 2.0 * w_o;
    double beta2 = w_o * w_o;

    // ==========================================
    // 2. EXTENDED STATE OBSERVER (ESO)
    // ==========================================
    // Calculate the estimation error
    double e = z1 - y;
    
    // Euler integration to update the observer states
    z1 += dt * (z2 + b0 * u_prev - beta1 * e);
    z2 += dt * (-beta2 * e);

    // ==========================================
    // 3. CONTROL LAW
    // ==========================================
    // Calculate the proportional control effort for tracking
    double u0 = w_c * (r - z1); 
    
    // Cancel out the estimated disturbance and scale by b0
    double u = (u0 - z2) / b0; 

    // Save the command for the ESO to use in the next loop
    u_prev = u;
    
    return u; 
}