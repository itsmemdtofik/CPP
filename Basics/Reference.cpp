/*
==========================
C++ REFERENCE (Simple Explanation)
==========================
Creating References:
A reference variable is an alias for an existing variable. It is created using the & operator

string food = "Pizza";  // food variable
string &meal = food;    // reference to food

Now, you can use either food or meal to refer to the same value:
Example:
string food = "Pizza";
string &meal = food;

cout << food << "\n";  // Outputs Pizza
cout << meal << "\n";  // Outputs Pizza

Note: Both food and meal refer to the same memory location. Changing one affects the other.

Updating Through References:
If you change the value of a reference variable, the original variable will also change (and vice versa), because they both refer to the same memory location:

string food = "Pizza"; // food variable
string &meal = food;   // reference to food

meal = "Burger"; // changes both meal and food

cout << food << "\n"; // Outputs Burger
cout << meal << "\n"; // Outputs Burger


Think like this:

You have a friend named Ali.
But people also call him "Champ".

Ali = original person
Champ = another name for SAME person

👉 Reference = another name (alias) for the same variable


--------------------------
Basic Example
--------------------------

int a = 10;
int &b = a;

Here:
a = original variable
b = reference (nickname of a)

Both refer to SAME memory location


--------------------------
Important Behavior
--------------------------

b = 20;

Now:
a also becomes 20

WHY?
Because b is not a new variable.
It is just another name for a.


--------------------------
Visual Understanding
--------------------------

[a = 10]

After reference:

[a = 10]  (also called b)

So:
a and b are SAME box


--------------------------
Reference vs Normal Variable
--------------------------

int a = 10;
int b = a;   // COPY

Here:
b is a separate variable (different memory)


int &b = a;  // REFERENCE

Here:
b is same variable as a (same memory)


--------------------------
Rules of Reference
--------------------------

1. Must be initialized

int &b;     // ❌ ERROR (must assign immediately)

int a = 10;
int &b = a; // ✅ CORRECT


2. Cannot be changed later

int a = 10;
int b = 20;

int &ref = a;
ref = b;

NOTE:
This does NOT make ref point to b.
Instead, it copies value of b into a.

So now:
a = 20


--------------------------
Why we use Reference?
--------------------------

1. Avoid copying (faster)
2. Modify original variable


--------------------------
Function Example
--------------------------

void change(int &x) {
    x = 100;
}

int a = 10;
change(a);

Now:
a = 100

WHY?
Because x is reference to a


--------------------------
Real Life Analogy
--------------------------

Variable = Phone
Reference = Contact name

Same phone
Different names


--------------------------
Final Summary
--------------------------

- Reference = another name for same variable
- No new memory is created
- Any change affects original variable
- Must be initialized at declaration
- Cannot be reseated (cannot change what it refers to)
- Changing one can affect the other

==========================
END
==========================
*/

#include <iostream>
using namespace std;

// Function using reference
void changeValue(int &x) {
    x = 100; // modifies original variable
}

int main() {
    // Step 1: Normal variable
    int a = 10;

    // Step 2: Reference variable
    int &b = a;

    cout << "Initial values:" << endl;
    cout << "a = " << a << ", b = " << b << endl;

    // Step 3: Modify using reference
    b = 20;

    cout << "\nAfter modifying b:" << endl;
    cout << "a = " << a << ", b = " << b << endl;

    // Step 4: Normal copy variable
    int c = a;

    c = 50;

    cout << "\nAfter modifying c (copy):" << endl;
    cout << "a = " << a << ", c = " << c << endl;

    // Step 5: Function using reference
    changeValue(a);

    cout << "\nAfter function call:" << endl;
    cout << "a = " << a << endl;

    return 0;
}

/**
 * !Note: Reference in C++ is an alias to an existing variable that allows direct access to the same memory location without creating a copy.
 */