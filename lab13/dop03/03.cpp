class Demo {
public:
    virtual int f1(int x) { return x + 1; }
    virtual int f2(int x) { return x + 2; }
    virtual int f3(int x) { return x + 3; }
    virtual ~Demo() = default;
};

int main() {
    Demo* ptr = new Demo();

    ptr->f1(10);
    ptr->f2(20);
    ptr->f3(30);

    delete ptr;
    return 0;
}
