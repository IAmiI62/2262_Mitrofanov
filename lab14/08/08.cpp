#include <iostream>
#include <vector>
#include <string>

template <typename T>
class numerator {
private:
    int id;
    T value;

public:
    static int count;

    numerator(T val) : id(count++), value(val) {}

    int getid() const { return id; }
    T getval() const { return value; }
    void setval(T val) { value = val; }
};

template <typename T>
int numerator<T>::count = 0;

int main() {
    numerator x = 10, y = 20;
    std::cout << "x " << x.getid() << " " << x.getval() << std::endl;
    std::cout << "y " << y.getid() << " " << y.getval() << std::endl;

    std::vector<numerator<int>> v = {5, 4, 3, 2, 1};
    for (int i = 0; i < v.size(); ++i) {
        std::cout << "v[" << i << "] " << v[i].getid() << " " << v[i].getval() << std::endl;
    }

    numerator a = 1.5, b = 2.5;
    std::cout << "a " << a.getid() << " " << a.getval() << std::endl;
    std::cout << "b " << b.getid() << " " << b.getval() << std::endl;

    numerator c1 = 'A', c2 = 'B';
    std::cout << "c1 " << c1.getid() << " " << c1.getval() << std::endl;
    std::cout << "c2 " << c2.getid() << " " << c2.getval() << std::endl;

    return 0;
}
