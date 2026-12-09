#include "extbox.hpp"

int main() {

    box *x = new box (10, 8, 5);
    box *y = new extbox ( 10,8,5,2);

    std::cout << x << sizeof(*x) << std::endl;
    x->addr();
    std::cout << y << sizeof(*y) << std::endl;
    y->addr();
    std::cout << x->volume << std::endl;
    std::cout << y->volume << std::endl;
    delete x;
    delete y;
    return 0;
}
