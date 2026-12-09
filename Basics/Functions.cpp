/**
 * ! Functions in C++
 *
 * A function is a block of code which only runs when it is called.
 * Every C++ function consists of a Declaration (Prototype) and a Definition (Body).
 * They are importants for reusing code.
 * Define the code once, and use it many times.
 * C++ provides some pre-defined functions, such as main(), which is used to execute code. But we can create our own to create our own functions.
 *
 * !Note: if a user-defined function, such as foo() is declared after main() function, an error will occur.
 */

#include <iostream>
using namespace std;

int calculateSum(int a, int b); // 1. Declaration (Prototype): Tells the compiler the function's signature before it is used

int main()
{

   int result = calculateSum(100, 200);

   cout << "Total sum: " << result << endl;
   return 0;
}

// 2. Definition: The actual compiled machine instructions in the Code/Text segment
int calculateSum(int a, int b)
{
   return (a + b);
}

/**
What Happens on the Call Stack During Execution?

When main() calls calculateSum(10, 20):
1. Push Arguments & Return Address: The CPU pushes the return address (the exact instruction in main() to resume after completion) onto the Stack.
2. Stack Frame Creation: A new Stack Frame (Activation Record) is allocated for calculateSum, holding its local parameters a and b.
3. Return & Cleanup: The return value is placed in a CPU register (e.g., EAX/RAX on x86-64), the Stack Frame is popped (destroying a and b), and execution jumps back to the return address.
*/