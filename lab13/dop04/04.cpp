#include <iostream>

class A {
public:
    double a = 1.0;
};

class B : public A {
public:
    double b = 2.0;
};

class C : public A {
public:
    double c = 3.0;
};

class D : public B, public C {
public:
    double d = 4.0;

    void print_addr() {
        std::cout << "Object D address: " << this << " ---- " << this + 1 << std::endl;
        std::cout << "Size of D:        " << sizeof(D) << " bytes\n" << std::endl;

        std::cout << "B::a address:     " << &(B::a) << " (value = " << B::a << ")" << std::endl;
        std::cout << "B::b address:     " << &b      << " (value = " << b << ")" << std::endl;
        std::cout << "C::a address:     " << &(C::a) << " (value = " << C::a << ")" << std::endl;
        std::cout << "C::c address:     " << &c      << " (value = " << c << ")" << std::endl;
        std::cout << "D::d address:     " << &d      << " (value = " << d << ")" << std::endl;
    }
};

int main() {
    D obj;
    obj.print_addr();

    // Демонстрация дублирования поля 'a':
    // obj.a = 10; // ОШИБКА КОМПИЛЯЦИИ: неоднозначность (request for member 'a' is ambiguous)
    obj.B::a = 10.0;
    obj.C::a = 20.0;

    std::cout << "\nAfter modification:" << std::endl;
    std::cout << "obj.B::a = " << obj.B::a << ", obj.C::a = " << obj.C::a << std::endl;

    return 0;
}
