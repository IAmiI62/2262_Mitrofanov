#include "extbox.hpp"

int main () {
    box a(10, 8, 5, 2);
    a.print();
    a.addr();
    std::cout << "volume = "a.volume() << std::endl;

    std::cout << "box method " << std::endl;
    a.print();
    a.addr();
    std::cout << "volume = "a.box::volume() << std::endl;
    return 0;
}
