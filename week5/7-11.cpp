#include <iostream>

using namespace std;

class BaseClass {
public:
    virtual ~BaseClass() = default;

    void fn1() {
        cout << "BaseClass::fn1()\n";
    }

    virtual void fn2() {
        cout << "BaseClass::fn2()\n";
    }
};

class DerivedClass : public BaseClass {
public:
    void fn1() {
        cout << "DerivedClass::fn1()\n";
    }

    void fn2() override {
        cout << "DerivedClass::fn2()\n";
    }
};

int main() {
    DerivedClass object;
    BaseClass* basePtr = &object;
    DerivedClass* derivedPtr = &object;

    cout << "DerivedClass object\n";
    object.fn1();
    object.fn2();

    cout << "BaseClass pointer\n";
    basePtr->fn1();
    basePtr->fn2();

    cout << "DerivedClass pointer\n";
    derivedPtr->fn1();
    derivedPtr->fn2();

    return 0;
}