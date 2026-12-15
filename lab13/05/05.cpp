#include "extbox.hpp"

int main() {
    box a(10, 8, 5);
    extbox b(10, 8, 5, 2);
    box *x = new box(10, 8, 5);
    box *y = new extbox(10, 8, 5, 2);

    std::cout << &a << " " << sizeof(a) << std::endl;
    a.addr();
    std::cout << &b << " " << sizeof(b) << std::endl;
    b.addr();
    std::cout << x << " " << sizeof(*x) << std::endl;
    x->addr();
    std::cout << y << " " << sizeof(*y) << std::endl;
    y->addr();

    std::cout << a.volume() << std::endl;
    std::cout << b.volume() << std::endl;
    std::cout << x->volume() << std::endl;
    std::cout << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
