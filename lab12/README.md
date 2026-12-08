# Языки программирования
## Лабораторная работа 12

**Первые шесть заданий требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя скрытыми полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Добавьте в класс инициализирующий
конструктор. Найдите размер одного объекта этого класса с
использованием* **sizeof**.

#### Решенеие

Объект box в стеке хранится как набор данных. На типичной 64-битной платформе sizeof(box) будет 24 байта: три поля double по 8 байт.

### Задание 2 **(2)**

*Добавьте в класс методы для вычисления объема коробки и
площади поверхности всех граней. Напишите программу, тестирующую
работу методов. Проверьте, изменился ли размер одного объекта этого
класса. Объясните результат*

#### Решенеие
После добавления методов размер объекта не изменился. Методы не хранятся внутри каждого объекта: они лежат в памяти кода, а метод получает указатель this на объект.

### Задание 3 **(2)**

*Создайте два объекта* **x** *и* **y** *класса* **box** *в куче. Напишите
программу, для проверки работы методов, которая будет использовать
оба объекта. Не забывайте, что объекты созданные в куче следует
освобождать.*

*В отчет запишите отличия программы на С++ от аналогичной программы на Java.*

#### Решенеие

Объекты в куче создаются через new, доступ — через ->, удаляются через delete.

Отличие от Java: в C++ объекты в куче нужно удалять вручную; в Java — сборка мусора, доступ через ., нет delete.

### Задание 4 **(2)**

*Добавьте в класс одно статическое поле и метод для вывода
адресов всех четырех полей. Создайте три объекта этого класса в
куче, в статической памяти и на стеке. Выведите адреса полей.
Объясните результат.*

#### Решенеие
Поля объекта расположены последовательно с фиксированными смещениями. Статическое поле counter не входит в объект и имеет один адрес для всех объектов. Объекты в heap, static и stack находятся в разных областях памяти.

### Задание 5 **(2)**

*Напишите программу, которая продемонстрирует разницу между
присваиванием* ```x=y``` *и* ```*x=*y```.

#### Решенеие
```
#include <iostream>
using namespace std;

class box {
public:
    double length, width, height;

    box(double l = 0, double w = 0, double h = 0)
        : length(l), width(w), height(h) {}

    double volume() const {
        return length * width * height;
    }
};

int main() {
    box a(1, 2, 3);
    box b(4, 5, 6);

    box* x = &a;
    box* y = &b;

    cout << "a.volume = " << a.volume() << "\n";
    cout << "b.volume = " << b.volume() << "\n";

    x = y;

    cout << "x = " << x << ", y = " << y << "\n";
    cout << "a.volume = " << a.volume() << "\n";
    cout << "b.volume = " << b.volume() << "\n";

    x = &a;
    y = &b;
    *x = *y;

    cout << "x = " << x << ", y = " << y << "\n";
    cout << "a.volume = " << a.volume() << "\n";
    cout << "b.volume = " << b.volume() << "\n";

    return 0;
}
```
* x = y копирует только адрес: x начинает указывать на тот же объект, что и y.
* *x = *y копирует значения полей одного объекта в другой.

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

#### Решенеие
```
#include <iostream>
using namespace std;

class rational {
private:
    long long nom;
    unsigned long long denom;

public:
    // по умолчанию 0/1
    rational() : nom(0), denom(1) {}

    // rational r = 3;
    rational(long long n) : nom(n), denom(1) {}

    // rational r(-2, 3);
    rational(long long n, unsigned long long d) : nom(n), denom(d) {}

    // rational t = r;
    rational(const rational&) = default;

    void print() const {
        cout << nom << "/" << denom << "\n";
    }
};

int main() {
    rational a;        // 0/1
    rational r = 3;    // 3/1
    rational q(-2, 3); // -2/3
    rational t = q;    // копия q

    a.print();
    r.print();
    q.print();
    t.print();

    return 0;
}
```

### Задание 7 **(2)**

*Напишите программу на Python в которой будет определяться
класс* **Point** *с двумя полями* **x** *и* **y**. *Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
точки.*

*Напишите программу для проверки работы методов.*

*Выведите словарь полей объекта и ссылку на класс объекта, используя*
**__dict__** *и* **__class__**.

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

#### Решенеие
* объект в Python хранит свои уникальные поля в личном словаре dict, а за общими данными (count) и методами обращается по ссылке class к словарю класса Point. 
* Сам класс Point при этом также является объектом, созданным метаклассом type.

### Задание 8 **(2)**

*Напишите программу на Python в которой будет определяться класс*
**Rectangle** *с двумя полями типа* **Point**. *Точки задают левый верхний
и правый нижний угол прямоугольника. Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
прямоугольника.* 

*Напишите программу для проверки работы методов.*

#### Решенеие

В Python экземпляр хранит собственные атрибуты в словаре __dict__. Методы и общие данные хранятся в классе. Сам класс — тоже объект, созданный метаклассом type.

### Задание 9 **(2)**

*Добавьте в класс функцию для вычисления площади
прямоугольника. Функцию следует добавить не в момент
определения класса, а в процессе работы программы.*

*Проверьте работоспособность функции.*

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

#### Решенеие
```
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"Point({self.x}, {self.y})"


class Rectangle:
    def __init__(self, p1, p2):
        # p1 — левый верхний угол, p2 — правый нижний
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return f"Rectangle({self.p1}, {self.p2})"


r = Rectangle(Point(0, 0), Point(3, 4))
print(r)
```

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

#### Решенеие
```
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"Point({self.x}, {self.y})"


class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return f"Rectangle({self.p1}, {self.p2})"


def rectangle_area(self):
    return abs((self.p2.x - self.p1.x) * (self.p2.y - self.p1.y))


# Добавляем метод уже после создания класса
Rectangle.area = rectangle_area

r = Rectangle(Point(0, 0), Point(3, 4))
print(r)
print("Площадь:", r.area())
```

В Python класс можно изменять во время выполнения: метод можно добавить в класс после его определения. Экземпляры сразу получают доступ к новому методу через класс.

## Дополнительные задания

### Задание 1 **(20)**

*Напишите на языке С++ класс* **matrix** для работы с матрицами квадратного вида. Напишите методы для нахождения 
определителя матрицы, для сложения и умножения матриц, для умножения матрицы на число.

#### Решенеие

```
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <iomanip>

using namespace std;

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
        if (size < 0) throw invalid_argument("negative size");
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
            throw invalid_argument("size mismatch in operator+");

        matrix res(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                res.data[i][j] = data[i][j] + other.data[i][j];
        return res;
    }

    matrix operator*(const matrix& other) const {
        if (n != other.n)
            throw invalid_argument("size mismatch in operator*");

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
                if (fabs(a.data[row][col]) > fabs(a.data[pivot][col]))
                    pivot = row;

            if (fabs(a.data[pivot][col]) < eps)
                return 0.0;

            if (pivot != col) {
                swap(a.data[pivot], a.data[col]);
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
                cout << setw(10) << data[i][j] << " ";
            cout << "\n";
        }
    }
};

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
