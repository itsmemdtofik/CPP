/*
==================================================
MEMORY ADDRESS + POINTER + REFERENCE (SIMPLE)
==================================================

Creating Pointers:
You learned from the previous chapter, that we can get the memory address of a variable by using the & operator:

string food = "Pizza"; // A food variable of type string

cout << food;  // Outputs the value of food (Pizza)
cout << &food; // Outputs the memory address of food (0x6dfed4)

A pointer however, is a variable that stores the memory address as its value.
A pointer variable points to a data type (like int or string) of the same type, and is created with the * operator.
The address of the variable you're working with is assigned to the pointer:

Example:
string food = "Pizza";  // A food variable of type string
string* ptr = &food;    // A pointer variable, with the name ptr, that stores the address of food

// Output the value of food (Pizza)
cout << food << "\n";

// Output the memory address of food (0x6dfed4)
cout << &food << "\n";

// Output the memory address of food with the pointer (0x6dfed4)
cout << ptr << "\n";

Example explained
Create a pointer variable with the name ptr, that points to a string variable, by using the asterisk sign * (string* ptr). Note that the type of the pointer has to match the type of the variable you're working with.

Use the & operator to store the memory address of the variable called food, and assign it to the pointer.

Now, ptr holds the value of food's memory address.

Tip: There are three ways to declare pointer variables, but the first way is preferred:
string* mystring; // Preferred
string *mystring;
string * mystring;


Think like this:

Variable = House 🏠
Value    = Things inside house 📦
Address  = Location of house 📍


-----------------------------------------------
STEP 1: Normal Variable
-----------------------------------------------
*/

#include <iostream>
using namespace std;

int main() {
    int a = 10;

    /*
    a = 10

    Think:
    House "a"
    Inside it → 10

    Memory:
    Address     Value
    --------    -----
    0x100       10   ← a
    */


    /*
    -----------------------------------------------
    STEP 2: Memory Address
    -----------------------------------------------
    */

    cout << "Value of a: " << a << endl;
    cout << "Address of a: " << &a << endl;

    /*
    &a means:
    "give me address of a"

    Example output:
    Address of a: 0x100 (example)

    NOTE:
    Real address will be random like 0x7ffe...
    */


    /*
    -----------------------------------------------
    STEP 3: Pointer
    -----------------------------------------------
    */

    int *p = &a;

    /*
    p = pointer

    Pointer is a variable that STORES ADDRESS

    So:
    p stores address of a

    Memory:
    a → 10 at 0x100
    p → 0x100
    */


    cout << "Value of p (address of a): " << p << endl;

    /*
    To get value from address, we use *

    *p means:
    "go to that address and get value"
    */

    cout << "Value at address stored in p: " << *p << endl;


    /*
    -----------------------------------------------
    STEP 4: Reference
    -----------------------------------------------
    */

    int &b = a;

    /*
    b is NOT a new variable
    b is another name for a

    So:
    a and b share SAME address

    Memory:
    Address     Value
    --------    -----
    0x100       10   ← a, b
    */

    cout << "Value of b: " << b << endl;
    cout << "Address of b: " << &b << endl;


    /*
    -----------------------------------------------
    STEP 5: Modify using pointer
    -----------------------------------------------
    */

    *p = 50;

    /*
    *p means:
    go to address stored in p and change value

    So:
    a becomes 50
    */

    cout << "After modifying using pointer:" << endl;
    cout << "a = " << a << endl;


    /*
    -----------------------------------------------
    STEP 6: Modify using reference
    -----------------------------------------------
    */

    b = 100;

    /*
    Since b is same as a,
    changing b changes a
    */

    cout << "After modifying using reference:" << endl;
    cout << "a = " << a << endl;


    /*
    -----------------------------------------------
    FINAL UNDERSTANDING
    -----------------------------------------------

    Variable:
        stores VALUE

    Address (&):
        tells LOCATION

    Pointer:
        stores ADDRESS

    * (dereference):
        gets VALUE from address

    Reference:
        another name for SAME variable


    -----------------------------------------------
    ONE LINE DIFFERENCE
    -----------------------------------------------

    Pointer → stores address
    Reference → shares same variable


    -----------------------------------------------
    SUPER SIMPLE SUMMARY
    -----------------------------------------------

    a  → box
    &a → location of box

    p  → stores location
    *p → opens box using location

    b  → another name of same box
    */

    return 0;
}
