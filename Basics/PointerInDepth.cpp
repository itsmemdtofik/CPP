/**
 * @file        PointerInDepth.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-07
 * @modified    2026-12-07
 *
 * @brief       Brief description
 * C++ mein new aur malloc() ke beech sabse bada fark yeh hai ki malloc() sirf Heap par kachchi (raw) memory ke bytes allocate karta hai,
 * jabki new memory allocate karne ke saath-saath object ka Constructor bhi call karta hai aur sahi data type ka pointer return karta hai.
 */

#include <cstdlib> //malloc() and free() k liye
#include <iostream>
using namespace std;

/**
 * Tarika A: C-Style malloc() aur free()
 */
class Player
{
public:
	int health;
	Player()
	{
		health = 100;
		cout << "Constructor called!\n";
	}

	~Player()
	{
		std::cout << "Destructor Called!";
	}
};

int main(int argc, char const *argv[])
{
	/**
	 * Tarika 1:
	 * 1. Sirf 4 bytes raw memory allocate hogi. Constructor NAHI chalega!
	 */

	Player *player = (Player *)malloc(sizeof(Player));

	cout << "p1 health (garbage): " << player->health << endl; // Garbage value! (100 nahi milega)

	// 2. Sirf memory free hogi. Destructor nhi chalega!
	free(player);

	/**
	 * Tarika 2:
	 * 1. Memory allocate hogi + Player() Constructor AUTOMATICALLY chalega!
	 */

	Player *player1 = new Player();
	cout << "p2 health: " << player1->health << endl; // Output: 100 (Properly initialized!)

	// 2. Pehle ~Player() Destructor chalega + Phir Heap memory free hogi!
	delete player1;
	player1 = nullptr; // Dangling pointer se bachne ke liye

	int x = 10, y = 20;

	// 1. Pointer to Constant Data: Data locked hai, address badal sakte hain
	const int *p1 = &x;
	// *p1 = 30;  // ERROR! Data change nahi kar sakte
	p1 = &y; // OK! Address change kar sakte hain

	// 2. Constant Pointer: Address locked hai, data badal sakte hain
	int *const p2 = &x;
	*p2 = 30; // OK! Data change kar sakte hain
	// p2 = &y;   // ERROR! Address change nahi kar sakte

	// 3. Constant Pointer to Constant Data: Dono locked hain
	const int *const p3 = &x;
	// *p3 = 30;  // ERROR
	// p3 = &y;   // ERROR

	return 0;
}