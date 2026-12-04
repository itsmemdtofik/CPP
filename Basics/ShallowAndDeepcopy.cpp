/*
===============================================================================
            DIFFERENCE BETWEEN SHALLOW COPY AND DEEP COPY (C++)
===============================================================================

COPYING AN OBJECT CAN HAPPEN IN TWO WAYS:
    1) Shallow Copy
    2) Deep Copy


------------------------------------------------------------------------------
1) SHALLOW COPY
------------------------------------------------------------------------------

Definition:
------------
Shallow copy copies ONLY the member values of an object.
If a member is a pointer, ONLY the memory address is copied,
NOT the actual data stored at that address.

Meaning:
--------
Both objects point to the SAME memory location.

Memory View:
------------
    Object1.data  ----+
                      |----> SAME MEMORY (shared)
    Object2.data  ----+

Characteristics:
----------------
✓ Stores reference (same memory address)
✓ Faster (no extra memory allocation)
✓ Default behavior of compiler-generated copy constructor
✗ Dangerous when dynamic memory is used

Problem:
--------
If one object modifies or deletes memory,
the other object is affected.

Example Issues:
---------------
- Double deletion
- Memory corruption
- Undefined behavior / crashes


------------------------------------------------------------------------------
2) DEEP COPY
------------------------------------------------------------------------------

Definition:
------------
Deep copy creates a COMPLETELY NEW copy of the object,
including allocating new memory and copying actual data.

Meaning:
--------
Each object owns its own separate memory.

Memory View:
------------
    Object1.data  ----> MEMORY A
    Object2.data  ----> MEMORY B   (separate copy)

Characteristics:
----------------
✓ Separate memory allocation
✓ Safe memory management
✓ Changes in one object DO NOT affect another
✗ Slightly slower (extra allocation + copying)

Advantage:
----------
Prevents shared-memory problems and resource conflicts.


------------------------------------------------------------------------------
KEY DIFFERENCES
------------------------------------------------------------------------------

Shallow Copy:
-------------
- Copies memory addresses
- Faster
- Objects share same resource
- Changes reflect in both objects
- Default compiler behavior

Deep Copy:
-----------
- Copies actual data
- Slower but safer
- Objects have independent resources
- Changes do NOT affect original object
- Must be implemented manually


------------------------------------------------------------------------------
REAL-LIFE ANALOGY
------------------------------------------------------------------------------

Shallow Copy:
    Two people sharing the SAME house key.
    If one locks or destroys the house → both affected.

Deep Copy:
    Making a NEW duplicate key.
    Each person has independent access.


------------------------------------------------------------------------------
WHEN TO USE WHICH?
------------------------------------------------------------------------------

Use Shallow Copy:
    - No dynamic memory
    - No resource ownership (simple variables)

Use Deep Copy:
    - Dynamic memory (new/delete)
    - File handles
    - Buffers
    - System resources


------------------------------------------------------------------------------
IMPORTANT INTERVIEW NOTE (RULE OF THREE)
------------------------------------------------------------------------------

If your class manages resources, you MUST implement:

    1. Copy Constructor      (Deep Copy)
    2. Copy Assignment Operator
    3. Destructor

This prevents memory leaks and double frees.

===============================================================================
*/

#include <iostream>
using namespace std;

/*
===============================================================================
        SHALLOW COPY vs DEEP COPY IMPLEMENTATION (C++)
===============================================================================

We will create a class that uses dynamic memory (pointer).
This helps us clearly see the difference.

Class contains:
    int* data  -> dynamically allocated memory

-------------------------------------------------------------------------------
SHALLOW COPY:
- Default copy constructor copies pointer address only.
- Both objects share SAME memory.
- Leads to serious problems (double delete).

DEEP COPY:
- Custom copy constructor allocates NEW memory.
- Copies actual value.
- Each object owns separate memory.
===============================================================================
*/

class Example {
public:
    int *data;

    // Constructor
    Example(int value) {
        data = new int(value);
        cout << "Constructor called, memory allocated\n";
    }

    /*
    ---------------------------------------------------------------------------
    DEEP COPY CONSTRUCTOR
    ---------------------------------------------------------------------------
    Creates NEW memory and copies actual value.
    */
    Example(const Example &obj) {
        cout << "Deep Copy Constructor called\n";

        // allocate new memory
        data = new int;

        // copy actual value (NOT address)
        *data = *(obj.data);
    }

    // Function to modify value
    void setValue(int value) {
        *data = value;
    }

    void display() {
        cout << "Value = " << *data
                << ", Address = " << data << endl;
    }

    // Destructor
    ~Example() {
        cout << "Destructor called, memory freed\n";
        delete data;
    }
};


int main() {
    cout << "\n===== Creating Object 1 =====\n";
    Example obj1(10);
    obj1.display();

    cout << "\n===== Copying Object (Deep Copy) =====\n";
    Example obj2 = obj1; // Copy constructor called

    obj2.display();

    cout << "\n===== Modifying obj2 =====\n";
    obj2.setValue(50);

    cout << "\nObject 1:\n";
    obj1.display();

    cout << "Object 2:\n";
    obj2.display();

    return 0;
}
