#include <iostream>
#include "rational.hpp"

int main() {
    rational a;
    rational r = 3;
    rational q(-2, 3);
    rational t = q;

    a.print();
    r.print();
    q.print();
    t.print();
}