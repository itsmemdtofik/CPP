/**
 * @file        ConstructorOverloading.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-08
 * @modified    2026-12-08
 *
 * @brief       Brief description
 */

/*
Constructor Overloading ka matlab hai ek hi Class ke andar ek se zyada Constructors banana, jinka naam toh Class ke naam jaisa hi hota hai, par unke parameters (arguments) alag-alag hote hain.
Iska asli fayda yeh hai ki aap ek hi Class ka object alag-alag situations ke hisaab se bana sakte hain—kabhi bina kisi data ke, kabhi aadhe data ke saath, aur kabhi poore data ke saath!


Real-Life Example se Samjhein:

Sochiye aap kisi Bank mein Account khulwane gaye hain:
1. Option 1: Aapke paas abhi koi document ya paisa nahi hai—aap bas ek Zero-Balance Account khulwa lete hain (0 parameters).
2. Option 2: Aap apna Naam dete hain aur ₹0 se account khulwate hain (1 parameter).
3. Option 3: Aap apna Naam + Initial Deposit (₹5000) dono dekar account khulwate hain (2 parameters).
Ek hi Bank Account, par shuru karne ke 3 alag tarike—yehi Constructor Overloading hai!

*/

#include <iostream>
#include <string>
using namespace std;

class BankAccount {
private:
    string holderName;
    double balance;
    string accountType;

public:
    // 1. Default Constructor (0 Parameters)
    BankAccount() {
        holderName = "Guest User";
        balance = 0.0;
        accountType = "Savings";
        cout << "[1] Default Account Created\n";
    }

    // 2. Parameterized Constructor (1 Parameter: Sirf Naam)
    BankAccount(string name) {
        holderName = name;
        balance = 0.0;
        accountType = "Savings";
        cout << "[2] Account Created with Name only\n";
    }

    // 3. Parameterized Constructor (2 Parameters: Naam + Balance)
    BankAccount(string name, double initialBalance) {
        holderName = name;
        balance = initialBalance;
        accountType = "Savings";
        cout << "[3] Account Created with Name & Balance\n";
    }

    // 4. Parameterized Constructor (3 Parameters: Naam + Balance + Type)
    BankAccount(string name, double initialBalance, string type) {
        holderName = name;
        balance = initialBalance;
        accountType = type;
        cout << "[4] Full Custom Account Created\n";
    }

    void showDetails() const {
        cout << "Name: " << holderName 
             << " | Balance: " << balance 
             << " | Type: " << accountType << "\n\n";
    }
};

int main() {
    // Compiler arguments dekhkar khud sahi Constructor chunega:
    BankAccount acc1;                                 // Calls Constructor [1]
    acc1.showDetails();

    BankAccount acc2("Rahul");                        // Calls Constructor [2]
    acc2.showDetails();

    BankAccount acc3("Priya", 5000.0);                // Calls Constructor [3]
    acc3.showDetails();

    BankAccount acc4("Vikram", 25000.0, "Current");   // Calls Constructor [4]
    acc4.showDetails();

    return 0;
}


/*

3 Zaroori Rules aur Interview Traps!


Rule 1: Default Constructor Gayab Hone Wala Trap (Sabse Important!)

• Agar aapne Class mein koi bhi constructor nahi likha, toh C++ compiler khud ek Default Constructor (BankAccount()) bana deta hai.
• TRAP: Lekin agar aapne apna ek bhi Parameterized Constructor likh diya (jaise BankAccount(string name)), toh compiler apna Default Constructor banana band kar deta hai! Tab agar aap BankAccount acc1; likhenge toh Compiler Error aayega—isliye aapko BankAccount() = default; ya apna 0-arg constructor khud likhna padega.

Rule 2: Ambiguity (Confusion) se Bachein

Default arguments ke saath overloading karte waqt dhyan rakhein ki do constructors ek hi call se match na hon:

class Box {
public:
    Box(int x) {}
    Box(int x, int y = 10) {} // TRAP!
};
// Box b(5); // COMPILER ERROR! Compiler confuse ho jayega ki pehla chalaye ya doosra.


Rule 3: Constructor Delegation (Modern C++ Trick — Code Clean Rakhne ke Liye)

Upar wale example mein humne holderName = ... baar-baar likha. Modern C++ (C++11+) mein ek constructor doosre constructor ko call karke code duplication bacha sakta hai:

class Student {
    string name;
    int age;
public:
    // Main Constructor
    Student(string n, int a) : name(n), age(a) {}

    // Overloaded Constructors jo Main Constructor ko delegate kar rahe hain:
    Student() : Student("Unknown", 18) {}
    Student(string n) : Student(n, 18) {}
};

*/
