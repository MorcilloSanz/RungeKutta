# RungeKutta

C++ implementation of the classical fourth-order Runge-Kutta method (RK4) for solving:

- **Scalar ODEs:** `dy/dt = f(t, y)` → class `rk::RungeKutta<T>`
- **Systems of ODEs:** `dr/dt = F(t, r)` → class `rk::RungeKuttaSystem<T>`

Both classes are templates over the numeric type `T` (`float`, `double`, `long double`) and advance the solution by one step of size `h` through `step()`.

## The method

For `dy/dt = f(t, y)` with step size `h`:

```
k1 = f(t,       y)
k2 = f(t + h/2, y + h·k1/2)
k3 = f(t + h/2, y + h·k2/2)
k4 = f(t + h,   y + h·k3)

y(t + h) ≈ y + h·(k1 + 2·k2 + 2·k3 + k4) / 6
```

For systems, each function receives the time and the whole state vector, and the four stages are computed for all components using the same intermediate state vector.

## Project structure

```
.
├── CMakeLists.txt            # Top-level project
├── rungekutta/               # Library
│   ├── CMakeLists.txt
│   ├── rungekutta.h
│   └── rungekutta.cpp
└── tests/
    ├── scalar/               # dy/dt = α·sin(t)·y
    │   ├── CMakeLists.txt
    │   └── main.cpp
    └── lorenz/               # Lorenz attractor
        ├── CMakeLists.txt
        └── main.cpp
```

Each test has its own `CMakeLists.txt` that links against the `rungekutta` library.

## Building

Requirements: CMake ≥ 3.14 and a C++14 compiler.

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

> **Note:** the library is built with explicit template instantiations for `float`, `double` and `long double`, because the template definitions live in `rungekutta.cpp`. Also, linking `rungekutta` force-includes a header with `using namespace rk;` so the test sources compile unchanged. In your own code you can simply use the `rk::` prefix.

## Usage

### Scalar ODE

```cpp
#include <rungekutta/rungekutta.h>
#include <cmath>
#include <iostream>

int main() {
    const double alpha = 0.1;
    rk::RungeKutta<double>::Function f = [&](double t, double y) {
        return alpha * std::sin(t) * y;
    };

    const double h = 0.001;
    rk::RungeKutta<double> solver(f, h);

    double y = 0.1; // y(0) = 0.1
    for (double t = 0.0; t < 10.0; t += h) {
        y = solver.step(t, y);
        std::cout << y << '\n';
    }
}
```

### System of ODEs (Lorenz)

```cpp
using Function = rk::RungeKuttaSystem<double>::Function;

std::vector<Function> F = {
    [](double t, const std::vector<double>& r) { return 10.0 * (r[1] - r[0]); },
    [](double t, const std::vector<double>& r) { return r[0] * (28.0 - r[2]) - r[1]; },
    [](double t, const std::vector<double>& r) { return r[0] * r[1] - (8.0 / 3.0) * r[2]; }
};

rk::RungeKuttaSystem<double> solver(F, 0.001);

std::vector<double> r = {1.0, 1.0, 1.0};
for (double t = 0.0; t < 50.0; t += 0.001)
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

## Notes

- RK4 has a global error of order O(h⁴).

## Author

Alberto Morcillo Sanz — [@MorcilloSanz](https://github.com/MorcilloSanz)

## License

Distributed under the MIT License. See [LICENSE](LICENSE).