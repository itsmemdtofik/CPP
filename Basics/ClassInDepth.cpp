/**
 * @file        ClassInDepth.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-08
 * @modified    2026-12-08
 *
 * @brief       Brief description
 */

/*
1. Class ke 3 Main Hissay (Anatomy of a Class)

1. Data Members (Attributes / Properties): Class ke andar ke variables (jaise ek Car ka brand, speed).
2. Member Functions (Methods / Behavior): Class ke andar ke functions jo us data par kaam karte hain (jaise accelerate(), brake()).
3. Access Specifiers (Data Security):
	• private (Default): Class ke bahar se koi ise direct access ya change nahi kar sakta. (Data hiding / Encapsulation ke liye).
	• public: Class ke bahar se bhi koi ise . (dot) ya -> (arrow) lagakar use kar sakta hai.
	• protected: Class ke andar aur uski Child (Inherited) classes mein accessible hota hai.
*/

#include <iostream>
#include <string>
using namespace std;

// 1. CLASS DEFINITION (Blueprint - Abhi koi memory allocate nahi hui)
class BankAccount {
private:
    // Data Members (Private rakha taaki koi bahar se direct balance change na kar sake)
    string accountHolder;
    double balance;

public:
    // Constructor: Object bante hi automatically chalta hai (Initialization ke liye)
    BankAccount(string name, double initialBalance) {
        accountHolder = name;
        balance = (initialBalance >= 0) ? initialBalance : 0;
        cout << "Account created for " << accountHolder << endl;
    }

    // Member Function 1: Paise jama karna
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited: " << amount << " | New Balance: " << balance << endl;
        }
    }

    // Member Function 2: Paise nikalna
    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Withdrawn: " << amount << " | Remaining Balance: " << balance << endl;
        } else {
            cout << "Insufficient balance!" << endl;
        }
    }

    // Member Function 3: Details dikhana ('const' kyunki yeh data modify nahi kar raha)
    void displayInfo() const {
        cout << "Holder: " << accountHolder << " | Balance: " << balance << endl;
    }

    // Destructor: Object destroy hone par automatically chalta hai (Cleanup ke liye)
    ~BankAccount() {
        cout << "Account object for " << accountHolder << " destroyed from memory." << endl;
    }
};

int main() {
    // 2. OBJECT CREATION ON STACK (Asli memory yahan allocate hogi)
    BankAccount acc1("Rahul", 5000.0);
    BankAccount acc2("Priya", 10000.0);

    // acc1.balance = 999999; // COMPILER ERROR! 'balance' private hai (Security!)

    acc1.deposit(1500.0);     // Public methods ke zariye safe interaction
    acc1.withdraw(2000.0);
    acc1.displayInfo();

    // 3. OBJECT CREATION ON HEAP (Dynamic Object using Pointer)
    BankAccount* acc3 = new BankAccount("Amit", 3000.0);
    acc3->displayInfo();      // Pointer ke saath '->' operator use hota hai
    delete acc3;              // Heap object ko manually delete karna zaroori hai

    return 0;
} // Yahan 'acc2' aur 'acc1' ke Destructors automatically call honge!

/*

3. Memory mein Andar Kya Hota Hai? (Interview & Systems Concept!):

Interviewer aksar poochta hai: "Agar ek Class mein 5 variables aur 10 functions hain, aur hum uske 100 Objects banayein, toh kya functions bhi 100 baar RAM mein copy honge?"
Jawab: BILKUL NAHI!
• Data Members (Har Object ke Apne): acc1 aur acc2 dono ko RAM mein apna-apna alag accountHolder aur balance milega.
• Member Functions (Sirf Ek Baar): Functions RAM ke Code/Text Segment mein sirf ek hi baar store hote hain, aur saare objects unhi functions ko share karte hain.
• this Pointer ka Jaadu: Jab aap acc1.deposit(1500) call karte hain, toh compiler secretly acc1 ka memory address (&acc1) 
  ek hidden pointer this mein daalkar deposit() function ko bhejta hai—isliye function ko pata chalta hai ki acc1 ka balance badhana hai, acc2 ka nahi!
*/

/*

Quick Summary (Interview Revision)

• Class: Logical blueprint (Zero RAM before object creation).
• Object: Physical instance in RAM (Stack ya Heap par jagah leta hai).
• Encapsulation: Data ko private rakhna aur sirf safe public functions ke zariye access dena.
• Empty Class Size: Ek khaali class Empty {}; ka size C++ mein 1 byte hota hai (taaki do alag objects ka memory address same na ho).
*/

















