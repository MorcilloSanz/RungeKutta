#include <iostream>
#include <cmath>

#include <rungekutta/rungekutta.h>

int main() {

    // Initial conditions
    double y = 0.1; // t=0 -> y=0.1

    // f(t, y) = alpha * sin(t) * y
    const double alpha = 0.1;
    rk::RungeKutta<double>::Function f = [&](double t, double y) {
        return alpha * sin(t) * y;
    };

    // Runge-Kutta 
    const double deltaTime = 0.001;
    rk::RungeKutta<double> rk4(f, deltaTime);

    for(double t = 0.0; t < 10; t += deltaTime) {
        y = rk4.step(t, y);
        std::cout << y << std::endl;
    }

    return 0;
}