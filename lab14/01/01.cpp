#include <iostream>
#include <string>
#include <complex>

template <typename  T>
T _abs (const T x) {
    if (x < T()) {
        return -x;
    } else {
        return x;
    }
}

template <typename T>
T min(const T x, const T y) {
    return x;
}


template <typename  T>
int _sign(const T x) {
    if (x < T()) {
        return -1;
    } else if (T() < x) ({
        return 1;
    } else {
        return 0;
    }
}


int main() {
    int x =-3;
    double y = -2.8;
    std::complex z = {-3.0,05};
    std::string s = "hello word";
    std::cout << _abs(x) << std::endl;
    std::cout << _abs(y) <<std::endl;


    std::cout << min(x,10) << std::endl;
    //_min(2,3.5)

    return 0;
}
