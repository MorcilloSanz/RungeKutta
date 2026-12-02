<h1 align="center">RungeKutta</h1>

<p align="center">
  A small C++ library implementing the classical fourth-order Runge-Kutta method (RK4)
  for scalar ODEs and systems of ODEs.
</p>

<p align="center">
  <img alt="C++" src="https://img.shields.io/badge/C%2B%2B-17-blue.svg">
  <img alt="CMake" src="https://img.shields.io/badge/build-CMake-064F8C.svg">
  <img alt="License: MIT" src="https://img.shields.io/badge/license-MIT-green.svg">
</p>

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
const double beta = 8/3;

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

## Test Lorenz attractor: plotting

The `plot_lorenz.py` script runs the compiled `test_lorenz` executable, saves its output to `lorenz.csv`, and displays the trajectory of the Lorenz system as a 3D plot.

### Prerequisites

- Python 3.8 or later
- A C++ toolchain and [CMake](https://cmake.org/)
- Python dependencies:

```bash
pip install pandas matplotlib
```

### 1. Build the project

> **Important:** the project must be compiled with CMake first. The script expects the executable at `build/test/lorenz/test_lorenz`.

From the project root:

```bash
cmake -S . -B build
cmake --build build
```

### 2. Run the script

```bash
python plot_lorenz.py
```

The script will:

1. Run `test_lorenz` and write its output to `lorenz.csv` (overwritten on every run).
2. Load the data with the columns `t`, `x`, `y`, `z`.
3. Open an interactive 3D plot of the trajectory.

## Author

Alberto Morcillo Sanz — [@MorcilloSanz](https://github.com/MorcilloSanz)

## License

Distributed under the MIT License. See [LICENSE](LICENSE).