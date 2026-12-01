/**
 * @file rungekutta.h
 * @brief Implementation of the classical fourth-order Runge-Kutta method (RK4).
 *
 * Provides numerical solvers for scalar ordinary differential equations (ODEs)
 * and systems of ODEs using the classical fourth-order Runge-Kutta method.
 *
 * @author Alberto Morcillo Sanz
 * @contact amorcillosanz@gmail.com
 * @github https://github.com/MorcilloSanz
 *
 * @copyright Copyright (c) 2026 Alberto Morcillo Sanz
 *
 * @license MIT License
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#pragma once

#include <vector>
#include <functional>

namespace rk
{

/**
 * @brief Implements the classical fourth-order Runge-Kutta method (RK4)
 *        for solving scalar ordinary differential equations (ODEs).
 *
 * The method approximates the solution of an ODE of the form:
 *      dy/dt = f(t, y)
 *
 * Given an initial value (t, y), the step() method computes an
 * approximation of the solution at t + h, where h is the step size.
 *
 * @tparam T Numeric type used for time, state and computations.
 */
template <typename T>
class RungeKutta {
public:
    /**
     * @brief Function type representing a scalar ODE.
     *
     * @param t Current time.
     * @param y Current state value.
     * @return Derivative of y with respect to t.
     */
    using Function = std::function<T(T, T)>;

private:
    /** @brief Step size used by the numerical integration method. */
    T h;

    /** @brief ODE function defining the derivative dy/dt = f(t, y). */
    Function f;

public:
    /**
     * @brief Constructs a Runge-Kutta solver for a scalar ODE.
     *
     * @param _f Function defining the ODE derivative.
     * @param _h Integration step size.
     */
    RungeKutta(const Function& _f, T _h);

    /** @brief Default destructor. */
    ~RungeKutta() = default;

public:
    /**
     * @brief Advances the solution of the ODE by one integration step.
     *
     * Uses the classical fourth-order Runge-Kutta method to estimate
     * the solution at t + h.
     *
     * @param t Current time.
     * @param y Current state value.
     * @return Estimated state value at t + h.
     */
    T step(T t, T y) const;
};

/**
 * @brief Implements the classical fourth-order Runge-Kutta method (RK4)
 *        for solving systems of ordinary differential equations.
 *
 * The system is represented as:
 *
 *      dr/dt = F(t, r)
 *
 * where r is a vector containing the state variables and F is a vector
 * of functions, each defining the derivative of one state variable.
 *
 * All equations are evaluated using the same state vector at each
 * intermediate Runge-Kutta stage.
 *
 * @tparam T Numeric type used for time, state values and computations.
 */
template <typename T>
class RungeKuttaSystem {
public:
    /**
     * @brief Function type representing one equation of an ODE system.
     *
     * Each function receives the current time and the entire state vector,
     * and returns the derivative of one component of the system.
     *
     * @param t Current time.
     * @param r Current state vector.
     * @return Derivative of the corresponding state variable.
     */
    using Function = std::function<T(T, const std::vector<T>&)>;

private:
    /** @brief Integration step size. */
    T h;

    /**
     * @brief Collection of functions defining the ODE system.
     *
     * Each function computes the derivative of one component of the
     * state vector.
     */
    std::vector<Function> functions;

public:
    /**
     * @brief Constructs a Runge-Kutta solver for an ODE system.
     *
     * @param _functions Vector of functions defining the system equations.
     * @param _h Integration step size.
     */
    RungeKuttaSystem(const std::vector<Function>& _functions, T _h);

    /** @brief Default destructor. */
    ~RungeKuttaSystem() = default;

private:
    /**
     * @brief Computes the first Runge-Kutta stage (k1).
     *
     * Evaluates all system equations at the current time and state.
     *
     * @param t Current time.
     * @param r Current state vector.
     * @return Vector containing the first Runge-Kutta stage.
     */
    std::vector<T> computeK1(T t, const std::vector<T>& r) const;

    /**
     * @brief Computes the second Runge-Kutta stage (k2).
     *
     * Evaluates the system at t + h/2 using the state estimated
     * from the first stage.
     *
     * @param t Current time.
     * @param r Current state vector.
     * @param k1 First Runge-Kutta stage.
     * @return Vector containing the second Runge-Kutta stage.
     */
    std::vector<T> computeK2(T t, const std::vector<T>& r, const std::vector<T>& k1) const;

    /**
     * @brief Computes the third Runge-Kutta stage (k3).
     *
     * Evaluates the system at t + h/2 using the state estimated
     * from the second stage.
     *
     * @param t Current time.
     * @param r Current state vector.
     * @param k2 Second Runge-Kutta stage.
     * @return Vector containing the third Runge-Kutta stage.
     */
    std::vector<T> computeK3(T t, const std::vector<T>& r, const std::vector<T>& k2) const;

    /**
     * @brief Computes the fourth Runge-Kutta stage (k4).
     *
     * Evaluates the system at t + h using the state estimated
     * from the third stage.
     *
     * @param t Current time.
     * @param r Current state vector.
     * @param k3 Third Runge-Kutta stage.
     * @return Vector containing the fourth Runge-Kutta stage.
     */
    std::vector<T> computeK4(T t, const std::vector<T>& r, const std::vector<T>& k3) const;

public:
    /**
     * @brief Advances the ODE system by one integration step.
     *
     * Uses the classical fourth-order Runge-Kutta method to compute
     * an approximation of the state vector at t + h.
     *
     * @param t Current time.
     * @param r Current state vector.
     * @return Estimated state vector at t + h.
     */
    std::vector<T> step(T t, const std::vector<T>& r) const;
};

}