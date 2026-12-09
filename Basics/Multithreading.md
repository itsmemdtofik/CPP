
---

<h3 align="center"> <u> Multithreading in C++ </u></h3>

C++11 se pehle multithreading ke liye OS-specific libraries (jaise Linux par **`pthreads`** ya Windows par **`Win32 API`**) use karni padti thi, par Modern C++ (**`<thread>`**, **`<mutex>`**) ne portable, high-performance multithreading ko language ka standard hissa bana diya hai.

Systems Engineering aur SWE Interviews mein multithreading ka matlab hai ek hi process ke andar multiple CPU cores par ek saath code chalana, aur saath hi shared memory ko corrupt hone se bachana.

Chaliye ise **Memory Architecture**, **`std::thread`**, **Race Conditions**, aur **`std::mutex` (RAII Locks)** ke saath bilkul depth mein samajhte hain:

---

**1. Memory mein Andar Kya Hota Hai? (Process vs. Threads)**

Jab aap ek multithreaded C++ program chalate hain, toh RAM mein segments aise share hote hain:

<pre>
+-------------------------------------------------------------------+
|                        <b>C++ PROCESS (RAM)</b>                          |
|                                                                   |
|  <b>[ Thread 1 Stack ]</b>    <b>[ Thread 2 Stack ]</b>    <b>[ Thread 3 Stack ]</b>   |  &lt;-- Har thread ka APNA Stack
|  (Local vars, calls)   (Local vars, calls)   (Local vars, calls)  |      (Isolated &amp; Safe)
|                                                                   |
|  ===============================================================  |
|  <b>[         SHARED HEAP MEMORY (new, vector, objects)          ]</b>   |  &lt;-- Sab Threads SHARE karte hain
|  <b>[         SHARED GLOBAL / DATA / BSS SEGMENT                 ]</b>   |      (Yahin Race Condition hoti hai!)
|  <b>[         SHARED CODE / TEXT SEGMENT                         ]</b>   |
+-------------------------------------------------------------------+
</pre>

- **Private per Thread:** Har thread ka apna Stack aur apna **CPU Registers / Program Counter** hota hai.
- **Shared Across Threads:** **Heap, Global/Static variables, aur Code segment** saare threads milkar share karte hain—aur isi sharing se Race Condition paida hoti hai!

---

**2. `std::thread` (`<thread>` header) — Thread Banana aur Manage Karna**

Jab aap **`std::thread t(func);`** banate hain, toh woh turant run hona shuru ho jata hai. Program khatam hone se pehle aapko har thread ke liye do mein se ek kaam karna zaroori hai, warna program **`std::terminate()`** ke saath crash ho jayega:

1. **`t.join()`**: Main thread yahan ruk kar wait karega jab tak **`t`** apna kaam poora nahi kar leta (Blocking).
2. **`t.detach()`**: Thread ko background (Daemon) mein chhod deta hai; main thread uska wait nahi karta.

```cpp
#include <iostream>
#include <thread>
using namespace std;

void downloadFile(string fileName, int sizeMB) {
    cout << "Downloading " << fileName << " (" << sizeMB << " MB) on Thread ID: " 
         << this_thread::get_id() << "\n";
}

int main() {
    // 1. Thread create kiya (Functions, Lambdas, ya Member functions pass kar sakte hain)
    thread t1(downloadFile, "movie.mp4", 1024);
    
    // 2. Lambda function ke saath thread
    thread t2([]() {
        cout << "Background logging on Thread ID: " << this_thread::get_id() << "\n";
    });

    // 3. Main thread ko dono ke khatam hone ka wait karwana zaroori hai
    t1.join();
    t2.join();

    cout << "All tasks completed!\n";
    return 0;
}
```

> (**Important Trap:** Agar aap thread mein kisi variable ko Reference se bhejna chahte hain, toh direct **`thread t(func, x);`** likhne se woh copy ho jayega—aapko **`std::ref(x)`** likhna padta hai!)

---

**3. Race Condition Kya Hoti Hai? (The Biggest Bug in Systems)**

Jab do ya zyada threads ek hi shared variable ko ek hi samay par read aur modify karte hain, toh final result is baat par depend karta hai ki OS ne kis thread ko pehle CPU diya—isi unpredictable bug ko `Race Condition` kehte hain.

**Assembly Level par Kyun Hota Hai? (`counter++` Atomic Nahi Hai!)**

Aapko lagta hai counter++ ek single step hai, par CPU ke liye yeh 3 alag machine instructions hain:

1. **LOAD**: RAM se counter ki value (0) CPU register mein lao.
2. **ADD**: Register mein +1 karo (1).
3. **STORE**: Wapas RAM mein 1 likho.

Agar Thread 1 aur Thread 2 dono ek saath **`0`** load kar lein, dono **`+1`** karein, aur dono **`1`** wapas RAM mein likh dein—toh 2 baar increment hone ke baad bhi value **`1`** hi reh jayegi (Ek update gayab!).

---

**4. Solution: `std::mutex` aur RAII Locks (`<mutex>` header)**

**Mutex (Mutual Exclusion)** ek digital tala (lock) hai. Ek samay par sirf ek hi thread mutex ko lock karke **Critical Section** (shared data) ke andar ja sakta hai; baaki threads bahar line mein wait karte hain.

**Golden Rule:** Kabhi bhi manual **`mtx.lock()`** aur **`mtx.unlock()`** mat likhein!

Agar **`lock()`** aur **`unlock()`** ke beech mein koi **Exception** aa gayi ya function jaldi return ho gaya, toh mutex hamesha ke liye locked reh jayega (**Deadlock**).

Isliye Modern C++ mein **RAII Lock Wrappers** use karte hain:

1. **`std::lock_guard<<std::mutex>>`**: Constructor mein lock lagata hai aur scope } khatam hote hi Destructor mein automatically unlock kar deta hai (Fastest, zero overhead).
2. **`std::unique_lock<<std::mutex>>`**: Thoda heavy hai, par isse aap beech mein manually .**`unlock()`** kar sakte hain aur Condition Variables ke saath use kar sakte hain.

**Complete Working Example (Race Condition Fixed with `lock_guard`):**

```cpp
#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

int sharedCounter = 0; // Shared Global Data
mutex mtx;             // Mutex to protect sharedCounter

void incrementTask(int iterations) {
    for (int i = 0; i < iterations; i++) {
        // RAII Lock: Scope shuru hote hi lock, aur '}' par automatically unlock!
        lock_guard<mutex> lock(mtx);
        sharedCounter++; // Critical Section (Ab 100% Thread-Safe hai!)
    }
}

int main() {
    thread t1(incrementTask, 100000);
    thread t2(incrementTask, 100000);

    t1.join();
    t2.join();

    // Bina mutex ke yahan 134521 jaisa random galat number aata; Mutex ke saath exact 200000 aayega!
    cout << "Final Counter: " << sharedCounter << endl;
    return 0;
}
```

---

**5. Bonus System Concept: `std::atomic` (Lock-Free Speed!)**

Sirf ek integer (`counter++`) ko protect karne ke liye `std::mutex` lagana thoda slow hota hai (kyunki OS thread ko sleep/wake karta hai). Simple variables ke liye C++ `std::atomic<int> (<atomic>` header) deta hai, jo hardware CPU instructions (`LOCK XADD`) ka use karke **bina kisi lock ke** thread-safety deta hai:

```cpp
#include <atomic>
atomic<int> fastCounter(0); // Lock-free thread-safe integer!
// fastCounter++;           // 100% Atomic & Super Fast!
```

---

**Interview Quick Checklist (Deadlock & Best Practices)**

- **Deadlock Kya Hai?** Jab Thread 1 ne **`Mutex A`** lock kiya ho aur **`Mutex B`** ka wait kar raha ho, aur Thread 2 ne **`Mutex B`** lock kiya ho aur **`Mutex A`** ka wait kar raha ho—dono hamesha ke liye atak jate hain!

- **Deadlock Prevention:** Hamesha saare threads mein mutexes ko same order mein lock karein, ya C++17 ka **`std::scoped_lock lock(mtx1, mtx2)`**; use karein jo deadlock-free tarike se multiple mutexes ko ek saath lock karta hai.

> (**Note:** Linux par `g++` se compile karte waqt `-pthread` flag lagana zaroori hota hai:)

```bash
g++ -std=c++17 -pthread main.cpp
```

---
