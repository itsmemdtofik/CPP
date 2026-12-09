
---

<h3 align="center"><u>Inheritance In C++</u></h3>

Inheritance C++ OOP ka woh pillar hai jisme ek nayi class (Derived / Child Class) kisi pehle se bani class (Base / Parent Class) ki properties (variables) aur behaviors (functions) ko inherit (grahan) karti hai.

Iska sabse bada fayda Code Reusability hai—aapko ek hi common code baar-baar nahi likhna padta, aur aap IS-A Relationship (jaise Car IS-A Vehicle, Dog IS-A Animal) bana sakte hain.
Chaliye Inheritance ke saare 5 Types, Constructor/Destructor Execution Order, aur Diamond Problem (virtual inheritance) ko bilkul system-level depth mein samajhte hain:

---

**1. Basic Syntax & Visibility Modes (`public`, `protected`, `private`)**

```cpp
class ChildClass : <access_mode> ParentClass {
    // Child ke apne members
};
```

| Base Class ka Member | `public` Inheritance | `protected` Inheritance | `private` Inheritance (Default in `class`) |
| :--- | :--- | :--- | :--- |
| **`public`** | `public` | `protected` | `private` |
| **`protected`** | `protected` | `protected` | `private` |
| **`private`** | ❌ Not Accessible | ❌ Not Accessible | ❌ Not Accessible |

> **Note:** Real-world C++ mein 95% cases mein **`public`** inheritance hi use hoti hai.

---

**2. Inheritance ke 5 Main Types (With Code Examples)=>**


**Type 1: Single Inheritance (`A -> B`)**

Ek Parent class se sirf ek Child class inherit karti hai.

```cpp
class Vehicle {
public:
    void startEngine() { cout << "Engine started!\n"; }
};
```

**Type 2: Multilevel Inheritance (`A -> B -> C`)**
Ek chain banti hai—Grandparent → Parent → Child.

```cpp
class Animal { public: void eat() { cout << "Eating...\n"; } };
class Mammal : public Animal { public: void breathe() { cout << "Breathing...\n"; } };
class Dog : public Mammal { public: void bark() { cout << "Barking!\n"; } };
// Dog object ke paas eat(), breathe(), aur bark() teeno honge!
```

**Type 3: Multiple Inheritance (`A, B -> C`)**
Ek Child class ek saath do ya zyada Parent classes se inherit karti hai (Yeh feature Java mein classes ke liye nahi hai, par C++ mein hai!).

```cpp
class Camera { public: void takePhoto() { cout << "Photo clicked!\n"; } };
class Phone  { public: void makeCall()  { cout << "Calling...\n"; } };

class SmartPhone : public Camera, public Phone {
    // Iske paas Camera aur Phone dono ke features hain!
};
```

**Type 4: Hierarchical Inheritance (`A -> B, C, D`)**
Ek hi Parent class se multiple Child classes nikalti hain (jaise `Account` parent se `SavingsAccount` aur `CurrentAccount`).

```cpp
class Shape { public: void draw() { cout << "Drawing shape...\n"; } };
class Circle : public Shape {};
class Square : public Shape {};
```

**Type 5: Hybrid Inheritance (Combination — Jahan Diamond Problem Aati Hai!)**
Jab upar ke kisi bhi do types ko mix kiya jata hai (jaise Hierarchical + Multiple Inheritance), toh ek diamond shape banta hai.

**3. The Diamond Problem & Its Solution (`virtual` Inheritance) — Interview Favorite!**

**Problem Kya Hai?**

Sochiye ek Grandparent class `Device` hai, jisse do classes `Scanner` aur `Printer` inherit karti hain. Ab ek `Copier` class dono (`Scanner` aur `Printer`) se inherit karti hai:

<pre>
                            <b>Device  (powerOn())</b>
                            /    \
                      <b>Scanner    Printer</b>
                            \    /
                            <b>Copier</b>
</pre>

- **Bina `virtual` ke Kya Hoga?** `Copier` object ke andar `Device` ki 2 alag-alag copies ban jayengi (ek `Scanner` ke raaste se, ek `Printer` ke raaste se)!
- Jab aap `copierObj.powerOn();` call karenge, toh compiler Ambiguity Error dega: "Kaunsa `powerOn()` chalau—Scanner wala ya Printer wala?"

**Solution:** virtual Inheritance (virtual public Device)

Parent classes (`Scanner` aur `Printer`) mein `virtual` lagane se compiler `Copier` ke andar `Device` ki sirf ek hi shared copy banata hai!

```cpp
#include <iostream>
using namespace std;

class Device {
public:
    int id = 101;
    void powerOn() { cout << "Device Powered On! ID: " << id << endl; }
};

// 'virtual' lagane se Device ki sirf ek shared copy banegi
class Scanner : virtual public Device {};
class Printer : virtual public Device {};

class Copier : public Scanner, public Printer {};

int main() {
    Copier c;
    c.powerOn(); // Koi ambiguity nahi! Seedha chalega -> Output: Device Powered On! ID: 101
    return 0;
}
```

>**System Insight:** Under the hood, `virtual` inheritance ek hidden `vbptr` (Virtual Base Pointer) aur `vbtable` banata hai jo runtime par shared base class ka offset calculate karta hai.

---

**4. Constructor & Destructor Execution Order (Memory Rule!)**

Jab aap ek Child class ka object banate aur destroy karte hain, toh order hamesha fixed hota hai:

1. Constructor Order (Top-to-Bottom): Pehle Parent (Base) ka constructor chalta hai (kyunki Child ka base taiyar hona zaroori hai), phir Child (Derived) ka constructor chalta hai.

2. Destructor Order (Bottom-to-Top — Exact Reverse): Pehle Child destroy hota hai, phir Parent destroy hota hai.

```cpp
class Parent {
public:
    Parent()  { cout << "1. Parent Constructor\n"; }
    ~Parent() { cout << "4. Parent Destructor\n"; }
};

class Child : public Parent {
public:
    Child()   { cout << "2. Child Constructor\n"; }
    ~Child()  { cout << "3. Child Destructor\n"; }
};
```

>**Important:** Agar aap Child ke constructor se Parent ke Parameterized Constructor ko value bhejna chahte hain, toh Member Initializer List use karein: `Child(int x) : Parent(x) {}`.

---