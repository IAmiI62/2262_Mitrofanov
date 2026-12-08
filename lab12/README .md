# Языки программирования
## Лабораторная работа 12

**Первые шесть заданий требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя скрытыми полями типа с плавающей
точкой:* **length**, **width**, **height**. *Добавьте в класс инициализирующий
конструктор. Найдите размер одного объекта этого класса с
использованием* **sizeof**.

#### Решение

Файл `box.hpp`:

```cpp
#pragma once
#include <iostream>

class box {
private:
    double length;
    double width;
    double height;
    inline static int count = 0;   // C++17
public:
    box(double l, double w, double h) : length(l), width(w), height(h) {
        count++;
    }
    double volume() const {
        return length * width * height;
    }
    double surface() const {
        return 2 * (length * width + length * height + width * height);
    }
    void addr() const {
        std::cout << "object " << this << "----" << this + 1 << std::endl;
        std::cout << "length " << &length << std::endl;
        std::cout << "width " << &width << std::endl;
        std::cout << "height " << &height << std::endl;
        std::cout << "count " << &count << std::endl;
        std::cout << "---------------- " << std::endl;
    }
};
```

Файл `task1.cpp`:

```cpp
#include <iostream>
#include "box.hpp"

int main() {
    std::cout << sizeof(box) << std::endl;
}
```

Результат: 24 байта, это три поля `double` по 8 байт. Статическое поле `count` (задание 4) в размер объекта не входит.

### Задание 2 **(2)**

*Добавьте в класс методы для вычисления объема коробки и
площади поверхности всех граней. Напишите программу, тестирующую
работу методов. Проверьте, изменился ли размер одного объекта этого
класса. Объясните результат*

#### Решение

Файл `task2.cpp`:

```cpp
#include <iostream>
#include "box.hpp"

int main() {
    box b(1, 2, 3);
    std::cout << "volume " << b.volume() << std::endl;
    std::cout << "surface " << b.surface() << std::endl;
    std::cout << "sizeof " << sizeof(b) << std::endl;
}
```

Результат: объем 6, площадь 22, размер остался 24 байта. Методы не хранятся в объекте: их код общий для всех объектов, а объект передается в метод через указатель `this`.

### Задание 3 **(2)**

*Создайте два объекта* **x** *и* **y** *класса* **box** *в куче. Напишите
программу, для проверки работы методов, которая будет использовать
оба объекта. Не забывайте, что объекты созданные в куче следует
освобождать.*

*В отчет запишите отличия программы на С++ от аналогичной программы на Java.*

#### Решение

Файл `task3.cpp`:

```cpp
#include <iostream>
#include "box.hpp"

int main() {
    box* x = new box(1, 2, 3);
    box* y = new box(4, 5, 6);

    std::cout << x->volume() << " " << x->surface() << std::endl;
    std::cout << y->volume() << " " << y->surface() << std::endl;

    delete x;
    delete y;
}
```

Отличия от Java:

* в C++ объект в куче освобождается вручную через `delete`, в Java это делает сборщик мусора;
* в C++ `x` является указателем и доступ идет через `->`, в Java это ссылка и доступ идет через `.`;
* в C++ объект можно создать и на стеке, в Java объекты классов создаются через `new` и размещаются в куче.

### Задание 4 **(2)**

*Добавьте в класс одно статическое поле и метод для вывода
адресов всех четырех полей. Создайте три объекта этого класса в
куче, в статической памяти и на стеке. Выведите адреса полей.
Объясните результат.*

#### Решение

Файл `task4.cpp`:

```cpp
#include "box.hpp"

box s(1, 1, 1);          // статическая память

int main() {
    box a(2, 2, 2);      // стек
    box* h = new box(3, 3, 3);   // куча

    s.addr();
    a.addr();
    h->addr();

    delete h;
}
```

Результат: поля каждого объекта идут подряд с шагом 8 байт. Адреса самих объектов сильно различаются, так как это разные области памяти. Адрес `count` у всех трех объектов один: статическое поле принадлежит классу, а не объекту.

### Задание 5 **(2)**

*Напишите программу, которая продемонстрирует разницу между
присваиванием* ```x=y``` *и* ```*x=*y```.

#### Решение

Файл `task5.cpp`:

```cpp
#include <iostream>
#include "box.hpp"

void show(box* x, box* y) {
    std::cout << "x " << x << " volume " << x->volume() << std::endl;
    std::cout << "y " << y << " volume " << y->volume() << std::endl;
}

int main() {
    box* x = new box(1, 2, 3);
    box* y = new box(4, 5, 6);
    show(x, y);

    box* old = x;        // иначе первый объект потеряется
    x = y;
    std::cout << "x = y" << std::endl;
    show(x, y);

    x = old;
    *x = *y;
    std::cout << "*x = *y" << std::endl;
    show(x, y);

    delete x;
    delete y;
}
```

* `x = y` копирует адрес: оба указателя смотрят на один объект, сами объекты не меняются.
* `*x = *y` копирует поля объекта `y` в объект `x`: адреса остаются разными, значения становятся одинаковыми.

### Задание 6 **(3)**

*Запишите класс* **rational** *(рациональное число, представленное в
виде дроби).*
```
class rational {
private :
    long long nom;
    unsigned long long denom;
};
```
*Добавьте в класс конструкторы так, чтобы:*

* *по умолчанию дробь инициализировалась как* ```0/1```;
* *работала инициализация* ```rational r = 3;```
* *работала инициализация* ```rational r(-2, 3);```
* *работала инициализация* ```rational t = r;```

#### Решение

Файл `rational.hpp`:

```cpp
#pragma once
#include <iostream>

class rational {
private:
    long long nom;
    unsigned long long denom;
public:
    rational() : nom(0), denom(1) {}
    rational(long long n) : nom(n), denom(1) {}
    rational(long long n, unsigned long long d) : nom(n), denom(d) {}
    rational(const rational&) = default;

    void print() const {
        std::cout << nom << "/" << denom << std::endl;
    }
};
```

Файл `task6.cpp`:

```cpp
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
```

Результат: `0/1`, `3/1`, `-2/3`, `-2/3`.

### Задание 7 **(2)**

*Напишите программу на Python в которой будет определяться
класс* **Point** *с двумя полями* **x** *и* **y**. *Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
точки.*

*Напишите программу для проверки работы методов.*

*Выведите словарь полей объекта и ссылку на класс объекта, используя*
**__dict__** *и* **__class__**.

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

#### Решение

Файл `point.py`:

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"Point({self.x}, {self.y})"


if __name__ == "__main__":
    p = Point(1, 2)
    print(p)
    print(p.__dict__)
    print(p.__class__)
```

Особенности объектной модели:

* поля объекта хранятся в его словаре `__dict__`;
* объект хранит ссылку на свой класс в `__class__`, методы ищутся в классе;
* поля не объявляются заранее, они появляются при присваивании в `__init__`.

### Задание 8 **(2)**

*Напишите программу на Python в которой будет определяться класс*
**Rectangle** *с двумя полями типа* **Point**. *Точки задают левый верхний
и правый нижний угол прямоугольника. Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
прямоугольника.* 

*Напишите программу для проверки работы методов.*

#### Решение

Файл `rectangle.py`:

```python
from point import Point


class Rectangle:
    def __init__(self, top_left, bottom_right):
        self.p1 = top_left
        self.p2 = bottom_right

    def __str__(self):
        return f"Rectangle({self.p1}, {self.p2})"


if __name__ == "__main__":
    r = Rectangle(Point(0, 4), Point(3, 0))
    print(r)
```

### Задание 9 **(2)**

*Добавьте в класс функцию для вычисления площади
прямоугольника. Функцию следует добавить не в момент
определения класса, а в процессе работы программы.*

*Проверьте работоспособность функции.*

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

#### Решение

Файл `task9.py`:

```python
from point import Point
from rectangle import Rectangle


def area(self):
    return abs((self.p2.x - self.p1.x) * (self.p2.y - self.p1.y))


r = Rectangle(Point(0, 4), Point(3, 0))
Rectangle.area = area
print(r.area())
```

Результат: 12. Класс можно изменять во время работы программы. Новый метод сразу доступен и тем объектам, которые созданы раньше, потому что метод ищется в классе в момент вызова.

### Задание 10 **(2)**

*Добавьте в программу класс* **Segment** *с двумя полями типа*
**Point**. *Точки задают концы отрезка. Класс должен содержать
конструктор, метод* **__str__** *для создания текстового представления
отрезка и метод* **length** *для нахождения длины отрезка.*

*Напишите программу для проверки работы методов.*

*Измените тип ранее созданного объекта класса* **Rectangle** *на* **Segment**.
*Объект должен создаваться с типом* **Rectangle**, *а после изменить тип
на* **Segment**.

*Проверьте работу методов до и после изменения типа.*

#### Решение

Файл `segment.py`:

```python
class Segment:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return f"Segment({self.p1}, {self.p2})"

    def length(self):
        return ((self.p2.x - self.p1.x) ** 2 + (self.p2.y - self.p1.y) ** 2) ** 0.5
```

Файл `task10.py`:

```python
from point import Point
from rectangle import Rectangle
from segment import Segment

s = Segment(Point(0, 0), Point(6, 8))
print(s, s.length())

r = Rectangle(Point(0, 4), Point(3, 0))
print(r, type(r).__name__)

r.__class__ = Segment
print(r, type(r).__name__)
print(r.length())
```

Результат: после замены `__class__` тот же объект стал отрезком с длиной 5. Поля `p1` и `p2` остались в `__dict__`, а методы берутся уже из класса `Segment`.

## Дополнительные задания

### Задание 1 **(20)**

*Напишите на языке С++ класс* **matrix** для работы с матрицами квадратного вида. Напишите методы для нахождения 
определителя матрицы, для сложения и умножения матриц, для умножения матрицы на число.

#### Решение

Файл `matrix.hpp`:

```cpp
#pragma once
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <iomanip>

class matrix {
private:
    int n;
    double** data;

    void clear() {
        if (data) {
            for (int i = 0; i < n; ++i)
                delete[] data[i];
            delete[] data;
            data = nullptr;
        }
        n = 0;
    }

public:
    matrix(int size = 0, double val = 0.0) {
        if (size < 0) throw std::invalid_argument("negative size");
        n = size;
        if (n == 0) {
            data = nullptr;
            return;
        }
        data = new double*[n];
        for (int i = 0; i < n; ++i) {
            data[i] = new double[n];
            for (int j = 0; j < n; ++j)
                data[i][j] = val;
        }
    }

    matrix(const matrix& other) {
        n = other.n;
        if (n == 0) {
            data = nullptr;
            return;
        }
        data = new double*[n];
        for (int i = 0; i < n; ++i) {
            data[i] = new double[n];
            for (int j = 0; j < n; ++j)
                data[i][j] = other.data[i][j];
        }
    }

    matrix& operator=(const matrix& other) {
        if (this == &other) return *this;
        clear();

        n = other.n;
        if (n == 0) {
            data = nullptr;
            return *this;
        }

        data = new double*[n];
        for (int i = 0; i < n; ++i) {
            data[i] = new double[n];
            for (int j = 0; j < n; ++j)
                data[i][j] = other.data[i][j];
        }
        return *this;
    }

    ~matrix() {
        clear();
    }

    int size() const { return n; }

    double* operator[](int i) { return data[i]; }
    const double* operator[](int i) const { return data[i]; }

    matrix operator+(const matrix& other) const {
        if (n != other.n)
            throw std::invalid_argument("size mismatch in operator+");

        matrix res(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                res.data[i][j] = data[i][j] + other.data[i][j];
        return res;
    }

    matrix operator*(const matrix& other) const {
        if (n != other.n)
            throw std::invalid_argument("size mismatch in operator*");

        matrix res(n, 0.0);
        for (int i = 0; i < n; ++i)
            for (int k = 0; k < n; ++k)
                for (int j = 0; j < n; ++j)
                    res.data[i][j] += data[i][k] * other.data[k][j];
        return res;
    }

    matrix operator*(double k) const {
        matrix res(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                res.data[i][j] = data[i][j] * k;
        return res;
    }

    friend matrix operator*(double k, const matrix& m) {
        return m * k;
    }

    double determinant() const {
        if (n == 0) return 1.0;

        matrix a(*this);
        double det = 1.0;
        const double eps = 1e-12;

        for (int col = 0; col < n; ++col) {
            int pivot = col;
            for (int row = col + 1; row < n; ++row)
                if (std::fabs(a.data[row][col]) > std::fabs(a.data[pivot][col]))
                    pivot = row;

            if (std::fabs(a.data[pivot][col]) < eps)
                return 0.0;

            if (pivot != col) {
                std::swap(a.data[pivot], a.data[col]);
                det = -det;
            }

            det *= a.data[col][col];

            for (int row = col + 1; row < n; ++row) {
                double factor = a.data[row][col] / a.data[col][col];
                for (int j = col; j < n; ++j)
                    a.data[row][j] -= factor * a.data[col][j];
            }
        }
        return det;
    }

    void print() const {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j)
                std::cout << std::setw(10) << data[i][j] << " ";
            std::cout << "\n";
        }
    }
};
```

Файл `matrix.cpp`:

```cpp
#include <iostream>
#include "matrix.hpp"
using namespace std;

int main() {
    matrix A(2), B(2);

    A[0][0] = 1; A[0][1] = 2;
    A[1][0] = 3; A[1][1] = 4;

    B[0][0] = 5; B[0][1] = 6;
    B[1][0] = 7; B[1][1] = 8;

    cout << "A =\n"; A.print();
    cout << "B =\n"; B.print();

    cout << "\nA + B =\n";
    (A + B).print();

    cout << "\nA * B =\n";
    (A * B).print();

    cout << "\nA * 2 =\n";
    (A * 2).print();

    cout << "\n2 * A =\n";
    (2.0 * A).print();

    cout << "\ndet(A) = " << A.determinant() << "\n";
    cout << "det(B) = " << B.determinant() << "\n";

    return 0;
}
```

* Сложение выполняется поэлементно, умножение по правилу «строка на столбец».
* Определитель считается методом Гаусса: матрица приводится к треугольной, диагональные элементы перемножаются, перестановка строк меняет знак.
* Память выделяется через `new`, поэтому нужны конструктор копирования, оператор присваивания и деструктор.
