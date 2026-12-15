#include <iostream>
#include <vector>
#include <windows.h>
#include "package.hpp"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::vector<box*> items = {
        new box(10, 8, 5),
        new extbox(10, 8, 5, 1),
        new package(12, 10, 6, 2, 1500.0, true),
        new box(4, 3, 2),
        new package(20, 15, 10, 2, 3000.0, false),
        new extbox(8, 6, 4, 1),
        new package(5, 5, 5, 1, 500.0, true)
    };

    int count_box = 0;
    int count_extbox = 0;
    int count_package = 0;

    for (box* ptr : items) {
        if (dynamic_cast<package*>(ptr) != nullptr) {
            count_package++;
        } else if (dynamic_cast<extbox*>(ptr) != nullptr) {
            count_extbox++;
        } else {
            count_box++;
        }
    }

    std::cout << "Количество объектов box:     " << count_box << std::endl;
    std::cout << "Количество объектов extbox:  " << count_extbox << std::endl;
    std::cout << "Количество объектов package: " << count_package << std::endl;


    for (box* ptr : items) {
        delete ptr;
    }

    return 0;
}
