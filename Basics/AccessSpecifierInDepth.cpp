/**
 * @file        AccessSpecifierInDepth.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-08
 * @modified    2026-12-08
 *
 * @brief       Brief description
 */

/*
C++ mein Access Specifiers (public, private, aur protected) woh keywords hain jo yeh control karte hain ki kisi Class ke data members (variables) aur member functions ko code ke kis hisse se access kiya ja sakta hai.
Yeh Object-Oriented Programming ke sabse pehle pillar—Encapsulation (Data Hiding & Security)—ko implement karne ka zariya hain.


1. Teeno Access Specifiers ka Quick Comparison


Access Specifier	Class ke Andar	Child (Derived) Class Mein	Class ke Bahar (main() ya doosri class)
public					✅ Yes				✅ Yes						✅ Yes
protected				✅ Yes				✅ Yes						❌ No
private (Default in class)	✅ Yes			❌ No						❌ No


4. Inheritance ke Waqt Access Specifiers Kaise Badalte Hain? (Important Trap!)

Jab ek Child class kisi Parent class ko inherit karti hai (class Child : <mode> Parent), toh visibility is rule se badalti hai:
• public Inheritance (class Manager : public Employee):
	• Parent ka public → Child mein public rehta hai.
	• Parent ka protected → Child mein protected rehta hai.
• protected Inheritance: Parent ke public aur protected dono Child mein protected ban jate hain.
• private Inheritance (Default agar aap kuch na likhein): Parent ke public aur protected dono Child mein private ban jate hain.
• (Note: Parent ke private members kisi bhi mode mein Child class ko direct accessible nahi hote).

*/

//Ek-Ek Karke Detail Mein Samjhein (Code Example ke Saath
#include <iostream>
#include <string>
using namespace std;

class Employee {
private:
    // 1. PRIVATE: Sabse zyada secure! Sirf 'Employee' class ke andar hi use ho sakta hai.
    double salary;

protected:
    // 2. PROTECTED: Bahar walon ke liye band, par Child classes (jaise Manager) ise use kar sakti hain.
    int bonusPercentage;

public:
    // 3. PUBLIC: Sabke liye khula hai! Bahar se koi bhi '.' lagakar access kar sakta hai.
    string name;

    Employee(string n, double s, int bonus) : name(n), salary(s), bonusPercentage(bonus) {}

    // Public Getter/Setter function ke zariye Private 'salary' ko safely access karna:
    void setSalary(double newSalary) {
        if (newSalary > 0) { // Validation lagana aasaan hai!
            salary = newSalary;
        }
    }

    double getSalary() const {
        return salary;
    }
};

// Child Class (Inheritance)
class Manager : public Employee {
public:
    Manager(string n, double s, int bonus) : Employee(n, s, bonus) {}

    void showManagerPerks() {
        cout << "Name: " << name << endl;                   // OK (public hai)
        cout << "Bonus %: " << bonusPercentage << endl;     // OK (protected hai, Child access kar sakta hai)
        // cout << salary;                                  // ERROR! 'salary' private hai, Child bhi nahi dekh sakta!
    }
};

int main() {
    Employee emp("Rohan", 50000, 10);

    emp.name = "Rohan Sharma";       // OK: 'name' public hai
    // emp.salary = -10000;          // COMPILER ERROR! 'salary' private hai
    // emp.bonusPercentage = 50;     // COMPILER ERROR! 'bonusPercentage' protected hai

    emp.setSalary(60000);            // Safe access via public method
    cout << "Updated Salary: " << emp.getSalary() << endl;

    return 0;
}
