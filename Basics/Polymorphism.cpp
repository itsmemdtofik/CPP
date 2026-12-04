/*
                    Polymorphism
                         |
        -------------------------------------
        |                                   |
    Compile Time                         Run Time
        |                                   |
   -----------------                 -----------------
   |               |                 |               |
Method          Operator         Virtual          Function
Overloading     Overloading       Function        Overriding
*/

/**
 * What is Polymorphism in C++?
 * Polymorphism means: A single entity represent multiple behavior
 * One interface → Multiple behaviors
 * The same function name or operator can behave differently depending on:
 * parameters (compile time)
 * object type (run time)
 * Notes: In C++, polymorphism is divided into two major types, exactly like your diagram.
 */

/**
 * 1. Compile-Time Polymorphism (Static Binding)
 * Decision is made during compilation. The compiler already knows which function to call.
 * Types:
 * Method (Function) Overloading: Same function name, different parameters (number or type).
 * Operator Overloading: Same operator, different behavior based on operand types.
 */

/**
 * 1. Method Overloading
 */
#include <iostream>
using namespace std;

class Math {
public:
    int add(int a, int b) {
        return a + b;
    }

    double add(double a, double b) {
        return a + b;
    }

    int add(int a, int b, int c) {
        return a + b + c;
    }
};

int main() {
    Math m;

    cout << m.add(2, 3) << endl; // int version
    cout << m.add(2.5, 3.5) << endl; // double version
    cout << m.add(1, 2, 3) << endl; // 3-parameter version
}

/*
 * 2. Operator Overloading
 */

#include <iostream>
using namespace std;

class Complex {
public:
    int real, imag;

    Complex(int r, int i) : real(r), imag(i) {
    }

    // Operator overloading
    Complex operator+(const Complex &c) {
        return Complex(real + c.real, imag + c.imag);
    }

    void display() {
        cout << real << " + " << imag << "i\n";
    }
};

int main() {
    Complex c1(2, 3), c2(4, 5);

    Complex c3 = c1 + c2; // calls overloaded +
    c3.display();
}

/**
 * 2. Run - Time Polymorphism(Dynamic Binding)

Decision is made while program is running.

         Achieved using :
         Virtual Functions
         Function Overriding

    This requires inheritance.

Virtual Function: A function declared with virtual in base class.
It tells compiler: “Call the function based on object type, not pointer type.”
*/

/**
 * 1. Function Overriding: Derived class provides its own implementation of a base class virtual function.
 */

#include <iostream>
using namespace std;

class Animal {
public:
    virtual void sound() {
        // virtual function
        cout << "Animal makes sound\n";
    }
};

class Dog : public Animal {
public:
    void sound() override {
        // function overriding
        cout << "Dog barks\n";
    }
};

class Cat : public Animal {
public:
    void sound() override {
        cout << "Cat meows\n";
    }
};

int main() {
    Animal *a;

    Dog d;
    Cat c;

    a = &d;
    a->sound(); // Dog version called

    a = &c;
    a->sound(); // Cat version called
}
