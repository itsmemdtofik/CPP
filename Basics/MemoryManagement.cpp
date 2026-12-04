/**
C++ Memory Management:

Memory Management:
Memory management is the process of controlling how much memory your program uses - and how it is used.
This includes creating, using, and releasing memory when it's no longer needed.

Memory in C++:
When you create a variable in C++, the compiler automatically reserves space in memory for it.

For example:
int myNumber = 10;
The line above tells the program: "I need space to store an integer." C++ handles this memory automatically, so in this case, you dont have to worry about managing memory.

Get Memory Size
You can check how much memory a variable type uses with the sizeof operator:

Example:
#include <iostream>
using namespace std;

int main() {
  int myInt;
  float myFloat;
  double myDouble;
  char myChar;

  cout << sizeof(myInt) << "\n";     // 4 bytes (typically)
  cout << sizeof(myFloat) << "\n";   // 4 bytes
  cout << sizeof(myDouble) << "\n";  // 8 bytes
  cout << sizeof(myChar) << "\n";    // 1 byte
  return 0;
}

Note: Knowing the size of types helps you write more efficient code, especially in larger programs.

Do You Have to Manage Memory Yourself?
Sometimes yes - and sometimes no.
    1. For normal variables (like int x = 10;), C++ takes care of the memory for you.
    2. But when you want to create memory manually while the program is running (for example: based on user input),
       you need to manage it yourself and clean it up when you're done.
If your program uses too much memory, or forgets to clean up memory it no longer needs, it can lead to slow performance or even crashes.

That's why understanding memory is important. It gives you more control and helps avoid common bugs.

What's Next?
In C++, you can use pointers to access and change memory directly.

This is powerful, but also risky. If you use a pointer the wrong way,
you could accidentally change or damage other parts of your program's memory.

In the next chapter, you'll learn how to create memory manually using pointers - with the new keyword, and how to free it using delete.
*/

#include <iostream>
using namespace std;

int main() {
    int myInt;
    float myFloat;
    double myDouble;
    char myChar;

    cout << sizeof(myInt) << "\n"; // 4 bytes (typically)
    cout << sizeof(myFloat) << "\n"; // 4 bytes
    cout << sizeof(myDouble) << "\n"; // 8 bytes
    cout << sizeof(myChar) << "\n"; // 1 byte
    return 0;
}
