/**
 * @file        StructureAndPointer.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-07
 * @modified    2026-12-07
 *
 * @brief       Brief description
 *
 * A pointer to a struct in C++ stores the memory address of a structure instance,
 * allowing you to access and modify its members indirectly via the arrow operator (->)
 * and build dynamic data structures like Linked Lists and Trees.
 *
 * While the core pointer mechanics (&, *, and ->) work identically in both C and C++,
 * C++ upgrades how you allocate, manage, and pass structure pointers safely.
 */

/**
 *
 */

/**
 * Structure with Pointers in C++ (All 4 Patterns)
 * 1. Pointer to a stack Structure
 */
#include <iostream>
#include <memory>
#include <ostream>
#include <string>
using namespace std;

struct Student
{
    int rollno;
    string name;

    void print() const
    {
        cout << rollno << ": " << endl;
    }
};

/**
 * 2. Dynamic Allocation on Heap (new & delete — DSA Essential!)
 * In DSA, nodes in Linked Lists, Trees, and Graphs are created dynamically on the Heap using new:
 */
struct Node
{
    int data;
    Node *next;

    // Constructor makes node creation clean
    // Node(int val): data(val), next(nullptr){};
    // OR
    Node(int data)
    {
        this->data = data;
        this->next = nullptr;
    }
};

/**
 * 4. The Hidden this Pointer Inside a struct
 * Every non-static member function inside a C++ struct secretly receives a constant pointer named this,
 * which points to the current object calling the function:
 */

struct Box
{
    string name;
    string address;
    long mobilenumber;

    void setDetails(string name, string address, long mobilenumber)
    {
        this->name = name;
        this->address = address;
        this->mobilenumber = mobilenumber;
    }

    void printDetails()
    {
        cout << "Name: " << name << endl;
        cout << "Address: " << address << endl;
        cout << "Mobile Number: " << mobilenumber << endl;
    }
};

int main(int argc, char const *argv[])
{
    Student s1 = {101, "Rohan"};
    Student *ptr = &s1; // Pointer holding stack address of s1

    // Two way to access member
    (*ptr).rollno = 102; // 1. Dereference + Dot (Parentheses required because '.' has higher precedence than '*')
    ptr->name = "Aman";  // 2. Arrow operator (Shorthand & standard)
    ptr->print();        // Calling member function via pointer

    Node *head = new Node(10);
    head->next = new Node(20);

    cout << head->data << " -> " << head->next->data << endl;

    /**
     * Must free the memory manually in reverse order
     */
    delete head->next;
    delete head;
    head = nullptr;

    /**
     * 3.Smart Pointers with struct (Modern System Development)
     * In production C++, raw new/delete is replaced by std::unique_ptr so memory is freed automatically:
     */

    auto ptr1 = make_unique<Student>(Student{105, "Kavya"});
    ptr1->print(); // Arrow operator works identically on Smart Pointers!
    // Automatically deleted when 'ptr' goes out of scope (Zero memory leaks)

    // Creating an object
    Box box;

    // setting details
    box.setDetails("Mohammad", "Bengaluru", 9598743695L);

    // Printing details
    cout << "Name: " << box.name << endl;
    cout << "Address: " << box.address << endl;
    cout << "Mobile Number: " << box.mobilenumber << endl;

    /**
     * Now making a pointer to an object
     */
    Box *boxptr = &box;
    boxptr->name = "Mohammad Tofik";
    boxptr->address = "Lucknow";
    boxptr->mobilenumber = 9903632456L;

    cout << "Name: " << boxptr->name << endl;
    cout << "Address: " << boxptr->address << endl;
    cout << "Mobile Number: " << boxptr->mobilenumber << endl;

    /**
     * Calling your function using pointer;
     */
    Box *boxptr1 = &box;
    boxptr1->setDetails("Santhosh Kumar", "Basti", 1234567890L);
    boxptr1->printDetails();

    return 0;
}
