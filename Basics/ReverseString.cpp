
#include <iostream>
#include <string>
using namespace std;

// Method 1: ReverseString
string ReverseString(string name)
{

    string result = "";

    for (int i = static_cast<int>(name.length()) - 1; i >= 0; i--)
    {
        result += name.at(i);
    }

    return result;
}

// Method 2: ReverseStringUsingAppend
string ReverseStringUsingAppend(string name)
{

    string reverseString;
    reverseString.reserve(name.size());

    for (size_t i = name.length(); i > 0; i--)
    {
        reverseString.append(1, name.at(i - 1));
    }

    return reverseString;
}

int main()
{

    string name = "Mohammad Tofik";

    // Method 1: Calling ReverseString()
    string result1 = ReverseString(name);

    // Method 2: Calling ReverseStringUsingAppend()
    string result2 = ReverseStringUsingAppend(name);

    cout << "Original String: " << name << endl;

    cout << "Method 1 - ReverseString(): "
         << result1 << endl;

    cout << "Method 2 - ReverseStringUsingAppend(): "
         << result2 << endl;

    return 0;
}
