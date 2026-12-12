#include <cmath>
#include "sequence.hpp"
#include <stdexcept>

namespace algo
{
    unsigned long long int factorial(int n)
    {
        if (n < 0)
            throw std::runtime_error("Negative numbers are not allowed");
        if (n == 0)
            return 1;
        return n*factorial(n - 1);    // if n > 0
    }

    unsigned long long int fibonacci(int i)
    {
        if (i < 0)
            throw std::runtime_error("Negative numbers are not allowed");
        long double phi = (1 + std::sqrt(5)) / 2;
        long double phi_cap = (1 - std::sqrt(5)) / 2;
        return (std::pow(phi, i) - std::pow(phi_cap, i))/std::sqrt(5);
    }
}