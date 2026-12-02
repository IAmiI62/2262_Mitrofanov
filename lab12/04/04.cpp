#include <iostream>
#include "box.hpp"

box b(10, 8, 5);

int main() {
    box a(10, 8, 5);
    std::cout <<"object size = " << sizeof(a) << std::endl;
    box *c = new box (10, 8, 5);
    a.addr();
    b.addr();
    c ->addr();
    delete c;
    return 0;
}
