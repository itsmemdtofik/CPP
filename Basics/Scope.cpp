/**
 * @file        Scope.cpp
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
 * !Scope: C++ mein Scope ka matlab hai kisi variable, function, ya object ka "daayra (visibility area)" —
 * yani aapke code ke kis hisse mein us naam ko pehchana aur use kiya ja sakta hai.
 *
 * Scope ko samajhne ke liye do cheezon ka fark bilkul clear hona chahiye (yeh interviews mein zaroor poochte hain):
 * 		1. Scope (Visibility): Variable code mein kahan-kahan dikhai dega (Compile-time rule).
 * 		2. Lifetime (Storage Duration): Variable RAM mein kab se kab tak zinda rahega (Runtime rule).
 *
 * We have 5 Main Types Of Scope in C++
 *
 * 1. Local / Block Scope ({ ... })
 * 2. Function Parameter Scope
 * 3. Global / Namespace Scope
 * 4. Class / Struct Scope
 * 5. Function Scope (Sirf goto Labels ke Liye)
 */

/**
 * !Function Parameter Scope:
 * Function Parameter Scope ka matlab hai ki function ke parentheses ( ... ) mein jo parameters likhe jate hain,
 * woh function ki body { ... } ke andar ek local variable ki tarah kaam karte hain.
 * Function start hote hi inhe Stack par memory milti hai, aur return hote hi yeh destroy ho jate hain.
 */

// 'x' aur 'y' ka scope sirf addNumbers() function ke andar tak hai
int addNumbers(int x, int y)
{
    int sum = x + y; // 'x' aur 'y' poore function mein kahin bhi use ho sakte hain

    if (sum > 10)
    {
        // Inner block ke andar bhi 'x' aur 'y' visible hain
        cout << "x ki value: " << x << ", y ki value: " << y << endl;
    }

    // int x = 50; // ERROR! Parameter ke naam se same local variable nahi bana sakte (Redefinition error)

    return sum;
} // Yahan 'x', 'y', aur 'sum' teeno Stack se pop (delete) ho jayenge!

int main(int argc, char const *argv[])
{
    /**
     * 1. Local / Block Scope ({ ... }):
     * Jo variable kisi curly braces { } ke andar (jaise function, if block, ya for loop) banta hai, uska scope sirf unhi braces ke andar tak hota hai.
     * 	=>Memory: Yeh Stack par banta hai aur closing brace } aate hi destroy ho jata hai.
     *
     */

    int a = 10; // 'a' ka scope poore main() mein hai

    if (true)
    {
        int b = 20;            // 'b' ka scope sirf is 'if' block tak hai
        cout << a + b << endl; // Valid: 30
    }

    // cout << b; // ERROR! 'b' yahan mar chuka hai (Out of scope)

    int result = addNumbers(7, 8);
    cout << "Result: " << result << endl; // Output: 15

    // cout << x; // COMPILER ERROR! 'x' ka scope sirf addNumbers() tak tha, main() ise nahi jaanta

    return 0;
}