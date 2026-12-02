"""Runge-Kutta vs. analytical solution.

This script runs the compiled ``test_rungekutta`` C++ executable, captures its
output as a CSV file, and plots the numerical solution of ``y' = sin(t) * y``
(with ``y(0) = 0.1``) against its analytical solution
``y(t) = 0.1 * exp(1 - cos(t))``, together with the absolute error.

Usage:
    python plot_rungekutta.py

Prerequisites:
    - The project must be built so that the executable exists at
      ``<ROOT>/build/test/scalar/test_scalar``.
    - Python packages: ``numpy``, ``pandas`` and ``matplotlib``.
"""

import subprocess
from pathlib import Path

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt


# Project root directory, resolved as three levels above this file
ROOT = Path(__file__).resolve().parents[3]


def generate_csv() -> None:
    """Run the Runge-Kutta executable and save its output to a CSV file.

    Executes ``<ROOT>/build/test/rungekutta/test_rungekutta`` and redirects
    its standard output to ``scalar.csv``, located in the same directory
    as this script. Any existing ``scalar.csv`` file is overwritten.

    The executable is expected to print one value of ``y`` per line, one for
    each time step, with no header and no time column.

    Raises:
        subprocess.CalledProcessError: If the executable exits with a
            non-zero return code.
        FileNotFoundError: If the executable does not exist (e.g. the
            project has not been built).
    """
    executable = ROOT / "build" / "test" / "scalar" / "test_scalar"
    output = Path(__file__).parent / "scalar.csv"

    with output.open("w") as f:
        subprocess.run(
            [str(executable)],
            stdout=f,
            check=True,
        )


if __name__ == "__main__":

    # Run the simulation and write the results to scalar.csv.
    generate_csv()

    csv = Path(__file__).parent / "scalar.csv"

    # The CSV has a single column and no header row, so the name is provided
    # explicitly.
    d = pd.read_csv(
        csv,
        names=["y"],
    )

    # Parameters of the C++ program. They must match the values used there.
    delta_time = 0.001
    y0 = 0.1

    # The executable does not print the time, so it is reconstructed from the
    # row index. Each value is printed after the step, hence the + 1.
    t = (np.arange(len(d)) + 1) * delta_time

    # Analytical solution of y' = sin(t) * y with y(0) = y0.
    y_exact = y0 * np.exp(1.0 - np.cos(t))
    error = np.abs(d.y - y_exact)

    # Top panel: numerical vs. analytical solution.
    # Bottom panel: absolute error on a logarithmic scale.
    fig, (ax1, ax2) = plt.subplots(
        2, 1, sharex=True, gridspec_kw={"height_ratios": [3, 1]}
    )

    ax1.plot(t, y_exact, label="Analytical", lw=2)
    ax1.plot(t, d.y, "--", label="Runge-Kutta (RK4)", lw=1)
    ax1.set_ylabel("y(t)")
    ax1.legend()

    ax2.semilogy(t, error, color="tab:red", lw=1)
    ax2.set_xlabel("t")
    ax2.set_ylabel("|error|")

    plt.show()