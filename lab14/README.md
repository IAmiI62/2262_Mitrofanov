# Языки программирования
## Лабораторная работа 14


### Задание 1 **(2)**

*Напишите шаблонные функции для нахождения модуля числа*
```T abs(T x)```, *минимума из двух чисел* ```T min(T x,T y)```, *знака числа*
```int sign(T x)```. 

*Напишите программу для проверки работы каждой из
функций со значениями типов* **int** и **double**
*Ответьте на вопросы по написанным программам.*
* *Сколько функций abs будет в исполняемом коде? Обоснуйте ответ.*
* *Какие требования к типам предъявляет каждая из написанных вами функций?*

#### Решение
Сколько abs в коде: столько, сколько разных типов T реально инстанциировано (в примере — 2: для int и double). Шаблон — не функция, код генерируется только при вызове под конкретный тип.
Требования к типам:
• _abs(T): конструктор по умолчанию T(), сравнение x < T(), унарный минус -x (и копирование/перемещение).
• min(T, T): сравнение y < x (или x < y), копирование/перемещение; в вызове оба аргумента должны приводить к одному T.
• _sign(T): конструктор по умолчанию T(), сравнения x < T() и T() < x.


### Задание 2 **(2)**

*Напишите шаблонную функцию*
```std:vector<T> filter(const std::vector<T> &V, P pred)``` 
*для создания нового вектора из значений, для которых выполняется некоторое условие. 
Условие задается* **callable** *объектом* **pred**.

*Проверьте работу функции на нескольких примерах с различными типами и предикатами.*

#### Решение

![Описание фото](02.png)

### Задание 3 **(2)**

*В чем ошибка следующей программы? Можно ли ее исправить?*
```
#include <iostream>
#include <tuple>
int main () {
    std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};
    for (int i = 0; i < 4; i++) {
        std::cout << std::get<i>(t);
    }
    return 0;
}
```
#### Решение

![Описание фото](03.png)

Ошибка: std::get<i>(t) требует индекс, известный на этапе компиляции (constexpr), а переменная цикла i вычисляется во время выполнения программы.
Исправление (C++17): распаковать кортеж через std::apply и вывести элементы выражением свертки:

### Задание 4 **(2)**

*В примере приведены четыре различных объявления вектора.*
*Три из них допустимы в С++, начиная со стандарта 2017 года. Два из
них допустимы, начиная со стандарта 2011 года. Объясните, чем
отличаются допустимые объявления от недопустимых.*
```
std::vector <int> v(100);
std::vector v(100);
std::vector <int> v(100, 0);
std::vector v(100, 0);
```
#### Решение

1. std::vector <int> v(100); и std::vector <int> v(100, 0); — допустимы начиная с C++11, так как тип элементов <int> указан явно.
2. std::vector v(100, 0); — допустимо начиная с C++17 благодаря автоматическому выводу аргументов шаблона класса (CTAD): компилятор выводит тип int из второго аргумента (0), задающего значение элементов.
3. std::vector v(100); — недопустимо ни в одном стандарте (ошибка компиляции): тип не указан явно, а единственный аргумент (100) задает только размер вектора, поэтому вывести тип элементов невозможно.

### Задание 5 **(3)**

*Напишите программу с использованием кортежей С++.*

*В файле input.txt в первой строке записано число* **n**, *и далее в* **2n**
*строках информационные записи о* **n** автомобилях. Каждая запись
состоит из двух строк: в первой строке записана марка автомобиля, во
второй строке через пробел три целых числа: год выпуска, пробег,
цена.*

*Требуется вывести в файл output.txt ту же информацию в таком же
формате, но все записи должны быть отсортированы по возрастанию
цены.*

*В ходе решения необходимо создать вектор из кортежей, упорядочить
его в нужном порядке и вывести ответ в файл. Для ввода и вывода
можно использовать потоки.*

*Ниже приведен пример использования потоков для ввода и вывода в файлы.*
```
#include <fstream>
#include <string>
int main () {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");
    std::string s;
    getline(in, s);
    out << s;  
    return 0;
}
```
#### Решение

![Описание фото](05.png)

* Файловые потоки. Вместо cin и cout используются std::ifstream и std::ofstream для чтения из input.txt и записи в output.txt.
*  Порядок полей в кортеже. Цена (price) поставлена на нулевое место (std::get<0>), чтобы std::sort автоматически сортировал вектор по возрастанию цены без написания своего компаратора.
* Чтение строк с пробелами. Конструкция std::getline(in >> std::ws, brand) очищает оставшийся перевод строки после чисел и корректно считывает марку из нескольких слов.
* Формат вывода. При записи в файл элементы кортежа извлекаются через std::get<индекс>() в исходном порядке: сначала марка, затем год, пробег и цена.

### Задание 6 **(3)**

*Напишите шаблонную функцию*
```auto range(const T &container)``` *для нахождения размаха ряда
чисел в произвольном контейнере.* 

*Размахом называется разность
между максимальным и минимальным значением.*

*Проверьте ее
работу с контейнерами* **list**, **vector**, **set** *и типами* **int** *и* **double**.
```
#include <iostream>
#include <vector>
#include <set>
#include <list>
int main () {
    std::vector v1 ={1, 2, 3, 4, 5};
    std::vector v2 ={1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range(v1) << ' ' << range(v2) << std::endl;
    std::set s1 ={1 , 2, 3 , 4, 5};
    std::set s2 ={1.1 , 2.2 , 3.3 , 4.4 , 5.5};
    std::cout << range (s1) << ' ' << range(s2) << std::endl;
    std::list l1 = {1, 2, 3, 4, 5};
    std::list l2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range (l1) << ' ' << range(l2) << std::endl;
    return 0;
}
```
#### Решение

![Описание фото](06.png)


### Задание 7 **(3)**

*Рассмотрите две следующие шаблонные функции.*

* *Есть ли различия в результатах их работы?*
* *Есть ли различия в способе выполнения?*
* *Чем вторая функция лучше первой?*
* *Чем первая функция лучше второй?*
* *Являются ли эти функции рекурсивными?*

*Напишите пример программы, использующий эти функции.
Обратите внимание, что* ```__attribute__((always_inline))``` *является
специфическим атрибутом компилятора gcc. Если вы используете
другой компилятор, то можно заменить этот атрибут на ключевое
слово* **inline**.
```
constexpr __attribute__(( always_inline )) T ipow(T x){
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N/2>(x*x);
    else
        return ipow<N/2>(x*x) * x ;
}
```
```
template < typename T>
constexpr inline T ipow (int N, T x){
    if (N == 1)
        return x;
     else if (N % 2 == 0)
        return ipow(N/2, x*x);
     else
        return ipow (N/2 , x*x) * x;
}
```
#### Решение
![Описание фото](07.png)


### Задание 8 **(3)**

*Запишите шаблонный класс* **numerator** *с одним шаблонным
параметром* **T**. 

*В классе должно быть одно открытое статическое поле*
```int count``` *и два скрытых поля* ```int id``` *и* ```T␣value``. 

*Поле* **id** *должно
хранить порядковый номер объекта. Первый созданный объект должен
получить номер 0, следующий — номер 1 и так далее.*

*Запишите методы для доступа к полям объекта и инициализирующий
конструктор с одним параметром типа* **T**. *В частности должен работать
следующий код.*
```
numerator x = 10 , y = 20;
std::cout << "x " << x.getid () << " " << x.getval() << std::endl;
std::cout << "y " << y.getid () << " " << y.getval() << std::endl;
std::vector<numerator<int>> x = {5, 4, 3, 2, 1};
```
*Для инициализации статического поля count после объявления класса
можно записать следующий код.*
```
template < typename T >
int numerator<T>::count = 0;
```
*В функции main создайте по нескольку объектов с несколькими
шаблонными параметрами. Проверьте, как работает нумерация. В
частности, является ли нумерация объектов с разными типами сквозной. Объясните результаты.*


#### Решение
![Описание фото](08.png)

## Дополнительные задания

### Задание 1 **(5)**

*Запишите шаблонную структуру* ```comparator<T>``` 
*со статическим методом* ```bool is_equal(const T& a, const T& b)```.

*Эта структура предназначена для проверки объектов на равенство.* 
*При этом для указателей она должна безопасно сравнивать значения на которые указывает указатель.*

*Требуется учитывать случай, когда один или оба указателя равны* **nullptr**.

*Задачу необходимо выполнить с использованием частичной специализации.*
#### Решение
```
#include <iostream>

template <typename T>
struct comparator {
    static bool is_equal(const T& a, const T& b) {
        return a == b;
    }
};

template <typename T>
struct comparator<T*> {
    static bool is_equal(T* const& a, T* const& b) {
        if (a == nullptr && b == nullptr) return true;
        if (a == nullptr || b == nullptr) return false;
        return *a == *b;
    }
};

int main() {
    int a = 5, b = 5;
    int* p1 = &a;
    int* p2 = &b;
    int* p_null = nullptr;

    std::cout << comparator<int>::is_equal(a, b) << "\n";
    std::cout << comparator<int*>::is_equal(p1, p2) << "\n";
    std::cout << comparator<int*>::is_equal(p1, p_null) << "\n";
    std::cout << comparator<int*>::is_equal(p_null, p_null) << "\n";

    return 0;
}
```
### Задание 2 **(5)**

*Запишите шаблонный класс* ```triplex``` *(тройка) по аналогии с классом* ```std::pair``` *стандартной библиотеки.*
#### Решение
```
#include <iostream>

template <typename T1, typename T2, typename T3>
struct triplex {
    T1 first;
    T2 second;
    T3 third;

    triplex() : first(), second(), third() {}
    triplex(const T1& a, const T2& b, const T3& c)
        : first(a), second(b), third(c) {}
};

template <typename T1, typename T2, typename T3>
triplex<T1, T2, T3> make_triplex(const T1& a, const T2& b, const T3& c) {
    return triplex<T1, T2, T3>(a, b, c);
}

int main() {
    triplex<int, double, char> t1(10, 3.14, 'A');
    std::cout << t1.first << " " << t1.second << " " << t1.third << "\n";

    auto t2 = make_triplex(1, "hello", true);
    std::cout << t2.first << " " << t2.second << " " << t2.third << "\n";

    return 0;
}
```

### Задание 3 **(10)**

*Запишите шаблонный класс* ```dictionary<Tkey, Tvalue>``` *(словарь), который в общем случае хранит пары в* ```std::vector<std::pair<key, value>>```.

* *Класс должен содержать методы* ```add(k, v)``` и ```find(k)```.

* *Добавьте специализацию* ```dictionary<int, Tvalue>``` *(фиксируем первый параметр как int, оставляя Tvalue шаблонным), где для быстрого доступа используется обычный массив или std::vector<Tvalue>> по индексу ключа.*


#### Решение
```
#include <iostream>
#include <vector>
#include <utility>
#include <string>
#include <stdexcept>

template <typename Tkey, typename Tvalue>
class dictionary {
private:
    std::vector<std::pair<Tkey, Tvalue>> data;

public:
    void add(const Tkey& k, const Tvalue& v) {
        data.push_back(std::make_pair(k, v));
    }

    Tvalue find(const Tkey& k) const {
        for (const auto& item : data) {
            if (item.first == k) {
                return item.second;
            }
        }
        throw std::out_of_range("Key not found");
    }
};

template <typename Tvalue>
class dictionary<int, Tvalue> {
private:
    std::vector<Tvalue> data;

public:
    void add(int k, const Tvalue& v) {
        if (k < 0) {
            throw std::out_of_range("Negative index");
        }
        if (k >= static_cast<int>(data.size())) {
            data.resize(k + 1);
        }
        data[k] = v;
    }

    Tvalue find(int k) const {
        if (k < 0 || k >= static_cast<int>(data.size())) {
            throw std::out_of_range("Key not found");
        }
        return data[k];
    }
};

int main() {
    dictionary<std::string, int> dict1;
    dict1.add("apple", 10);
    dict1.add("banana", 20);
    std::cout << "banana: " << dict1.find("banana") << "\n";

    dictionary<int, std::string> dict2;
    dict2.add(0, "zero");
    dict2.add(5, "five");
    std::cout << "5: " << dict2.find(5) << "\n";

    return 0;
}
```
