#include <iostream>
#include <string>

// Аналог интерфейса Printable
class Printable {
public:
    virtual void print() const = 0;
    virtual ~Printable() = default;
};

// Аналог интерфейса Discountable
class Discountable {
public:
    virtual double getDiscountPrice(double percent) const = 0;
    virtual ~Discountable() = default;
};

// Класс реализует оба "интерфейса" через множественное наследование
class Product : public Printable, public Discountable {
private:
    std::string name;
    double price;

public:
    Product(const std::string& name, double price) : name(name), price(price) {}

    void print() const override {
        std::cout << "Product: " << name << ", price: " << price << std::endl;
    }

    double getDiscountPrice(double percent) const override {
        return price * (1.0 - percent / 100.0);
    }
};

int main() {
    Product* item = new Product("Laptop", 1000.0);

    // Работа с объектом через указатели на разные базовые "интерфейсы"
    Printable* p = item;
    Discountable* d = item; // Адрес сдвинется на размер vptr первого интерфейса (+8 байт)

    p->print();
    std::cout << "With 15% discount: " << d->getDiscountPrice(15) << std::endl;

    delete item;
    return 0;
}
