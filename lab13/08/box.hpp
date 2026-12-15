#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
    static int count;
public:
    box(double l, double w, double h) : length(l), width(w), height(h) {
        count++;
    }
    virtual ~box() {}
    virtual double volume();
    double surface();
    void addr();
    virtual void print();
};

int box::count = 0;

double box::volume() {
    return length * width * height;
}

double box::surface() {
    return 2 * (length * width + length * height + width * height);
}

void box::print() {
    std::cout << "length = " << length << ", width = " << width << ", height = " << height << std::endl;
}

void box::addr() {
    std::cout << "object " << this << "----" << this + 1 << std::endl;
    std::cout << "length " << &length << std::endl;
    std::cout << "width  " << &width << std::endl;
    std::cout << "height " << &height << std::endl;
    std::cout << "count  " << &count << std::endl;
    std::cout << "---------------- " << std::endl;
}
