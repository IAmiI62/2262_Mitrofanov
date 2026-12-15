#include "package.hpp"

int main() {
    package p_stack(10, 8, 5, 1, 1000.0, true);
    package *p_heap = new package(12, 10, 6, 2, 2500.0, false);

    std::cout << "Stack package size: " << sizeof(p_stack) << std::endl;
    p_stack.addr();
    std::cout << "Delivery price (stack): " << p_stack.delivery_price() << std::endl << std::endl;

    std::cout << "Heap package size: " << sizeof(*p_heap) << std::endl;
    p_heap->addr();
    std::cout << "Delivery price (heap): " << p_heap->delivery_price() << std::endl << std::endl;

    box *b_ptr = p_heap;
    extbox *eb_ptr = p_heap;
    contents *c_ptr = p_heap;

    std::cout << "package*  address: " << p_heap << std::endl;
    std::cout << "box*      address: " << b_ptr << std::endl;
    std::cout << "extbox*   address: " << eb_ptr << std::endl;
    std::cout << "contents* address: " << c_ptr << std::endl;

    delete p_heap;
    return 0;
}
