/**
 * @file        EncapsulationInDepth.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-08
 * @modified    2026-12-08
 *
 * @brief       Brief description
 */

/*
Encapsulation Object-Oriented Programming (OOP) ka pehla pillar hai jiska matlab hai data (variables) aur us data par kaam karne wale functions (methods) 
ko ek hi unit (class) ke andar bandhna, aur bahari duniya se direct access chhupana (Data Hiding).

Aasan bhasha mein: Encapsulation ek medical capsule ki tarah hai—jaise capsule ke andar dawai surakshit band rehti hai aur bahar ek protective cover hota hai, 
waise hi class ke andar aapka sensitive data private rehta hai aur bahar sirf safe public functions (Getters aur Setters) ka cover hota hai.


1. Encapsulation ke 2 Main Hissay

	1. Wrapping (Bundling): Variables aur functions ko ek class ke andar ek saath rakhna.
	2. Data Hiding: Data members ko private banakar direct access rokna, aur unhe read/modify karne ke liye controlled public methods (Getters & Setters) dena.

2. Real-Life & Code Example (ATM / Digital Wallet)

Sochiye agar aapke Bank Account ka balance variable public hota, toh koi bhi programmer account.balance = -50000; 
likhkar aapka balance negative kar sakta tha! Encapsulation isko rokta hai:

*/

#include <iostream>
#include <string>
using namespace std;

class DigitalWallet {
private:
    // 1. DATA HIDING: Sensitive data ko 'private' rakha (Bahar se koi direct touch nahi kar sakta)
    string ownerName;
    double balance;
    int pin;

public:
    // Constructor: Initial values set karne ke liye
    DigitalWallet(string name, double initialAmount, int userPin) {
        ownerName = name;
        balance = (initialAmount >= 0) ? initialAmount : 0.0;
        pin = userPin;
    }

    // 2. SETTER METHOD (Controlled Write Access with Validation)
    void addMoney(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Added Rs. " << amount << " successfully.\n";
        } else {
            cout << "Error: Invalid amount! Negative money cannot be added.\n";
        }
    }

    void payMoney(double amount, int enteredPin) {
        if (enteredPin != pin) {
            cout << "Security Alert: Wrong PIN!\n";
            return;
        }
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Paid Rs. " << amount << " successfully.\n";
        } else {
            cout << "Transaction Failed: Insufficient balance!\n";
        }
    }

    // 3. GETTER METHOD (Read-Only Access using 'const')
    double getBalance(int enteredPin) const {
        if (enteredPin == pin) {
            return balance;
        }
        cout << "Wrong PIN! Access Denied.\n";
        return -1;
    }
};

int main() {
    DigitalWallet myWallet("Aarav", 2000.0, 4321);

    // myWallet.balance = 999999; // COMPILER ERROR! Direct tampering impossible hai.
    // myWallet.pin = 0000;       // COMPILER ERROR! Private data hidden hai.

    myWallet.addMoney(-500);                 // Validation rok legi!
    myWallet.addMoney(1000);                 // Valid: Balance becomes 3000
    myWallet.payMoney(500, 1111);            // Wrong PIN: Blocked!
    myWallet.payMoney(500, 4321);            // Valid: Balance becomes 2500

    cout << "Current Balance: Rs. " << myWallet.getBalance(4321) << endl;
    return 0;
}


/*

3. Encapsulation ke 4 Bade Fayde (SWE Interviews ke Liye)
	1. Data Security & Validation: Setters (addMoney, setAge) ke andar aap if-else rules laga sakte hain taaki variable mein kabhi galat/corrupt data (jaise negative age ya negative salary) na ja sake.
	2. Read-Only ya Write-Only Control: Agar aap sirf Getter banayein aur Setter na banayein, toh woh data bahar walon ke liye Read-Only ban jata hai.
	3. Flexibility & Easy Maintenance: Kal ko agar aap class ke andar double balance ko badalkar long long balanceInPaise kar dein, toh baaki poora program (main()) nahi tootega—bas class ke andar ke getters/setters update karne honge.
	4. Clean Debugging: Agar kisi variable ki value galat ho rahi hai, toh poore 10,000 lines ke project mein dhundhne ki jagah sirf us class ke Setter function ko check karna padta hai.

4. Interview Trap: Encapsulation vs. Abstraction mein Kya Fark Hai?

Interviewers yeh sawaal zaroor poochte hain:
• Encapsulation (Implementation Level — "Kaise chhupana hai"): Data aur code ko ek capsule (class) mein bandhna aur private/public access specifiers se data ko surakshit rakhna.
• Abstraction (Design Level — "Kya dikhana hai"): User ko sirf zaroori features dikhana aur andar ki complex working chhupana (jaise car chalate waqt sirf steering aur brake dikhana, engine ki working nahi).

*/

