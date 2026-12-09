
---
<h3 align="center"><u>Polymorphism In C++</u></h3>

Polymorphism (Greek: Poly = Many, Morphs = Forms) C++ OOP ka sabse powerful pillar hai, jiska matlab hai ek hi interface (function ya operator) ka alag-alag situations mein alag-alag roop (behavior) dikhana.

SWE Interviews aur System Development mein Polymorphism sabse zyada poocha jane wala topic hai—kyunki yahan Static Binding vs. Dynamic Binding, **`virtual`** functions, **`vtable`** & **`vptr`** (Memory Internals), aur Virtual Destructor ka asli khel chalta hai.

Chaliye ise bilkul zero se system-level depth tak samajhte hain:

---

**1. Polymorphism ke 2 Main Types (Overview):**

<pre>
                        <b>POLYMORPHISM IN C++</b>
                       /                 \
<b>1. Compile-Time Polymorphism</b>       <b>2. Run-Time Polymorphism</b>
       <b>(Static / Early Binding)</b>           <b>(Dynamic / Late Binding)</b>
         /                  \                        |
  <b>Function Overloading</b>   <b>Operator Overloading</b>   <b>Virtual Functions (Overriding)</b>
</pre>

---

**2.** **Type 1: Compile-Time Polymorphism (Static Binding)**

Ismein compiler program run hone se pehle hi (compile time par) decide kar leta hai ki kaunsa function chalana hai. Isliye ismein zero runtime overhead hota hai (super fast!).

1. Function Overloading: Ek hi naam ke functions alag-alag parameters ke saath (jo hum pehle detail mein padh chuke hain).
2. Operator Overloading: C++ ke built-in operators (jaise `+,` `-,` `==,` `<<`) ko apni custom Class/Struct ke objects par kaam karne ke liye define karna.

**Operator Overloading Example (Complex Numbers Jodne ke Liye):**

```cpp
#include <iostream>
using namespace std;

class Complex {
public:
    int real, imag;
    Complex(int r = 0, int i = 0) : real(r), imag(i) {}

    // '+' operator ko overload kiya taaki do Complex objects jud sakein
    Complex operator+(const Complex& other) const {
        return Complex(this->real + other.real, this->imag + other.imag);
    }
};

int main() {
    Complex c1(3, 4), c2(5, 2);
    Complex c3 = c1 + c2; // Compiler ise internally 'c1.operator+(c2)' banata hai!
    cout << c3.real << " + " << c3.imag << "i\n"; // Output: 8 + 6i
    return 0;
}
```

---

**3. Type 2: Run-Time Polymorphism (Dynamic Binding & virtual Functions)**

Yeh OOP ki asli jaan hai! Ismein ek Base (Parent) Class ka Pointer ya Reference kisi Derived (Child) Class ke Object ko point karta hai, aur program chalte waqt (runtime par) decide hota hai ki kaunsa overridden function chalega.

**Problem:** Bina **`virtual`** Keyword ke Kya Hota Hai? (Object Slicing / Static Binding Trap)

```cpp
class Payment {
public:
    void process() { cout << "Generic Payment\n"; } // 'virtual' nahi lagaya!
};

class UPI : public Payment {
public:
    void process() { cout << "UPI Payment Processed!\n"; }
};

int main() {
    Payment* ptr = new UPI(); // Parent pointer pointing to Child object
    ptr->process();           // OUTPUT: "Generic Payment" (GALAT! Pointer ka type dekha gaya, object ka nahi)
    delete ptr;
}
```

**Solution:** **`virtual`** aur **`override`** Keywords

Jab Parent function ke aage **`virtual`** lagate hain, toh compiler pointer ke type ko dekhne ki jagah asli object (jo Heap/Stack par hai) ka function call karta hai!

```cpp
#include <iostream>
using namespace std;

class Payment {
public:
    // 'virtual' lagane se Runtime Polymorphism chalu ho gaya
    virtual void process() const {
        cout << "Processing Generic Payment...\n";
    }

    // Virtual Destructor (MUST HAVE - neeche explain kiya hai)
    virtual ~Payment() {}
};

class UPI : public Payment {
public:
    // 'override' (C++11) compiler ko check karne bolta hai ki signature Parent se match karta hai ya nahi
    void process() const override {
        cout << "Processing Instant UPI Payment!\n";
    }
};

class CreditCard : public Payment {
public:
    void process() const override {
        cout << "Processing Credit Card with OTP!\n";
    }
};

// Ek hi function sabhi payment types ko handle kar sakta hai!
void makeTransaction(const Payment& method) {
    method.process(); // Runtime par decide hoga ki UPI chalana hai ya CreditCard!
}

int main() {
    UPI upi;
    CreditCard cc;

    makeTransaction(upi); // Output: Processing Instant UPI Payment!
    makeTransaction(cc);  // Output: Processing Credit Card with OTP!
    return 0;
}
```

---

**4. System-Level Depth: `vtable` aur `vptr` Kaise Kaam Karte Hain? (Interview Gold!)**

**Interviewer zaroor poochega:** "C++ runtime par kaise pehchanta hai ki `Payment* ptr` ke andar `UPI` ka object hai ya `CreditCard` ka?"

**Jawab**: **`vtable`** (Virtual Table) aur **`vptr`** (Virtual Pointer) ke zariye!

1. VTABLE (Compile-Time par Banti Hai):
   - Jis bhi class mein kam se kam ek `virtual` function hota hai, compiler us class ke liye ek hidden lookup table banata hai jise **`vtable`** kehte hain (yeh Read-Only Data segment mein rehti hai).
   - Is table mein us class ke saare virtual functions ke memory addresses store hote hain:
     - `Payment` ki `vtable` → `[ &Payment::process ]`
     - `UPI` ki `vtable` → `[ &UPI::process ]`
     - `CreditCard` ki `vtable` → `[ &CreditCard::process ]`

2. VPTR (Run-Time par Har Object mein Add Hota Hai):
   - Jab kisi object ka constructor chalta hai, toh compiler secretly us object ke andar sabse pehle ek hidden pointer `vptr` daal deta hai, jo uski apni class ki `vtable` ko point karta hai!
   - (Isi wajah se agar kisi class mein `virtual` function ho, toh `sizeof(Object)` 8 bytes badh jata hai—64-bit system par `vptr` ka size!).

<pre>
   <b>STACK</b>                     <b>HEAP (UPI Object)</b>              <b>.rodata (UPI vtable)</b>
+------------+            +---------------------+          +---------------------+
| <b>ptr (0x50)</b> | ---------> | <b>vptr (8 bytes)</b>      | -------> | <b>&amp;UPI::process</b>       |
+------------+            | (UPI data members)  |          | <b>&amp;UPI::~UPI</b>          |
                          +---------------------+          +---------------------+
</pre>

- **Runtime Lookup:** Jab `ptr->process()` call hota hai, CPU:
     1. `ptr` ke zariye object ke `vptr` par jata hai.
     2. `vptr` se `UPI` ki `vtable` mein jata hai.
     3. Wahan se `&UPI::process` ka address uthakar function execute karta hai!

---

**5. Virtual Destructor Kyun Zaroori Hai? (Classic Memory Leak Trap!)**

Agar aap Parent pointer se Child object ko delete karte hain (`Payment* ptr = new UPI(); delete ptr;`):

- Agar Parent Destructor `virtual` NAHI hai: Sirf `~Payment()` chalega, aur `~UPI()` kabhi call nahi hoga! Agar `UPI` class ne koi memory allocate ki thi, toh woh leak ho jayegi (Undefined Behavior).

- Agar Parent Destructor **`virtual`** HAI (**`virtual ~Payment() {}`**): `vtable` ke zariye pehle Child ka `~UPI()` destructor chalega, aur phir Parent ka `~Payment()` chalega—100% clean destruction!

>(**Note:** Constructors kabhi virtual nahi ho sakte kyunki object banne se pehle vptr exist hi nahi karta).

---

**6. Pure Virtual Functions & Abstract Classes (Abstraction Pillar)**

Agar aap chahte hain ki Parent class (`Payment`) ka koi direct object na bana sake aur har Child class ko `process()` likhna mandatory ho, toh function ko `= 0` kar dein:

```cpp
class Shape { // Abstract Class (Iska object 'Shape s;' nahi ban sakta!)
public:
    virtual double area() const = 0; // Pure Virtual Function (Interface)
    virtual ~Shape() {}
};

class Circle : public Shape {
    double r;
public:
    Circle(double radius) : r(radius) {}
    double area() const override { return 3.14159 * r * r; } // Likha zaroori hai!
};
```

---
