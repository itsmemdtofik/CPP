/**
What are destructors in C++?
A constructor is automatically called when an object is first created.
Similarly when an object is destroyed a function called destructor automatically gets called.
A destructor has the same name as the constructor (which is the same as the class name) but is preceded by a tilde.
*/

#include <stdio.h>

class A {
private:
    int val;

public:
    A(int x) {
        val = x;
    }

    A() {
    }

    ~A() {
        //destructor
    }
};

int main() {
    A a(3);
    return 0;
}
