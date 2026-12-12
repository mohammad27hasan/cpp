#include <limits>

namespace aux
{
    template<typename T>
    void exchange(T& first, T& second)
    {
        T temporary = first;
        first = second;
        second = temporary;
    }

    template<typename T, unsigned long long int N>
    void merge(T (&a)[N], const int p, const int q, const int r, const bool nonincrease)
    {
        unsigned long long int n1 = q - p + 1;
        unsigned long long int n2 = r - (q+1) + 1;
        T left[n1 + 1];
        T right[n2 + 1];
        int i = 0;
        for ( ; i < n1; ++i)
            left[i] = a[p + i];
        int j = 0;
        for ( ; j < n2; ++j)
            right[j] = a[q+1 + j];
        left[n1] = nonincrease ? std::numeric_limits<T>::min() : std::numeric_limits<T>::max();
        right[n2] = left[n1];
        i = 0;
        j = 0;
        if (nonincrease)
            for (int k = p; k < r+1; ++k)
                a[k] = left[i]>=right[j] ? left[i++] : right[j++];
        else
            for (int k = p; k < r+1; ++k)
                a[k] = left[i]<=right[j] ? left[i++] : right[j++];
    }
}