/**
 * @file        ThisPointer.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-08
 * @modified    2026-12-08
 *
 * @brief       Brief description
 */

/*
C++ mein this ek hidden (chhupa hua) pointer hota hai jo har class ya struct ke non-static member function ke andar automatically maujood rehta hai, 
aur yeh hamesha usi current object ka memory address store karta hai jisne us function ko call kiya hai.


1. Asli Problem Kya Thi? (this Pointer ki Zaroorat Kyun Padi?)

Sochiye aapne ek Car class banayi aur uske 2 objects banaye: car1 aur car2.
• RAM mein car1 aur car2 ke variables (speed, color) alag-alag jagah store hote hain.
• Lekin Car ke functions (jaise setSpeed()) RAM ke Code/Text Segment mein sirf ek hi baar store hote hain!
Ab sawaal yeh hai: Jab aap car1.setSpeed(100); likhte hain, toh us ek akela setSpeed() function ko kaise pata chalta hai ki speed car1 ki badhani hai, car2 ki nahi?
Jawab: this pointer ki wajah se!
Compiler parde ke peeche (internally) aapke code ko aise badal deta hai:

// Aap likhte hain:
car1.setSpeed(100);

// Compiler andar se isko aise call karta hai:
Car::setSpeed(&car1, 100); // 'car1' ka memory address secretly pass ho gaya!

Aur function ke andar woh address this naam ke pointer mein receive hota hai (Car* const this).


2. this Pointer ke 4 Sabse Important Uses (Code Examples ke Saath)


Use 1: Jab Local Variable aur Class Variable ka Naam Same Ho (Name Shadowing)

Agar constructor ya function ke parameter ka naam aur class ke variable ka naam bilkul same ho, 
toh local variable class ke variable ko chhupa deta hai. Tab this-> batata hai ki kaunsa variable object ka hai:

class Student {
private:
    string name;
    int marks;

public:
    Student(string name, int marks) {
        // name = name; // GALAT! Yeh local parameter ko khud hi mein copy kar dega
        this->name = name;   // SAHI! Left side (Object ka member) = Right side (Parameter)
        this->marks = marks;
    }
};


Use 2: Method Chaining (Ek hi Line Mein Multiple Functions Call Karna)

Agar aap kisi function se return *this; (current object ka reference) wapas bhejte hain, toh aap ek hi object par lagatar dot (.) lagakar multiple functions call kar sakte hain:

class BankAccount {
private:
    double balance = 0;

public:
    BankAccount& deposit(double amount) {
        this->balance += amount;
        return *this; // Current object ka reference return kiya!
    }

    BankAccount& withdraw(double amount) {
        this->balance -= amount;
        return *this; // Dobara current object return kiya!
    }

    void showBalance() const {
        cout << "Final Balance: Rs. " << this->balance << endl;
    }
};

int main() {
    BankAccount acc;
    // Method Chaining ka jaadu (bilkul cout << a << b ki tarah!):
    acc.deposit(5000).withdraw(1500).deposit(500).showBalance(); // Output: 4000
    return 0;
}



Use 3: Self-Assignment Rokne ke Liye (obj = obj)

Jab aap apni class mein custom memory management likhte hain (Rule of 3 / Rule of 5), 
toh galti se agar koi acc1 = acc1; likh de, toh if (this == &other) check karke aap object ko khud ki memory delete karne se bacha lete hain:

class Box {
    int* data;
public:
    Box& operator=(const Box& other) {
        if (this == &other) { // Check kiya: Kya dono ka address same hai?
            return *this;     // Agar same hai, toh kuch mat karo!
        }
        delete data;
        data = new int(*(other.data));
        return *this;
    }
};


Use 4: Current Object ka Address Kisi Doosre Function ko Bhejna

Jab ek object ko kisi manager ya external function ko apna khud ka address dena ho:

class Player;
void logPlayer(Player* p); // External function

class Player {
public:
    void login() {
        logPlayer(this); // Apna khud ka address external function ko bhej diya
    }
};
*/

//Complete Working Program (Sab Kuch Ek Saath)
#include <iostream>
#include <string>
using namespace std;

class Phone {
private:
    string model;
    int battery;

public:
    // 1. Name conflict hatane ke liye 'this'
    Phone(string model, int battery) {
        this->model = model;
        this->battery = battery;
    }

    // 2. Method chaining ke liye '*this'
    Phone& charge(int percent) {
        this->battery += percent;
        if (this->battery > 100) this->battery = 100;
        return *this;
    }

    void info() const {
        cout << "Object Address: " << this 
             << " | Model: " << this->model 
             << " | Battery: " << this->battery << "%\n";
    }
};

int main() {
    Phone p1("iPhone 16", 40);
    Phone p2("Galaxy S25", 60);

    p1.charge(30).charge(20).info(); // p1 ka address print hoga aur battery 90% hogi
    p2.info();                       // p2 ka alag address print hoga aur battery 60% rahegi

    return 0;
}

/*


4. Interviewer ke 3 Favorite Questions (this Pointer Par)

1. this pointer ka exact data type kya hota hai?
	• Normal function mein: ClassName* const this (Aap object ki values badal sakte hain, par this ko kisi doosre object par point nahi karwa sakte).
	• const function mein (void show() const): const ClassName* const this (Aap na object ki values badal sakte hain, na hi this ka address).
2. static member function ke andar this pointer kyun nahi hota?
	• Kyunki static function kisi ek object ka nahi, balki poori Class ka hota hai—use bina object banaye (Phone::func()) call kiya ja sakta hai. Jab koi object hi nahi hai, toh this pointer kisko point karega!
3. this aur *this mein kya fark hai?
	• this ek pointer hai (jismein current object ka memory address hota hai).
	• *this ko dereference karne par asli current object milta hai (isliye return *this; karne se poora object ya uska reference return hota hai).
*/

