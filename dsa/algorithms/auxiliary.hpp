#include <limits>

namespace algo::aux
{
    template<typename T>
    void exchange(T& first, T& second)
    {
        T temporary = first;
        first = second;
        second = temporary;
    }

    template<typename T, unsigned int N>
    void merge(T (&a)[N], const int p, const int q, const int r, const bool nonincrease)
    {
        unsigned int n1 = q - p + 1;
        unsigned int n2 = r - (q+1) + 1;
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

    template<typename T>
    struct Triple {
        int low;
        int high;
        T sum;
    };

    template<typename T, unsigned int N>
    Triple<T> find_max_crossing_subarray(const T (&a)[N], const int low, const int mid, const int high)
    {
        T left_sum = std::numeric_limits<T>::min();
        T sum {};    // sum = 0
        int max_left {};
        for (int i = mid; i > low-1; --i) {    // for i = mid downto low
            sum += a[i];
            if (sum > left_sum) {
                left_sum = sum;
                max_left = i;
            }
        }
        T right_sum = std::numeric_limits<T>::min();
        sum = T(0);    // sum = 0
        int max_right {};
        for (int j = mid + 1; j < high+1; ++j) {    // for j = mid + 1 to high
            sum += a[j];
            if (sum > right_sum) {
                right_sum = sum;
                max_right = j;
            }
        }
        return {max_left, max_right, left_sum+right_sum};
    }
}