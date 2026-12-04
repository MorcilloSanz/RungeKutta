"""Pendulum animation.

This script runs the compiled ``test_pendulum`` C++ executable, captures its
output as a CSV file, and animates the resulting motion of the pendulum in 2D,
next to its trajectory in phase space.

Usage:
    python plot_pendulum.py

Prerequisites:
    - The project must be built so that the executable exists at
      ``<ROOT>/build/test/pendulum/test_pendulum``.
    - Python packages: ``numpy``, ``pandas`` and ``matplotlib``.
"""

import subprocess
from pathlib import Path

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from matplotlib.font_manager import FontProperties
from matplotlib.patches import PathPatch
from matplotlib.textpath import TextPath
from matplotlib.transforms import Affine2D


# Project root directory, resolved as three levels above this file
ROOT = Path(__file__).resolve().parents[3]

# Physical parameters. They must match the values used in the C++ code.
G = 9.81      # gravity [m/s^2]
L = 1.0       # pendulum length [m]

# Animation frame rate [frames per second]
FPS = 50


def generate_csv() -> None:
    """Run the pendulum simulation executable and save its output to a CSV file.

    Executes ``<ROOT>/build/test/pendulum/test_pendulum`` and redirects its
    standard output to ``pendulum.csv``, located in the same directory as this
    script. Any existing ``pendulum.csv`` file is overwritten.

    The executable is expected to print one comma-separated row per time
    step, with the columns ``t, theta, omega`` and no header.

    Raises:
        subprocess.CalledProcessError: If the executable exits with a
            non-zero return code.
        FileNotFoundError: If the executable does not exist (e.g. the
            project has not been built).
    """
    executable = ROOT / "build" / "test" / "pendulum" / "Debug" / "test_pendulum"
    output = Path(__file__).parent / "pendulum.csv"

    with output.open("w") as f:
        subprocess.run(
            [str(executable)],
            stdout=f,
            check=True,
        )


def draw_header(fig: plt.Figure) -> None:
    """Draw the title and the system of differential equations.

    Args:
        fig: Figure where the header is drawn.
    """
    # Computer Modern, the classic LaTeX font.
    math = {"math_fontfamily": "cm", "va": "center"}
    serif = {"family": "serif", "fontname": "DejaVu Serif", "ha": "center"}

    fig.text(0.5, 0.955, "Nonlinear Dynamics of the Simple Pendulum",
             fontsize=19, fontweight="bold", **serif)
    fig.text(0.5, 0.915,
             "Numerical integration with the fourth-order Runge\u2013Kutta method",
             fontsize=12, style="italic", color="0.35", **serif)

    # Large curly brace, scaled to span both equations.
    brace = TextPath((0, 0), "{", size=1,
                     prop=FontProperties(family="STIXGeneral"))
    box = brace.get_extents()
    transform = (Affine2D()
                 .translate(-box.x0, -box.y0)
                 .scale(0.017 / box.width, 0.150 / box.height)
                 .translate(0.385, 0.707))
    fig.add_artist(PathPatch(brace, transform=transform + fig.transFigure,
                             color="black", lw=0))

    # Equations, aligned at the equals sign.
    rows = [
        (0.820, r"$\dot{\theta}$", r"$=\;\omega$", "(1)"),
        (0.743, r"$\dot{\omega}$",
         r"$=\;-\dfrac{g}{L}\,\sin\theta$", "(2)"),
    ]
    for y, left, right, number in rows:
        fig.text(0.435, y, left, ha="right", fontsize=18, **math)
        fig.text(0.445, y, right, ha="left", fontsize=18, **math)
        fig.text(0.700, y, number, ha="right", fontsize=13,
                 family="serif", va="center")

    # Physical parameters.
    fig.text(0.5, 0.655,
             rf"$g = {G}\ \mathrm{{m/s^2}}, \qquad L = {L}\ \mathrm{{m}}$",
             ha="center", fontsize=13, **math)


def animate(d: pd.DataFrame) -> FuncAnimation:
    """Build the pendulum animation from the simulation data.

    Args:
        d: Simulation results with the columns ``t, theta, omega``.

    Returns:
        The animation object. A reference to it must be kept while the
        figure is shown, otherwise it is garbage collected.
    """
    t = d.t.to_numpy()
    theta = d.theta.to_numpy()
    omega = d.omega.to_numpy()

    # Cartesian position of the bob (theta = 0 points downwards).
    x = L * np.sin(theta)
    y = -L * np.cos(theta)

    # Show only some of the samples so that playback runs in real time.
    dt = t[1] - t[0]
    stride = max(1, round(1.0 / (FPS * dt)))
    frames = range(0, len(t), stride)

    fig, (ax, phase) = plt.subplots(1, 2, figsize=(12, 8))
    fig.subplots_adjust(top=0.60, bottom=0.09, wspace=0.3)

    # Title and system of equations.
    draw_header(fig)

    # Left panel: the pendulum itself.
    limit = 1.25 * L
    ax.set_xlim(-limit, limit)
    ax.set_ylim(-limit, limit)
    ax.set_aspect("equal")
    ax.set_xlabel("x [m]")
    ax.set_ylabel("y [m]")
    ax.grid(alpha=0.3)

    trail, = ax.plot([], [], lw=1, alpha=0.4, color="tab:red")
    rod, = ax.plot([], [], lw=2, color="black")
    ax.plot(0, 0, "ko", ms=5)
    bob, = ax.plot([], [], "o", ms=18, color="tab:red")
    info = ax.text(0.03, 0.97, "", transform=ax.transAxes,
                   va="top", family="monospace")

    # Right panel: phase space (theta, omega).
    phase.plot(theta, omega, lw=0.5, alpha=0.4)
    point, = phase.plot([], [], "o", color="tab:red")
    phase.set_xlabel(r"$\theta$ [rad]")
    phase.set_ylabel(r"$\omega$ [rad/s]")
    phase.set_title("Phase space")
    phase.grid(alpha=0.3)

    def update(i: int):
        """Draw the state of the system at sample ``i``."""
        start = max(0, i - 25 * stride)
        trail.set_data(x[start:i + 1], y[start:i + 1])
        rod.set_data([0, x[i]], [0, y[i]])
        bob.set_data([x[i]], [y[i]])
        point.set_data([theta[i]], [omega[i]])
        info.set_text(f"t = {t[i]:6.2f} s")
        return trail, rod, bob, point, info

    return FuncAnimation(
        fig,
        update,
        frames=frames,
        interval=1000 / FPS,
        blit=True,
    )


if __name__ == "__main__":

    # Run the simulation and write the results to pendulum.csv.
    generate_csv()

    csv = Path(__file__).parent / "pendulum.csv"

    # The CSV has no header row, so column names are provided explicitly.
    d = pd.read_csv(
        csv,
        names=["t", "theta", "omega"],
    )

    # Animate the pendulum. The animation must be assigned to a variable.
    animation = animate(d)

    plt.show()