/**
 * @file        ShallowCopyAndDeepCopy.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-08
 * @modified    2026-12-08
 *
 * @brief       Brief description
 */

/*

4. Shallow Copy vs. Deep Copy (Sabse Important Interview Trap!)

Jab aapki class mein koi Pointer (int* data) hota hai jo Heap memory ko point karta hai:
• Shallow Copy (Default Copy Constructor): Sirf pointer ka address copy karta hai. Dono objects ek hi Heap memory ko point karne lagte hain! Jab ek object destroy hoga (delete data), toh doosre ka pointer Dangling Pointer ban jayega aur program crash (Double Free) ho jayega.
• Deep Copy (Custom Copy Constructor): Nayi Heap memory (new int) allocate karke uske andar ki asli value copy karta hai, taaki dono objects ke paas apni-apni alag memory rahe.

*/

#include <iostream>
using namespace std;

class Box {
public:
    int* size;

    // Constructor
    Box(int s) {
        size = new int(s);
    }

    // 1. AGAR HUM YEH COPY CONSTRUCTOR NA LIKHEIN TOH "SHALLOW COPY" HOGI (CRASH!)
    // 2. YEH CUSTOM COPY CONSTRUCTOR "DEEP COPY" KARTA HAI (SAFE!)
    Box(const Box& other) {
        size = new int(*(other.size)); // Nayi Heap memory banai aur value copy ki
    }

    // Destructor
    ~Box() {
        delete size; // Safe! Kyunki b1 aur b2 ke paas alag-alag addresses hain
    }
};

int main() {
    Box b1(10);
    Box b2 = b1; // Custom Copy Constructor call hoga (Deep Copy)

    *b2.size = 99; // Sirf b2 ko badla

    cout << "b1 size: " << *b1.size << endl; // Output: 10 (Safe! Change nahi hua)
    cout << "b2 size: " << *b2.size << endl; // Output: 99

    return 0; // Dono destructors bina crash ke safely chalenge!
}

/*
Shallow copy mein object ke members ki bit-by-bit copy hoti hai—agar class mein koi pointer hai, 
toh sirf address copy hota hai aur dono objects ek hi Heap memory ko point karte hain. 
Isse data corruption aur program exit par Double Free crash hota hai. 
Deep copy mein hum apna Copy Constructor likhkar nayi Heap memory allocate karte hain aur original data ko wahan copy karte hain, taaki har object apni memory ka akela malik rahe.

Bonus Tip: Agar aap apni class mein raw pointer int* ki jagah std::vector ya std::unique_ptr use karte hain, toh aapko manual Deep Copy likhne ki zaroorat hi nahi padti!
*/
