/**
 * @file        ConstructorAndFunctionOverloading.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-08
 * @modified    2026-12-08
 *
 * @brief       Brief description
 */

/*
function overloading and constructor overloading, are these different ? Yes

Yes, they follow the exact same concept (Compile-Time Polymorphism), but they serve different purposes: Function Overloading lets regular methods share a name with different parameters, 
while Constructor Overloading lets a class have multiple constructors to initialize objects in different ways.

1. Core Definitions

• Function Overloading: Defining multiple regular functions (inside or outside a class) with the same name but different parameter lists (number, type, or order of arguments) to perform different operations.
• Constructor Overloading: Defining multiple constructors inside the same class with different parameter lists so that objects can be created and initialized with varying amounts of data.

*/

#include <iostream>
using namespace std;

class Rectangle {
private:
    int length, width;

public:
    // --- CONSTRUCTOR OVERLOADING (Different ways to create an object) ---
    Rectangle() : length(0), width(0) {}                    // 1. Default (0 args)
    Rectangle(int side) : length(side), width(side) {}      // 2. Square (1 arg)
    Rectangle(int l, int w) : length(l), width(w) {}        // 3. Rectangle (2 args)

    // --- FUNCTION OVERLOADING (Different ways to perform an action) ---
    int area() const {                                      // 1. Uses object's own dimensions
        return length * width;
    }

    int area(int customL, int customW) const {              // 2. Calculates area for custom inputs
        return customL * customW;
    }
};

int main() {
    // Calling different overloaded constructors:
    Rectangle r1;          // Uses 0-arg constructor
    Rectangle r2(5);       // Uses 1-arg constructor (5x5)
    Rectangle r3(4, 6);    // Uses 2-arg constructor (4x6)

    // Calling different overloaded functions:
    cout << r3.area() << endl;         // Output: 24
    cout << r3.area(10, 2) << endl;    // Output: 20

    return 0;
}
