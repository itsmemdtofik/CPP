/**
 * What is a copy constructor?
 * A copy constructor is a member function that initializes an object using another object of the same class.
 * A copy constructor is a special constructor used to: Create a new object by copying an existing object.
 * Syntax --> ClassName(const ClassName &obj);
 * Key points:
 * Takes reference of same class object,
 * Usually marked const,
 * Automatically called by compiler in certain situations.
 */

#include <iostream>
using namespace std;

class Student {
public:
    int age;

    // Normal constructor
    Student(int a) {
        age = a;
    }

    // Copy constructor
    Student(const Student &s) {
        age = s.age;
        cout << "Copy constructor called\n";
    }
};

int main() {
    Student s1(21); // normal constructor
    Student s2 = s1; // copy constructor called

    cout << s2.age << endl;
}
