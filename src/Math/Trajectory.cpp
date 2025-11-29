#include "Trajectory.h"
#include <cmath>
#include <iostream>

namespace Mech524   {
namespace Math      {

CubicCoefficients TrajectoryGenerator::CalculateCoefficients(double q0, double qf, double T) {
    CubicCoefficients Coeffs;
    
    // Calculate values used repeatedly
    double Delta_q = qf - q0;
    double T_squared = T * T;
    double T_cubed = T_squared * T;
    
    // Store q0 for use in position equation
    Coeffs.q0 = q0;

    // The calculation happens only once here
    Coeffs.a2 = (3.0 * Delta_q) / T_squared;
    Coeffs.a3 = (-2.0 * Delta_q) / T_cubed;
    
    return Coeffs;
}
// Position: q(t) = q0 + a2*t^2 + a3*t^3
double TrajectoryGenerator::CubicPosition(const CubicCoefficients& Coeffs, double T, double t){
    if (t < 0.0) return Coeffs.q0;
    if (t >= T) return Coeffs.q0 + (Coeffs.a2 * T * T) + (Coeffs.a3 * T * T * T);
    
    return Coeffs.q0 + Coeffs.a2 * std::pow(t, 2) + Coeffs.a3 * std::pow(t, 3);
}

// Velocity: v(t) = 2*a2*t + 3*a3*t^2
double TrajectoryGenerator::CubicVelocity(const CubicCoefficients& Coeffs, double T, double t) {
    if (t < 0.0 || t >= T) return 0.0;

    return 2.0 * Coeffs.a2 * t + 3.0 * Coeffs.a3 * std::pow(t, 2);
}

// Acceleration: a(t) = 2*a2 + 6*a3*t
double TrajectoryGenerator::CubicAcceleration(const CubicCoefficients& Coeffs, double T, double t) {
    if (t < 0.0 || t > T) return 0.0; 

    return 2.0 * Coeffs.a2 + 6.0 * Coeffs.a3 * t;
}

std::vector<TrajectoryPoint> TrajectoryGenerator::GenerateTrajectory(
    const ArmConfig& StartConfig, 
    const ArmConfig& EndConfig, 
    double T, 
    double dt) 
{
    std::vector<TrajectoryPoint> Trajectory;
    int NumSteps = static_cast<int>(T / dt) + 1;
    
    for (int i= 0; i < NumSteps; ++i){
        double t = i * dt;
        if (t > T) t = T;

        TrajectoryPoint Point;
        Point.Time = t;

        for (int j = 0; j < NumJoints; ++j) {          // NumJoints from Utils.h
            double q0 = StartConfig.JointAngles[j];
            double qf = EndConfig.JointAngles[j];

            //Calculating coefficients
            CubicCoefficients Coeffs = CalculateCoefficients(q0, qf, T);
            Point.Position.JointAngles[j] = CubicPosition(Coeffs, T, t);
            //Point.Velocity.JointAngles[j] = CubicVelocity(Coeffs, T, t);
            //Point.Acceleration.JointAngles[j] = CubicAcceleration(Coeffs, T, t);
        }
        Trajectory.push_back(Point);
    }
    return Trajectory;
}
} // namespace Math
} // namespace MECH524