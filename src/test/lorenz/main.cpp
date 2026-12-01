#include <rungekutta/rungekutta.h>
#include <cmath>

#include <iostream>

int main() {

    // Lorenz parameters
    const double sigma = 10.0;
    const double rho = 28.0;
    const double beta = 8.0 / 3.0;

    // Initial conditions
    std::vector<double> r = {1.0, 1.0, 1.0};

    // Lorenz differential equations
    using Function = rk::RungeKuttaSystem<double>::Function;

    std::vector<Function> functions = {

        // dx/dt = sigma * (y - x)
        [sigma](double t, const std::vector<double>& r) {
            return sigma * (r[1] - r[0]);
        },

        // dy/dt = x * (rho - z) - y
        [rho](double t, const std::vector<double>& r) {
            return r[0] * (rho - r[2]) - r[1];
        },

        // dz/dt = x * y - beta * z
        [beta](double t, const std::vector<double>& r) {
            return r[0] * r[1] - beta * r[2];
        }
    };

    // Runge-Kutta configuration
    const double deltaTime = 0.001;
    rk::RungeKuttaSystem<double> rk4(functions, deltaTime);

    // Numerical integration
    const double tMax = 50.0;

    for (double t = 0.0; t < tMax; t += deltaTime) {

        r = rk4.step(t, r);

        // Output x, y, z
        std::cout << t << ","
                  << r[0] << ","
                  << r[1] << ","
                  << r[2] << '\n';
    }

    return 0;
}