/*
===========================================================
SMART POINTERS IN C++
===========================================================

First understand the PROBLEM:

Before smart pointers, we used:

    int *p = new int(10);

Here:
- We create memory manually (like taking a toy 🧸)

But we MUST do:
    delete p;

If we forget:
- Memory is never freed ❌
- This is called MEMORY LEAK 😵

Real life:
You take toys every day but never return them
→ Room becomes full → no space → system crashes


-----------------------------------------------------------
SOLUTION: SMART POINTERS
-----------------------------------------------------------

Smart pointers are like RESPONSIBLE PEOPLE:

- They automatically clean memory 🧹
- When no one is using memory → it deletes it

We have 3 main types:
1. unique_ptr   → only ONE owner
2. shared_ptr   → MANY owners
3. weak_ptr     → observer (no ownership)
*/

#include <iostream>
#include <memory>
using namespace std;

/*
===========================================================
1️⃣ UNIQUE POINTER (ONLY ONE OWNER)
===========================================================

STORY:

You have one chocolate 🍫

- Only YOU can eat it
- You cannot share it
- If you give it to someone, you lose it

That is UNIQUE POINTER
*/

void uniquePointerDemo()
{
    // Create unique pointer
    unique_ptr<int> p1 = make_unique<int>(10);

    /*
    Here:
    p1 owns the memory

    Think:
    p1 = owner of chocolate
    */

    cout << "Value from p1: " << *p1 << endl;

    /*
    ❌ NOT ALLOWED (copy)
    unique_ptr<int> p2 = p1;

    Why?
    Because two people cannot own same chocolate
    */

    /*
    ✅ ALLOWED: TRANSFER OWNERSHIP
    */

    unique_ptr<int> p2 = std::move(p1);

    /*
    Now:
    p2 owns the memory
    p1 becomes EMPTY (like you gave chocolate away)

    Important:
    After move, NEVER use p1
    */

    if (p1 == nullptr)
    {
        cout << "p1 is now empty after move" << endl;
    }
    else
    {
        cout << "P1 is still holding the memory." << endl;
    }

    cout << "Value from p2: " << *p2 << endl;

    /*
    When p2 goes out of scope:
    → memory automatically deleted
    */
}

/*
===========================================================
2️⃣ SHARED POINTER (MULTIPLE OWNERS)
===========================================================

STORY:

You and your friends share a pizza 🍕

- Many people can eat it
- Pizza is finished ONLY when everyone is done

This is SHARED POINTER
*/

void sharedPointerDemo()
{
    shared_ptr<int> p1 = make_shared<int>(20);

    /*
    p1 is first owner

    Memory:
    count = 1
    */

    shared_ptr<int> p2 = p1;

    /*
    Now:
    p1 and p2 both own memory

    count = 2
    */

    cout << "Value: " << *p1 << endl;
    cout << "Owners count: " << p1.use_count() << endl;

    {
        shared_ptr<int> p3 = p1;

        /*
        Now:
        p1, p2, p3 → all owners

        count = 3
        */

        cout << "Inside block count: " << p1.use_count() << endl;
    }

    /*
    p3 is destroyed (out of scope)

    count becomes 2
    */

    cout << "After block count: " << p1.use_count() << endl;

    /*
    When count becomes 0:
    → memory is automatically deleted
    */
}

/*
===========================================================
⚠️ PROBLEM WITH SHARED POINTER (IMPORTANT)
===========================================================

Sometimes objects point to each other:

A → B
B → A

Then:
- count never becomes 0
- memory is NEVER deleted

This is called:
CIRCULAR DEPENDENCY 😵
*/

/*
===========================================================
3️⃣ WEAK POINTER (JUST OBSERVER)
===========================================================

STORY:

Your friends are eating pizza 🍕

You are just WATCHING 👀
- You are NOT eating
- You don't own the pizza

That is WEAK POINTER
*/

void weakPointerDemo()
{
    shared_ptr<int> p1 = make_shared<int>(30);

    weak_ptr<int> wp = p1;

    /*
    wp does NOT increase count

    count is still 1
    */

    cout << "Shared count: " << p1.use_count() << endl;

    /*
    weak_ptr cannot directly access value

    Because:
    It does not own memory
    */

    if (auto sp = wp.lock())
    {
        /*
        lock() creates temporary shared_ptr

        Now we can safely access value
        */

        cout << "Access through weak_ptr: " << *sp << endl;
    }

    /*
    If original memory is deleted:
    wp becomes invalid
    */
}

/*
===========================================================
MAIN FUNCTION
===========================================================
*/

int main()
{
    cout << "----- UNIQUE POINTER -----" << endl;
    uniquePointerDemo();

    cout << "\n----- SHARED POINTER -----" << endl;
    sharedPointerDemo();

    cout << "\n----- WEAK POINTER -----" << endl;
    weakPointerDemo();

    return 0;
}

/*
===========================================================
FINAL UNDERSTANDING (VERY IMPORTANT)
===========================================================

unique_ptr:
- Only one owner
- Cannot copy
- Can transfer ownership
- Automatically deletes memory

shared_ptr:
- Multiple owners
- Uses reference counting
- Deletes memory when count = 0

weak_ptr:
- Does NOT own memory
- Does NOT increase count
- Used to avoid circular dependency


===========================================================
SUPER SIMPLE MEMORY TRICK
===========================================================

unique_ptr → "Only me"
shared_ptr → "All of us"
weak_ptr   → "Just watching"


===========================================================
REAL INTERVIEW LINE
===========================================================

Smart pointers automatically manage dynamic memory.
unique_ptr ensures exclusive ownership,
shared_ptr allows shared ownership using reference counting,
and weak_ptr provides non-owning access to avoid circular dependencies.

===========================================================
END
===========================================================
*/
