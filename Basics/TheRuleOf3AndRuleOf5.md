
---
<h3 align="center"><u>The Rule of 3 / Rule of 5 & Move Semantics (std::move, Rvalue &&) — Modern C++ ki speed aur custom memory management ka core </u></h3>

Modern C++ (C++11+) ki sabse badi taqat—jiski wajah se yeh systems engineering aur HFT (High-Frequency Trading) mein raj karti hai—woh hai Move Semantics aur The Rule of 5.

Jab aap apni class mein khud memory manage karte hain (jaise raw pointers `new`/`delete` ke saath), toh compiler ke default functions aapke program ko crash kar sakte hain ya slow bana sakte hain. Isi ko solve karne ke liye Rule of 3 aur Rule of 5 banaye gaye hain.

Chaliye ise bilkul zero se system-level depth tak—Lvalues vs Rvalues, `std::move`, aur ek complete working class ke saath samajhte hain:

---

**1. Foundation: Lvalue vs. Rvalue (`&` vs `&&`)**

Move semantics samajhne se pehle yeh do shabd clear hone zaroori hain:

- **Lvalue** (Locator Value): Ek aisa object jiska naam aur ek permanent memory address hota hai. Yeh assignment `=` ke left side mein aa sakta hai.
  - Example: `int x = 10;` (`x` ek Lvalue hai; aap `&x` nikal sakte hain).

- **Rvalue** (Right Value / Temporary): Ek temporary value jiska koi naam nahi hota aur jo us line ke khatam hote hi destroy hone wali hai.
  - Example: `10`, `x + y`, ya kisi function ka return value `getTempVector()`.

```cpp
int a = 10;
int& lref = a;       // Lvalue Reference (&) -> Sirf Lvalue ko pakad sakta hai
// int& bad = 20;    // ERROR! Normal reference temporary Rvalue ko nahi pakad sakta

int&& rref = 20;     // Rvalue Reference (&&) -> Sirf temporary Rvalue ko pakadta hai!
```

>**Asli Idea:** Agar koi object (`rref`) agle hi pal marne wala hai (temporary hai), toh uska data mehngi Deep Copy karne ke bajay hum uske Heap pointers ko chura (steal/move) sakte hain!

---

**2. The Rule of 3 (Classic C++98)**

Rule of 3 kehta hai: Agar aapki class koi resource (jaise Heap memory `int*`, file handle, ya socket) khud manage kar rahi hai, toh aapko ye 3 special functions khud likhne hi padenge (compiler ke default par bharosa nahi kar sakte):

1. **Destructor** (`~MyClass()`): Heap memory free karne ke liye (taaki Memory Leak na ho).

2. **Copy Constructor** (**`MyClass(const MyClass& other)`**): Deep Copy karne ke liye (taaki Shallow Copy se Double Free crash na ho).

3. **Copy Assignment Operator** (**`MyClass& operator=(const MyClass& other)`**): Pehle se bane object mein doosre object ka data Deep Copy karne ke liye (`obj1 = obj2;`).

---

**3. The Rule of 5 & Move Semantics (Modern C++11+)**

C++11 mein performance badhane ke liye Rule of 3 ko upgrade karke Rule of 5 banaya gaya, jisme 2 Move functions aur jode gaye:

4. **Move Constructor** (**`MyClass(MyClass&& other) noexcept`**): Temporary object se memory pointer chura kar naya object banata hai (Zero Heap allocation!).
5. **Move Assignment Operator** (**`MyClass& operator=(MyClass&& other) noexcept`**): Apni purani memory delete karke temporary object ka pointer chura leta hai (`obj1 = std::move(obj2);`).

---

**4. Visual Diagram: Copy vs. Move (Andar Kya Hota Hai?)**

Maan lijiye `b1` ke paas Heap par 10 lakh integers ka array (`0x500`) hai:

**Copy Constructor (`Box b2 = b1;`) — Slow!**

<pre>
b1 [ 0x500 ] ---> [ 10 Lakh Integers ]
b2 [ 0x900 ] ---> [ 10 Lakh Integers ] (Nayi Heap memory bani + poora data copy hua)
</pre>

**Move Constructor (`Box b2 = std::move(b1);`) — Instant O(1)!**

<pre>
b1 [ nullptr ]    (b1 khali ho gaya; iska destructor ab kuch delete nahi karega)
b2 [ 0x500 ] ---> [ 10 Lakh Integers ] (Sirf 8-byte pointer transfer hua!)
</pre>

---

**5. Complete Production-Grade Example (All 5 Functions Together)**

```cpp
#include <iostream>
#include <algorithm> // std::copy ke liye
using namespace std;

class DynamicArray {
private:
    int* data;
    size_t size;

public:
    // Normal Constructor
    DynamicArray(size_t s) : size(s), data(new int[s]) {
        cout << "[Constructor] Allocated " << size << " ints on Heap\n";
    }

    // 1. DESTRUCTOR
    ~DynamicArray() {
        delete[] data; // Agar data nullptr hai, toh delete[] safely kuch nahi karta
        cout << "[Destructor] Freed memory\n";
    }

    // 2. COPY CONSTRUCTOR (Deep Copy - Lvalue ke liye)
    DynamicArray(const DynamicArray& other) : size(other.size), data(new int[other.size]) {
        copy(other.data, other.data + size, data);
        cout << "[Copy Constructor] Deep copied " << size << " ints (Expensive!)\n";
    }

    // 3. COPY ASSIGNMENT OPERATOR (Lvalue ke liye)
    DynamicArray& operator=(const DynamicArray& other) {
        cout << "[Copy Assignment] Called\n";
        if (this == &other) return *this; // Self-assignment guard (a = a)

        delete[] data;                    // Purani memory saaf ki
        size = other.size;
        data = new int[size];             // Nayi memory banai
        copy(other.data, other.data + size, data);
        return *this;
    }

    // 4. MOVE CONSTRUCTOR (Pointer Stealing - Rvalue '&&' ke liye)
    // 'noexcept' lagana zaroori hai taaki std::vector reallocation mein ise use kare!
    DynamicArray(DynamicArray&& other) noexcept : data(other.data), size(other.size) {
        other.data = nullptr; // Purane object ko khali (null) chhod diya taaki destructor memory na udaye!
        other.size = 0;
        cout << "[Move Constructor] Stole pointer in O(1) time (Super Fast!)\n";
    }

    // 5. MOVE ASSIGNMENT OPERATOR (Rvalue '&&' ke liye)
    DynamicArray& operator=(DynamicArray&& other) noexcept {
        cout << "[Move Assignment] Called\n";
        if (this == &other) return *this; // Self-move guard

        delete[] data;        // Apni purani memory free ki
        data = other.data;    // Doosre ka pointer chura liya
        size = other.size;

        other.data = nullptr; // Doosre ko null kar diya
        other.size = 0;
        return *this;
    }
};

int main() {
    DynamicArray arr1(1000);             // Normal Constructor

    DynamicArray arr2 = arr1;            // Copy Constructor chalega (kyunki arr1 Lvalue hai)
    
    // std::move(arr1) sirf ek typecast hai jo Lvalue 'arr1' ko Rvalue (&&) mein badal deta hai!
    DynamicArray arr3 = std::move(arr1); // Move Constructor chalega! (arr1 ab nullptr hai)

    DynamicArray arr4(50);
    arr4 = std::move(arr2);              // Move Assignment chalega!

    return 0;
}
```

---

**6. Interviewer ke 3 Sabse Favorite Questions**

1. **`std::move(x)` memory mein kya move karta hai?**
   - Jawab: Kuch bhi nahi! `std::move` runtime par ek byte bhi move nahi karta. Yeh sirf ek compile-time `static_cast<T&&>(x)` hai jo ek Lvalue ko Rvalue reference mein badal deta hai, taaki compiler Copy Constructor ki jagah Move Constructor ko call kare.
2. **Move functions ke aage `noexcept` likhna kyun zaroori hai?**
   - Jawab: Jab std::vector apni capacity double karta hai, toh woh elements ko nayi jagah shift karta hai. Agar Move Constructor `noexcept` marked nahi hai, toh exception safety guarantee banaye rakhne ke liye `vector` Move ki jagah slow Copy Constructor use karta hai!
3. **The Rule of Zero Kya Hai?**
   - Jawab: Modern C++ kehta hai ki apni classes mein raw pointers (`int*`) rakho hi mat—unke badle `std::unique_ptr` ya `std::vector` use karo. Jab aapki class mein koi raw resource nahi hoga, toh aapko upar ke 5 mein se ek bhi function nahi likhna padega (The Rule of Zero)!

---