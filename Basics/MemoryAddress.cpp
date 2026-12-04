/**
 * !Memory Address
 * In the example from the previous page, the & operator was used to create a reference variable.
 * But it can also be used to get the memory address of a variable; which is the location of where the variable is stored on the computer.
 * When a variable is created in C++, a memory address is assigned to the variable.
 * And when we assign a value to the variable, it is stored in this memory address.
 * To access it, use the & operator, and the result will represent where the variable is stored:
 * string food = "Pizza"
 * cout << &food; // Output: ox64dfed
 *
 * References and Pointers (which you will learn about in the next chapter) are important in C++,
 * because they give you the ability to manipulate the data in the computer's memory - which can reduce the code and improve the performance.
 *
 *
 */

/*
========================================
MEMORY ADDRESS IN C++
========================================

Think like this:

You have a house 🏠
Every house has an address 📍

Same way:
Every variable in C++ has a memory address


----------------------------------------
Example:
----------------------------------------
*/

#include <iostream>
using namespace std;

int main() {
    int a = 10;

    /*
    Here:
    a = value (10)
    a is stored somewhere in memory

    Think:
    a is a house
    10 is inside the house
    */

    cout << "Value of a: " << a << endl;

    /*
    Now:
    If we want to know WHERE this house is
    we use '&'

    & means: "give me address"
    */

    cout << "Address of a: " << &a << endl;

    /*
    Output will be something like:
    Address of a: 0x7ffee4b3c8ac

    (Don't worry about this number, it's just location)
    */


    /*
    ----------------------------------------
    Simple Understanding
    ----------------------------------------

    a        → value (10)
    &a       → address (where a is stored)

    */


    /*
    ----------------------------------------
    Real Life Example
    ----------------------------------------

    Variable = House
    Value    = Things inside house
    Address  = House location

    */


    /*
    ----------------------------------------
    Bonus: Reference using address
    ----------------------------------------
    */

    int &b = a;

    /*
    Here:
    b is NOT a new house
    b is just another name for SAME house

    So:
    a and b share SAME address
    */

    cout << "Value of b: " << b << endl;
    cout << "Address of b: " << &b << endl;

    /*
    You will see:
    &a == &b   (same address)

    That means:
    both are SAME memory
    */


    /*
    ----------------------------------------
    Final Simple Line
    ----------------------------------------

    Every variable has:
    - Value  → what it stores
    - Address → where it is stored

    & → gives address

    Reference → shares same address
    */

    return 0;
}
