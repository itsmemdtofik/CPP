/**
 * @file        FunctionOverloadingInDepth.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-08
 * @modified    2026-12-08
 *
 * @brief       Brief description
 */

#include <iostream>
using namespace std;

/**
 * Function Overloading C++ ka ek Compile-Time Polymorphism feature hai jisme ek hi scope ke andar
 * ek hi naam ke multiple functions banaye ja sakte hain, basharte unke parameters (arguments) ki list alag-alag ho.
 *
 * Compiler function call karte waqt aapke pass kiye gaye arguments ke type,
 * ginti (count), ya order ko dekhkar khud decide kar leta hai ki kaunsa function chalana hai.
 *
 * !Function Overloading ke 3 Rules (Kab Valid Hota Hai?)
 * Ek hi naam ke functions tabhi overload ho sakte hain jab unke
 * Function Signatures (Parameters) in 3 mein se kisi ek tarike se alag hon:
 *
 * *1. Parameters ki Ginti (Number of Parameters) Alag Ho:
 * 		int add(int a, int b)
 * 		int add(int a, int b, int c)
 *
 * *2. Parameter ka datatype alag ho:
 * 		int print(int a)
 * 		int print(double a)
 * 		int print(string a)
 * *3. Parameter ka order(Sequence) alag ho:
 * 		void show(int a, double b)
 * 		void show(double a, int b)
 */

class Calculator
{

public:
	int add(int a, int b)
	{
		cout << "[2 Ints version] " << endl;
		return (a + b);
	}

	int add(int a, int b, int c)
	{
		cout << "3 Ints version] " << endl;
		return (a + b + c);
	}

	double add(double a, double b)
	{
		cout << "[2 Doubles Version] " << endl;
		return (a + b);
	}

	double add(int a, double b)
	{
		cout << "Int + Double version] " << endl;
		return (a + b);
	}
};

int main(int argc, char const *argv[])
{
	Calculator calc;

	cout << calc.add(10, 20) << endl;	  // Output: [2 Ints Version] 30
	cout << calc.add(10, 20, 30) << endl; // Output: [3 Ints Version] 60
	cout << calc.add(5.5, 4.5) << endl;	  // Output: [2 Doubles Version] 10
	cout << calc.add(10, 2.5) << endl;	  // Output: [Int + Double Version] 12.5

	return 0;
}

/**

Compiler Andar se Ise Kaise Chalata Hai? (Name Mangling — Interview Secret!)

Aap soch sakte hain ki jab sabka naam add hai, toh Linker aur CPU confuse kyun nahi hote?
• C language mein function overloading nahi chalti kyunki C compiler function ka naam bilkul waisa hi rakhta hai (_add).
• Lekin C++ compiler Name Mangling karta hai—compile karte waqt woh har add function ke naam ke saath uske parameters ke data types jodkar uska internal naam unique bana deta hai:
	• add(int, int) → andar ban jata hai _Z3addii
	• add(int, int, int) → andar ban jata hai _Z3addiii
	• add(double, double) → andar ban jata hai _Z3adddd
Isliye Linker ke liye yeh sab bilkul alag-alag functions hote hain!

*/
