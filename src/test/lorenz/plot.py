"""Lorenz attractor visualization.

This script runs the compiled ``test_lorenz`` C++ executable, captures its
output as a CSV file, and plots the resulting trajectory of the Lorenz
system as a 3D line plot.

Usage:
    python plot_lorenz.py

Prerequisites:
    - The project must be built so that the executable exists at
      ``<ROOT>/build/test/lorenz/test_lorenz``.
    - Python packages: ``pandas`` and ``matplotlib``.
"""

import subprocess
from pathlib import Path

import pandas as pd
import matplotlib.pyplot as plt


# Project root directory, resolved as three levels above this file
ROOT = Path(__file__).resolve().parents[3]


def generate_csv() -> None:
    """Run the Lorenz simulation executable and save its output to a CSV file.

    Executes ``<ROOT>/build/test/lorenz/test_lorenz`` and redirects its
    standard output to ``lorenz.csv``, located in the same directory as this
    script. Any existing ``lorenz.csv`` file is overwritten.

    The executable is expected to print one comma-separated row per time
    step, with the columns ``t, x, y, z`` and no header.

    Raises:
        subprocess.CalledProcessError: If the executable exits with a
            non-zero return code.
        FileNotFoundError: If the executable does not exist (e.g. the
            project has not been built).
    """
    executable = ROOT / "build" / "test" / "lorenz" / "test_lorenz"
    output = Path(__file__).parent / "lorenz.csv"

    with output.open("w") as f:
        subprocess.run(
            [str(executable)],
            stdout=f,
            check=True,
        )


if __name__ == "__main__":

    # Run the simulation and write the results to lorenz.csv.
    generate_csv()

    csv = Path(__file__).parent / "lorenz.csv"

    # The CSV has no header row, so column names are provided explicitly.
    d = pd.read_csv(
        csv,
        names=["t", "x", "y", "z"],
    )

    # Plot the trajectory in 3D (x, y, z). A thin line width is used
    # to make the structure of the attractor easier to see.
    ax = plt.figure().add_subplot(projection="3d")
    ax.plot(d.x, d.y, d.z, lw=0.3)

    plt.show()
