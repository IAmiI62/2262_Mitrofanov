#include <iostream>
#include "box.hpp"

void show(box* x, box* y) {
    std::cout << "x " << x << " volume " << x->volume() << std::endl;
    std::cout << "y " << y << " volume " << y->volume() << std::endl;
}

int main() {
    box* x = new box(1, 2, 3);
    box* y = new box(4, 5, 6);
    show(x, y);

    box* old = x;        // иначе первый объект потеряется
    x = y;
    std::cout << "x = y" << std::endl;
    show(x, y);

    x = old;
    *x = *y;
    std::cout << "*x = *y" << std::endl;
    show(x, y);

    delete x;
    delete y;
}