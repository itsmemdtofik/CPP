/**
 * ! Structure in C++
 *
 * Structures (also called structs) are a way to group several related variables into one place.
 * Each variable in the structure is known as a member of the structure.
 * Unlike an array, a structure can contain many different data types (int, string, bool, etc.).
 * To create a structure, use the struct keyword and declare each of its members inside curly braces.
 * After the declaration, specify the name of the structure variable (myStructure in the example below):
 */

#include <iostream>
#include <string>
using namespace std;

struct
{
    int myNumber;
    string myName;
} myStructure;

// We can also create one structure in multiple variables
struct
{
    int myNum;
    string myName;
} struct1, struct2, struct3;

struct BadLayout {
    char a;   // 1 byte + 3 bytes padding
    int b;    // 4 bytes
    char c;   // 1 byte + 3 bytes padding
};            // Total sizeof(BadLayout) = 12 bytes!

struct GoodLayout {
    int b;    // 4 bytes
    char a;   // 1 byte
    char c;   // 1 byte + 2 bytes padding
};            // Total sizeof(GoodLayout) = 8 bytes!

/**
 * System Rule: Always order struct members from largest data type to smallest 
 * (double → int → short → char) to minimize wasted RAM and improve CPU cache efficiency.
 * Empty Struct Size: In C++, an empty struct Empty {}; has a size of 1 byte (so two distinct objects never share the exact same memory address), 
 * whereas in C an empty struct is a syntax error (or 0 bytes in GCC extensions).
 */

int main()
{
    myStructure.myNumber = 1;
    myStructure.myName = "SanDisk";

    struct1.myNum = 12;
    struct1.myName = "Western Digital";

    struct2.myNum = 14;
    struct2.myName = "Western";

    struct3.myNum = 16;
    struct3.myName = "Digital";

    cout << "\n My name is : " << myStructure.myName;
    cout << "\n My number is : " << myStructure.myNumber;

    cout << "\n My name is : " << struct1.myNum;
    cout << "\n My number is : " << struct1.myName;

    cout << "\n My name is : " << struct2.myNum;
    cout << "\n My number is : " << struct2.myName;

    cout << "\n My name is : " << struct3.myNum;
    cout << "\n My number is : " << struct3.myName;

    return 0;
}
