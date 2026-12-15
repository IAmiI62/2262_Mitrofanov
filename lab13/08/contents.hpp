#pragma once
#include <iostream>

class contents {
protected:
    double price;
    bool fragility;
public:
    contents(double p, bool f) : price(p), fragility(f) {}
    virtual ~contents() {}
    virtual double delivery_price();
    void addr();
};

double contents::delivery_price() {
    return price * (fragility ? 0.15 : 0.05);
}

void contents::addr() {
    std::cout << "object " << this << "----" << this + 1 << std::endl;
    std::cout << "price     " << &price << std::endl;
    std::cout << "fragility " << &fragility << std::endl;
    std::cout << "---------------- " << std::endl;
}
