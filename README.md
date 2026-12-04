<h1 align="center">RungeKutta</h1>

<p align="center">
  A small C++ library implementing the classical fourth-order Runge-Kutta method (RK4)
  for scalar ODEs and systems of ODEs. Provide your equation as a function, choose a
  step size, and advance the solution with a single call to <code>step()</code>.
</p>

<p align="center">
  <img alt="C++" src="https://img.shields.io/badge/C%2B%2B-17-blue.svg">
  <img alt="CMake" src="https://img.shields.io/badge/build-CMake-064F8C.svg">
  <img alt="License: MIT" src="https://img.shields.io/badge/license-MIT-green.svg">
</p>

<p align="center">
  <a href="#overview">Overview</a> ·
  <a href="#building">Building</a> ·
  <a href="#usage">Usage</a> ·
  <a href="#plotting-the-test-results">Plotting</a> ·
  <a href="#license">License</a>
</p>

<p align="center">
  <img src="img/Lorenz.png" width=469>
</p>

## About

Many problems in physics, engineering and biology are described by ordinary differential
equations (ODEs) that have no closed-form solution. **RungeKutta** solves them numerically
with the classical RK4 scheme, which advances the solution one step at a time using a
weighted average of four slope evaluations:

```
y(t + h) = y(t) + (h / 6) · (k₁ + 2k₂ + 2k₃ + k₄)
```

RK4 has a local truncation error of order O(h⁵) and a global error of order O(h⁴), which
makes it accurate, simple and a good default choice for non-stiff problems.

The library is deliberately small: you provide the right-hand side of your equation as a
function, choose a step size `h`, and call `step()` in a loop.

> **Note:** AI has been used for documentation purposes only.

### Features

- **Scalar ODEs** `dy/dt = f(t, y)` through `rk::RungeKutta<T>`.
- **Systems of ODEs** `dr/dt = F(t, r)` through `rk::RungeKuttaSystem<T>`, such as the Lorenz system.
- **Templated numeric type**: works with `float`, `double` and `long double`.
- **Minimal API**: define your function, construct the solver and call `step()`.
- **Easy integration**: build with CMake and link the `rungekutta` target from your own project.
- **Verified examples**: the scalar test is compared against its analytical solution, and the Lorenz test reproduces the classic strange attractor, both with ready-to-use plotting scripts.

## Overview

| Problem | Equation | Class |
|---|---|---|
| Scalar ODE | `dy/dt = f(t, y)` | `rk::RungeKutta<T>` |
| System of ODEs | `dr/dt = F(t, r)` | `rk::RungeKuttaSystem<T>` |

Both classes are templated over the numeric type `T` (`float`, `double` or `long double`)
and advance the solution by one step of size `h` through `step()`.

## Building

Requirements: CMake ≥ 3.14 and a C++17 compiler.

```bash
cmake -S . -B build
cmake --build build
```

This produces the static library `rungekutta` and the executables `test_scalar` and `test_lorenz`.

To build only the library:

```bash
cmake -S . -B build -DRK_BUILD_TESTS=OFF
```

To run the tests:

```bash
ctest --test-dir build
```

> On Windows with Visual Studio, add `--config Release` to the build command (and `-C Release` to `ctest`).

## Using the library in your own project

```cmake
add_subdirectory(RungeKutta)
target_link_libraries(my_app PRIVATE rungekutta)
```

```cpp
#include <rungekutta/rungekutta.h>
```

## Usage

Using RungeKutta takes three steps, regardless of the kind of problem you are solving:

1. **Define the equation.** Write the right-hand side as a function: `f(t, y)` for a scalar ODE, or a vector of functions `F(t, r)` for a system of ODEs.
2. **Create the solver.** Construct `rk::RungeKutta<T>` or `rk::RungeKuttaSystem<T>` with your function(s) and a step size `h`. Smaller steps give more accuracy at a higher computational cost.
3. **Advance the solution.** Call `step(t, y)` inside a loop, passing the current time and state. It returns the state at `t + h`.

The following examples show both cases. The complete programs are available in the `test/`
directory.

### Scalar ODE

```cpp
#include <rungekutta/rungekutta.h>
#include <cmath>
#include <iostream>

int main() {

    // Initial conditions   y(0) = 0.1
    double y = 0.1;

    // Function f(t, y)
    rk::RungeKutta<double>::Function f = [&](double t, double y) {
        return std::sin(t) * y;
    };

    // Runge-Kutta 4
    const double h = 0.001;
    rk::RungeKutta<double> solver(f, h);

    for (double t = 0.0; t < 10.0; t += h) {
        y = solver.step(t, y);
        std::cout << y << '\n';
    }
}
```

### System of ODEs (Lorenz)

```cpp
using Function = rk::RungeKuttaSystem<double>::Function;

// Initial conditions  r(0) = (1, 1, 1)
std::vector<double> r = {1.0, 1.0, 1.0};

// Function F(t, r)
const double sigma = 10.0;
const double rho = 28.0;
const double beta = 8.0 / 3.0;

std::vector<Function> F = {
    [](double t, const std::vector<double>& r) { return sigma * (r[1] - r[0]); },
    [](double t, const std::vector<double>& r) { return r[0] * (rho - r[2]) - r[1]; },
    [](double t, const std::vector<double>& r) { return r[0] * r[1] - beta * r[2]; }
};

// Runge-Kutta 4
const double h = 0.001;
rk::RungeKuttaSystem<double> solver(F, h);

for (double t = 0.0; t < 50.0; t += h)
    r = solver.step(t, r);
```

## Plotting the test results

Each test executable has a companion Python script that runs it, saves its standard
output to a CSV file, and plots the result.

| Test | Script | Executable | Output | Plot |
|---|---|---|---|---|
| Scalar ODE | `plot.py` | `build/test/scalar/test_scalar` | `scalar.csv` | Numerical vs. analytical solution `y(t) = 0.1 · exp(1 − cos t)`, plus the absolute error |
| Lorenz system | `plot.py` | `build/test/lorenz/test_lorenz` | `lorenz.csv` | 3D trajectory of the Lorenz attractor |
| Pendulum | `plot.py` | `build/test/pendulum/test_pendulum` |  `pendulum.csv` | Pendulum equation

### Prerequisites

- Python 3.8 or later
- The project built with CMake (see [Building](#building)). The scripts expect the
  executables at the paths listed above.
- Python dependencies:

```bash
pip install numpy pandas matplotlib
```

### Running

From the directory containing the scripts:

```bash
python plot_scalar.py
python plot_lorenz.py
```

Each script will:

1. Run the corresponding test executable and write its output to a CSV file
   (overwritten on every run).
2. Load the data with pandas.
3. Open an interactive Matplotlib window with the plot.

## Author

Alberto Morcillo Sanz — [@MorcilloSanz](https://github.com/MorcilloSanz)

## License

Distributed under the MIT License. See [LICENSE](LICENSE).