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

## Plotting the Lorenz attractor

`test_lorenz` prints one `t,x,y,z` line per step (CSV):

```bash
./build/tests/lorenz/test_lorenz > lorenz.csv
```

```python
import pandas as pd
import matplotlib.pyplot as plt

d = pd.read_csv("lorenz.csv", names=["t", "x", "y", "z"])
ax = plt.figure().add_subplot(projection="3d")
ax.plot(d.x, d.y, d.z, lw=0.3)
plt.show()
```

## Author

Alberto Morcillo Sanz — [@MorcilloSanz](https://github.com/MorcilloSanz)

## License

Distributed under the MIT License. See [LICENSE](LICENSE).