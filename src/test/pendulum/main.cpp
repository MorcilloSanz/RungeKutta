#include <rungekutta/rungekutta.h>

#include <cmath>
#include <iostream>
#include <vector>

int main() {

    // Pendulum parameters
    const double g = 9.81;    // gravity [m/s^2]
    const double L = 1.0;     // length [m]

    // Initial conditions: {theta [rad], omega [rad/s]}
    std::vector<double> r = {2.0, 0.0};

    // Pendulum differential equations
    using Function = rk::RungeKuttaSystem<double>::Function;

    std::vector<Function> functions = {

        // dtheta/dt = omega
        [](double t, const std::vector<double>& r) {
            return r[1];
        },

        // domega/dt = -(g / L) * sin(theta)
        [g, L](double t, const std::vector<double>& r) {
            return -(g / L) * std::sin(r[0]);
        }
    };

    // Runge-Kutta configuration
    const double deltaTime = 0.001;
    rk::RungeKuttaSystem<double> rk4(functions, deltaTime);

    // Numerical integration
    const double tMax = 50.0;
    const int steps = static_cast<int>(std::round(tMax / deltaTime));

    // Output t, theta, omega, energy
    std::cout << 0.0 << ',' << r[0] << ',' << r[1] << '\n';

    for (int i = 0; i < steps; ++i) {

        r = rk4.step(i * deltaTime, r);

        std::cout << (i + 1) * deltaTime << ','
                  << r[0] << ','
                  << r[1] << '\n';
    }

    return 0;
}