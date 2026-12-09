/**
 * @file        ConstructorInDepth.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-08
 * @modified    2026-12-08
 *
 * @brief       Brief description
 */

/*
C++ mein Constructor ek special member function hota hai jo kisi Class ka Object bante hi automatically call hota hai. 
Iska mukhya kaam object ke data members ko initialize karna (shuruati value dena) aur zaroori resources (jaise Heap memory ya files) allocate karna hota hai.


1. Constructor ke 5 Basic Rules (Interview Essentials)

1. Same Name: Constructor ka naam bilkul Class ke naam jaisa hona chahiye.
2. No Return Type: Iska koi return type nahi hota—void bhi nahi likh sakte.
3. Public Section: Aam taur par ise public rakha jata hai taaki bahar se object banaya ja sake (Singleton pattern mein private rakha jata hai).
4. Automatic Call: Object banate hi yeh apne aap chalta hai; aap ise manually obj.ClassName() karke call nahi kar sakte.
5. Overloading Allowed: Ek class mein multiple constructors ho sakte hain (alag-alag parameters ke saath).


2. C++ mein Constructors ke 5 Types (Complete Code Example)


A. Default Constructor (Bina Parameters Wala)

Jab aap koi parameters pass nahi karte (Student s1;), toh yeh chalta hai. (Note: Agar aapne class mein koi bhi constructor nahi likha hai, toh compiler khud ek default constructor bana deta hai).

B. Parameterized Constructor (Arguments Wala)

Object banate waqt custom values pass karne ke liye (Student s2("Aman", 21);).

C. Copy Constructor (Ek Object se Doosra Object Banana)

Jab aap kisi existing object ki copy banate hain (Student s3 = s2;). Iska syntax fixed hota hai: ClassName(const ClassName& other) (Reference & lagana zaroori hai, warna infinite recursion ho jayega!).

D. Delegating Constructor (C++11 — Code Duplication Rokne ke Liye)

Ek constructor se usi class ke doosre constructor ko call karna.

E. Move Constructor (C++11 — High Performance!)

Temporary object (Rvalue &&) se memory copy karne ki jagah seedha uske pointers chura (transfer) lena.


3. Member Initializer List (: name(n), age(a)) Kyun Best Hai? (Interview Secret!)

Aap constructor ke andar { name = n; } bhi likh sakte hain, par Member Initializer List (Student(string n) : name(n) {}) likhna zyada fast aur zaroori hai. Kyun?
• Performance: Body {} ke andar assign karne par pehle default constructor chalta hai aur phir assignment (=) hoti hai (2 steps). Initializer list mein seedha copy-construction hota hai (1 step).
• Mandatory Cases: Agar class mein koi const variable, Reference (int&), ya aisi parent/member class ho jiska default constructor nahi hai, toh unhe sirf Member Initializer List se hi initialize kiya ja sakta hai!

*/

#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    string name;
    int age;

public:
    // 1. Default Constructor (Using Member Initializer List)
    Student() : name("Unknown"), age(0) {
        cout << "[Default Constructor] Called\n";
    }

    // 2. Parameterized Constructor
    Student(string n, int a) : name(n), age(a) {
        cout << "[Parameterized Constructor] Called for " << name << "\n";
    }

    // 3. Delegating Constructor (Calls Parameterized Constructor)
    Student(string n) : Student(n, 18) {
        cout << "[Delegating Constructor] Called\n";
    }

    // 4. Copy Constructor
    Student(const Student& other) : name(other.name), age(other.age) {
        cout << "[Copy Constructor] Copied " << name << "\n";
    }

    // 5. Move Constructor (C++11)
    Student(Student&& other) noexcept : name(std::move(other.name)), age(other.age) {
        other.age = 0;
        cout << "[Move Constructor] Moved " << name << "\n";
    }

    void show() const {
        cout << "Name: " << name << " | Age: " << age << "\n";
    }
};

int main() {
    Student s1;                    // 1. Default Constructor
    Student s2("Rohan", 22);       // 2. Parameterized Constructor
    Student s3("Priya");           // 3. Delegating -> Parameterized
    Student s4 = s2;               // 4. Copy Constructor
    Student s5 = std::move(s2);         // 5. Move Constructor

    s4.show();
    s5.show();
    return 0;
}
