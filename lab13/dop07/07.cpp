#include <iostream>

class progression {
protected:
    long long first_val;
    long long current;

public:
    progression(long long f = 0) : first_val(f), current(f) {}
    virtual ~progression() = default;

    virtual long long first() {
        current = first_val;
        return current;
    }

    virtual long long next() = 0;
};

class arithmetic_progression : public progression {
private:
    long long step;

public:
    arithmetic_progression(long long f, long long s)
        : progression(f), step(s) {}

    long long next() override {
        current += step;
        return current;
    }
};

class geometric_progression : public progression {
private:
    long long ratio;

public:
    geometric_progression(long long f, long long r)
        : progression(f), ratio(r) {}

    long long next() override {
        current *= ratio;
        return current;
    }
};

class fibonacci_progression : public progression {
private:
    long long second_val;
    long long prev;

public:
    fibonacci_progression(long long f1, long long f2)
        : progression(f1), second_val(f2), prev(f2 - f1) {}

    long long first() override {
        current = first_val;
        prev = second_val - first_val;
        return current;
    }

    long long next() override {
        long long next_val = prev + current;
        prev = current;
        current = next_val;
        return current;
    }
};

int main() {
    progression *p[3];
    p[0] = new arithmetic_progression(1, 2);
    p[1] = new geometric_progression(1, 2);
    p[2] = new fibonacci_progression(1, 1);
    for (int i = 0; i < 3; i++) {
        for (auto x: p) {
            std::cout << x->first();
            for (int j = 0; j < 10; j++) {
                std::cout << ' ' << x->next();
            }
            std::cout << std::endl;
        } 
    }
    for (int i = 0; i < 3; i++) {
        delete p[i];
    } 
    return 0;
}
