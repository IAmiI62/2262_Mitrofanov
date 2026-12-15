#include <vector>
#include <algorithm>
#include "extbox.hpp"

int main() {
    std::vector<box*> boxes = {
        new box(10, 8, 5),
        new extbox(10, 8, 5, 2),
        new box(4, 3, 2),
        new extbox(12, 10, 8, 1),
        new box(5, 5, 5),
        new extbox(8, 6, 4, 1),
        new box(2, 3, 4),
        new extbox(20, 15, 10, 2)
    };

    std::sort(boxes.begin(), boxes.end(), [](box* a, box* b) {
        return a->volume() < b->volume();
    });

    for (box* b : boxes) {
        b->print();
        std::cout << "volume = " << b->volume() << std::endl;
        std::cout << "----------------" << std::endl;
    }

    for (box* b : boxes) {
        delete b;
    }

    return 0;
}
