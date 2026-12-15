#pragma once
#include "extbox.hpp"
#include "contents.hpp"

class package : public extbox, public contents {
public:
    package(double len, double wid, double hei, double thick, double p, bool f) :
        extbox(len, wid, hei, thick), contents(p, f) {
    }
    double delivery_price() override;
    void addr();
};

double package::delivery_price() {
    return contents::delivery_price() + box::volume() * 0.5;
}

void package::addr() {
    std::cout << "=== package object " << this << " ---- " << this + 1 << " ===" << std::endl;
    extbox::addr();
    contents::addr();
}
