
#include <iostream>
#include <vector>
using namespace std;

int main()
{

    int age = 100;
    int *ptr = &age;

    cout << "Age ki value: " << age << endl;              // Output: 25
    cout << "Age ka address: " << &age << endl;           // Output: 0x7ffee4b2 (Example address)
    cout << "Pointer mein kya hai: " << ptr << endl;      // Output: 0x7ffee4b2 (Same address)
    cout << "Pointer se value nikalna: " << *ptr << endl; // Output: 25 (Dereferencing)

    /**
     * 1. & (Address-of operator): Kisi variable ka address nikalne ke liye (&age).
     * 2. * (Dereference operator): Pointer ke paas jo address hai, us address par jaakar asli value padhne ya badalne ke liye (*ptr).
     *
     */

    string filename = "Jhon";
    string lastname = "Tofik";

    string fullename = filename.append(lastname);

    cout << fullename;

    std::vector<int> nums = {1, 2, 4};
    nums.push_back(10);
    for (auto num : nums)
    {
        cout << num << endl;
    }

    /**
     * Array
     */

    string cars[5] = {"Volvo", "BMW", "Ford", "Mazda", "Tesla"};

    for (int i = 0; i < 5; i++)
    {
        cout << cars[i] << "\n";
    }

    return 0;
}

/**
 * Line 1: #include <iostream> is a header file library that lets us work with input and output objects, such as cout (used in line 5).
 * Header files add functionality to C++ programs.
 * Line 2: using namespace std means that we can use names for objects and variables from the standard library.
 * Line 3: A blank line. C++ ignores white space. But we use it to make the code more readable.
 * Line 4: Another thing that always appear in a C++ program is int main(). This is called a function. Any code inside its curly brackets {} will be executed.
 * Line 5: cout (pronounced "see-out") is an object used together with the insertion operator (<<) to output/print text. In our example, it will output "Hello World!".
 * !Note: C++ is case-sensitive: "cout" and "Cout" has different meaning.
 * !Note: The body of int main() could also been written as: int main () { cout << "Hello World! "; return 0; }
 */