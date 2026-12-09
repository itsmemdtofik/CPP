/**
 * @file        DifferentPointers.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-07
 * @modified    2026-12-09
 *
 * @brief       Brief description
 */

#include <memory>
#include <utility>
int multiply(int a, int b)
{
	return a * b;
}

#include <iostream>
using namespace std;

int main(int argc, char const *argv[])
{

	/**
	 * 1. Null Pointers:
	 * Null Pointer is a pointer which does not point to any valid memory address, this only stores the adress 0x0
	 * Why It is needed: To save the program from Crash and For checking that pointer is empty or not.
	 */
	int *nullPointer = nullptr; // Safe empty pointer
	if (nullPointer != nullptr)
	{
		cout << *nullPointer; // Ye block nhi chalega, isliye crash nhi hoga
	}

	/**
	 * 2. Wild Pointer (Sabse Bada Bug):
	 * Kya Hai: Ek uninitialized pointer jisme koi bhi random garbage memory address pada hota hai.
	 * Khatra: Agar aapne ise dereference (*ptr = 10) kiya, toh ya toh OS aapke program ko crash (Segmentation Fault) kar dega, ya aap kisi doosre variable ka data corrupt kar denge.
	 */
	int *wildPointer; // WILD POINTER! Iske andar random garbage address hai
	// *wildPointer = 50 // CRASH! Kabhi bhi bina initialize kiye use na karein

	/**
	 * 3. Dangling Pointer (Memory Free Hone ke Baad):
	 * Kya Hai: Jab ek pointer kisi aisi memory location ko point karta rahe jo pehle hi delete ya destroy ho chuki hai.
	 * Kaise Banta Hai:
	 * 		1. Heap memory ko delete karne ke baad pointer ko nullptr set na karna.
	 * 		2. Kisi function ke local Stack variable ka address return karna.
	 *
	 */
	int *danglingPointer = new int(40); // Heap par memory bani at address 0x500
	delete danglingPointer;				// 0x500 free ho gayi, but danglingPointer k paas abhi bhi 0x500 hain and pointer aik DANGLING POINTER ban gaya hai

	danglingPointer = nullptr; // SOLUTION: delete karte hi nullptr set karein.

	/**
	 * 4. Void / Generic Pointer (void*):
	 * Kya Hai: Ek universal pointer jo kisi bhi data type (int, float, char, struct) ka address hold kar sakta hai.
	 * Limitation: Compiler ko nahi pata hota ki is address par kitne bytes padhne hain, isliye aap direct *vPtr ya vPtr++ nahi kar sakte—pehle typecast karna padta hai.
	 */

	int a = 100;
	double b = 5.5;

	void *voidPointer = &a;						// int ka address rakha
	cout << *(static_cast<int *>(voidPointer)); // Output: 10 (Typecast zaroori hai)

	voidPointer = &b;									// Ab double ka address rakha
	cout << *(static_cast<int *>(voidPointer)) << endl; // Output: 5.5

	/**
	 * 5. Double Pointer (int**):
	 * Kya Hai: Ek pointer jo kisi doosre pointer ka memory address store karta hai.
	 * Use Case: Dynamic 2D Arrays banane mein, ya kisi function ke andar se original pointer ko badalne mein (jaise Linked List ke head ko update karna).
	 */
	int value = 100;
	int *ptr1 = &value;
	int **ptr2 = &ptr1;

	cout << **ptr2 << endl; // Output: 100 (Do baar dereference)

	/**
	 * 6. Constant Pointers: 3 Variations
	 */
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

	/**
	 * 7. Function Pointer:
	 * Kya Hai: Functions bhi memory ke Code/Text Segment mein rehte hain, isliye unka bhi address hota hai. Function pointer us address ko store karta hai.
	 * Use Case: Callbacks, Event Handling, aur Custom Sorting rules pass karne ke liye.
	 */

	// Syntax: return_type (*pointer_name)(arg_types)
	int (*functionPointer)(int, int) = &multiply;

	cout << functionPointer(10, 20) << endl; // Ouput: 200

	/**
	 * Smart Pointers (<memory> — Modern C++ RAII)
	 * System Development aur modern C++ mein memory leaks se bachne ke liye raw new/delete ki jagah ye 3 pointers use hote hain:
	 * 		1. Unique Pointer
	 * 		2. Shared Pointer
	 * 		3. Weak Pointer
	 *
	 * 1. std::unique_ptr (Akela Malik / Exclusive Ownership):
	 * A unique_ptr is the only owner of its memory. The memory is freed when the unique_ptr goes out of scope,
	 * for example The memory is freed automatically when int main() function ends.
	 * Ek memory block ko sirf ek hi unique_ptr point kar sakta hai. Copy nahi ho sakta, sirf std::move() se ownership transfer hoti hai.
	 * Scope khatam hote hi automatically delete ho jata hai.
	 */
	unique_ptr<int> uniquePtr1 = make_unique<int>(100);
	// unique_ptr<int> uniquePtr2 = uniquePtr1 // Copy is forbidden
	unique_ptr<int> uniquePtr2 = std::move(uniquePtr1); // Ownership is transferred to uniquePointer2, And now the uniquePointer1 is now nullptr

	/**
	 * 2. Shared Pointer: std::shared_ptr (Shared Ownership)
	 * Multiple pointers ek hi memory ko share kar sakte hain. Andar ek Reference Counter chalta hai—jab aakhiri pointer destroy hota hai (count = 0), tab memory free hoti hai.
	 *
	 */
	shared_ptr<int> sharedPtr1 = make_shared<int>(200);
	shared_ptr<int> sharedPtr2 = sharedPtr1; // Reference count ab 2 hoga

	/**
	 * Weak Pointer:
	 * shared_ptr ke saath kaam karta hai par reference count nahi badhata. Do shared_ptr ke beech Circular Reference (memory leak) ko todne ke kaam aata hai.
	 * std::weak_ptr ek non-owning smart pointer hai jo kisi std::shared_ptr ke object ko sirf observe karta hai,
	 * bina uska reference count badhaye. Iska matlab yeh object ko delete hone se nahi rokta aur dangling pointer se bachata hai.
	 */

	weak_ptr<int> wp; // Non-owning observer

	{
		auto sp = make_shared<int>(99); // Object bana (Strong Count = 1)
		wp = sp;						// wp sirf observe kar raha hai (Strong Count abhi bhi 1)

		// Direct *wp allowed nahi hai; pehle .lock() se check karein
		if (auto temp = wp.lock())
		{
			cout << "Zinda hai: " << *temp << endl; // Output: Zinda hai: 99
		}
	} // 'sp' khatam -> Strong Count = 0 -> Object delete ho gaya!

	// Ab check karte hain ki object bacha hai ya nahi
	if (wp.expired())
	{
		cout << "Object delete ho chuka hai!" << endl; // Output: Object delete ho chuka hai!
	}

	return 0;
}