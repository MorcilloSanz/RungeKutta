#include "rungekutta.h"

namespace rk
{

template <typename T>
RungeKutta<T>::RungeKutta(const Function& _f, T _h) 
    : f(_f), h(_h) { 
}

template <typename T>
T RungeKutta<T>::step(T t, T y) const {

    T k1 = f(t, y);
    T k2 = f(t + h / 2, y + k1 * h / 2);
    T k3 = f(t + h / 2, y + k2 * h / 2);
    T k4 = f(t + h, y + h * k3);

    return y + h * (k1 + 2 * k2 + 2 * k3 + k4) / 6;
}

template <typename T>
RungeKuttaSystem<T>::RungeKuttaSystem(const std::vector<Function>& _functions, T _h)
    : functions(_functions), h(_h) {
}

template <typename T>
std::vector<T> RungeKuttaSystem<T>::computeK1(T t, const std::vector<T>& r) const {
        
    std::vector<T> k1(r.size());

    for(int i = 0; i < r.size(); i ++)
        k1[i] = functions[i](t, r);
    
    return k1;
}

template <typename T>
std::vector<T> RungeKuttaSystem<T>::computeK2(T t, const std::vector<T>& r, const std::vector<T>& k1) const {

    std::vector<T> k2(r.size());

    std::vector<T> rMiddle(r.size());
    for(int i = 0; i < r.size(); i ++)
        rMiddle[i] = r[i] + k1[i] * h / 2;
    
    for(int i = 0; i < r.size(); i ++)
        k2[i] = functions[i](t + h / 2, rMiddle);

    return k2;
}

template <typename T>
std::vector<T> RungeKuttaSystem<T>::computeK3(T t, const std::vector<T>& r, const std::vector<T>& k2) const {
    return computeK2(t, r, k2);
}

template <typename T>
std::vector<T> RungeKuttaSystem<T>::computeK4(T t, const std::vector<T>& r, const std::vector<T>& k3) const {
    
    std::vector<T> k4(r.size());

    std::vector<T> rMiddle(r.size());
    for(int i = 0; i < r.size(); i ++)
        rMiddle[i] = r[i] + k3[i] * h;
    
    for(int i = 0; i < r.size(); i ++)
        k4[i] = functions[i](t + h, rMiddle);

    return k4;
}

template <typename T>
std::vector<T> RungeKuttaSystem<T>::step(T t, const std::vector<T>& r) const {

    std::vector<T> rPrime(r);

    std::vector<T> k1 = computeK1(t, r);    
    std::vector<T> k2 = computeK2(t, r, k1);
    std::vector<T> k3 = computeK3(t, r, k2);
    std::vector<T> k4 = computeK4(t, r, k3);

    for(int i = 0; i < r.size(); i ++)
        rPrime[i] = r[i] + h * (k1[i] + 2 * k2[i] + 2 * k3[i] + k4[i]) / 6;
    
    return rPrime;
}

template class RungeKutta<float>;
template class RungeKutta<double>;
template class RungeKutta<long double>;
 
template class RungeKuttaSystem<float>;
template class RungeKuttaSystem<double>;
template class RungeKuttaSystem<long double>;

}