#include "auxiliary.hpp"

namespace algo::seq
{
    template<typename T, unsigned long long int N>
    void insertion_sort(T (&a)[N], bool nonincrease=false)
    {
        T key {};
        int i {};
        if (nonincrease) {
            for (int j = 1; j < N; ++j) {
                key = a[j];
                i = j - 1;
                while (i>-1 && a[i]<key) {
                    a[i + 1] = a[i];
                    --i;
                }
                a[i + 1] = key;
            }
        }
        else {
            for (int j = 1; j < N; ++j) {
                key = a[j];
                i = j - 1;
                while (i>-1 && a[i]>key) {
                    a[i + 1] = a[i];
                    --i;
                }
                a[i + 1] = key;
            }
        }
    }

    template<typename T, unsigned long long int N>
    int linear_search(T (&a)[N], T v)
    {
        for (int i = 0; i < N; ++i)
            if (v == a[i])
                return i;
        return -1;
    }

    template<typename T, unsigned long long int N>
    void selection_sort(T (&a)[N], bool nonincrease=false)
    {
        int j {};
        if (nonincrease) {
            int largest {};
            for (int i = 0; i < N-1; ++i) {
                largest = i;
                for (j = i + 1; j < N; ++j)
                    if (a[j] > a[largest])
                        largest = j;
                aux::exchange(a[i], a[largest]);
            }
        }
        else {
            int smallest {};
            for (int i = 0; i < N-1; ++i) {
                smallest = i;
                for (j = i + 1; j < N; ++j)
                    if (a[j] < a[smallest])
                        smallest = j;
                aux::exchange(a[i], a[smallest]);
            }
        }
    }

    template<typename T, unsigned long long int N>
    void merge_sort(T (&a)[N], const int p, const int r, const bool nonincrease=false)
    {
        if (p < r) {
            const int q = (p + r) / 2;
            merge_sort(a, p, q, nonincrease);
            merge_sort(a, q+1, r, nonincrease);
            aux::merge(a, p, q, r, nonincrease);
        }
    }

    template<typename T, unsigned long long int N>
    void merge_sort(T (&a)[N], const bool nonincrease=false)
    {
        merge_sort(a, 0, N-1, nonincrease);
    }

    template<typename T, unsigned long long int N>
    int iterative_binary_search(T (&a)[N], T x, int low=0, int high=N-1)
    {
        int mid {};
        while (low <= high) {
            mid = (low + high) / 2;
            if (x == a[mid])
                return mid;
            else if (x > a[mid])
                low = mid + 1;
            else
                high = mid - 1;
        }
        return -1;
    }

    template<typename T, unsigned long long int N>
    int recursive_binary_search(T (&a)[N], T x, int low=0, int high=N-1)
    {
        if (low > high)
            return -1;
        int mid = (low + high) / 2;
        if (x == a[mid])
            return mid;
        else if (x > a[mid])
            return recursive_binary_search(a, x, mid+1, high);
        else
            return recursive_binary_search(a, x, low, mid-1);
    }

    template<typename T, unsigned long long int N>
    void bubble_sort(T (&a)[N], const bool nonincrease=false)
    {
        int j {};
        if (nonincrease) {
            for (int i = 0; i < N-1; ++i)
                for (j = N - 1; j > i; --j)
                    if (a[j] > a[j - 1])
                        aux::exchange(a[j], a[j - 1]);
        }
        else {
            for (int i = 0; i < N-1; ++i)
                for (j = N - 1; j > i; --j)
                    if (a[j] < a[j - 1])
                        aux::exchange(a[j], a[j - 1]);
        }
    }

    template<typename T, unsigned long long int N>
    int inv(T (&a)[N])
    {
        int j {};
        int inversions = 0;
        for (int i = 0; i < N-1; ++i)
            for (j = i + 1; j < N; ++j)
                if (a[i] > a[j])
                    ++inversions;
        return inversions;
    }
}