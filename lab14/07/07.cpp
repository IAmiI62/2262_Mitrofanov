#include <iostream>

template <int N, typename T>
constexpr __attribute__((always_inline)) T ipow(T x) {
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N / 2>(x * x);
    else
        return ipow<N / 2>(x * x) * x;
}

template <typename T>
constexpr inline T ipow(int N, T x) {
    if (N == 1)
        return x;
    else if (N % 2 == 0)
        return ipow(N / 2, x * x);
    else
        return ipow(N / 2, x * x) * x;
}

int main() {
    double base = 2.0;

    double res1 = ipow<10>(base);
    std::cout << "Template N (2^10): " << res1 << std::endl;

    int n;
    std::cout << "degree N (>= 1): ";
    std::cin >> n;

    double res2 = ipow(n, base);
    std::cout << "Runtime N (2^" << n << "): " << res2 << std::endl;

    return 0;
}
