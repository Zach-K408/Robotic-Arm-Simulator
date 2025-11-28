#pragma once

#include <vector>
#include "../Utils.h"   // Includes ArmConfig difinition

namespace Mech524   {
namespace Math      {

//Single point in time along the trajectory
struct TrajectoryPoint {
    double Time;
    ArmConfig Position;         // Postion (Joint angles)
    ArmConfig Velocity;         // Velocity (dQ/dt)
    ArmConfig Acceleration;     // Acceleration (d^2Q/dt^2)
};

struct CubicCoefficients {
    double a2;
    double a3;
    double q0;
};

// Generates a smooth trajectory using a cubic polynomial
// Assumes intial and final velocity to be zero for smoth start and stop
class TrajectoryGenerator{
    public:
    std::vector<TrajectoryPoint> GenerateTrajectory(
        const ArmConfig& StartConfig,   // Inital angle joints of arm
        const ArmConfig& EndConfig,     // Final angle joint of arm
        double T,                       // Total time of trajectory [seconds]
        double dt                       // time step or sampling rate [0.01 for 100hz]
    );  

private:
    // function to calculate coefficients once per joint move
    CubicCoefficients CalculateCoefficients(double q0, double qf, double T);
    // function to calcualte postion at t: q(t)
    double CubicPosition(const CubicCoefficients& Coeffs, double T, double t);
    // function to calcualte velocity at t: v(t) = dq/dt
    double CubicVelocity(const CubicCoefficients& Coeffs, double T, double t);
    // function to calcualte acceleration at t: a(t) = d^2q/dt^2
    double CubicAcceleration(const CubicCoefficients& Coeffs, double T, double t);
};   

}   // namespace Math
}   // namespace Mech524