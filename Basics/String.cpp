/**
size()
substr()
find()
insert()
erase()
append()
replace()
compare()
push_back()
pop_back()
stoi()
to_string()
getline()

*/

#include<iostream>
#include <string>
using namespace std;

int main(){
    string firstname = "Western Digital";
    string lastName = " SanDisk";

    string fullName = firstname + lastName;
    cout << "\t"+fullName <<"\n";

    string appendString = firstname.append(lastName);
    cout << " The append string is : " + appendString;

    //We can also get the length of the string using length() funtion
    cout << "\n The length of the string is : "<< fullName.length();

    //Tip: You might see some C++ programs that use the size() function to get the length of a string. 
    //This is just an alias of length(). It is completely up to you if you want to use length() or size():
    cout << "\n The size of the string using size() is : " << fullName.size();

    printf("\n");

    /** String Banane k Tarike*/
    string s1 = "Hello"; //Direct Initialization
    string s2("World"); // Constructor style
    string s3(5, 'A'); // "AAAAA" (5 Baar A)

    //Input lena (Space ka saath poori line)
    string fulllineinput;
    getline(cin, fulllineinput);
    cout << fulllineinput;

    string s = "Hello";

    // 1. Jodna (Concatenation / Append)
    s += " World";              // "Hello World"
    s.append("!!!");            // "Hello World!!!"
    s.push_back('?');           // End mein ek char add: "Hello World!!!?"
    s.pop_back();               // End se ek char hataya: "Hello World!!!"

    // 2. Beech mein daalna (Insert) -> s.insert(index, string)
    s.insert(5, " C++");        // "Hello C++ World!!!"

    // 3. Hatana (Erase) -> s.erase(start_index, length)
    s.erase(5, 4);              // Index 5 se 4 chars hataye -> "Hello World!!!"

    // 4. Badalna (Replace) -> s.replace(start_index, length, new_str)
    s.replace(6, 5, "India");   // "Hello India!!!"

    return 0;
}

/**

| Category                         | Function            | Syntax Example           | Description                | Return Type |
| -------------------------------- | ------------------- | ------------------------ | -------------------------- | ----------- |
| **Size / Capacity**              | size()              | s.size()                 | Number of characters       | size_t      |
|                                  | length()            | s.length()               | Same as size()             | size_t      |
|                                  | max_size()          | s.max_size()             | Max characters possible    | size_t      |
|                                  | capacity()          | s.capacity()             | Allocated memory capacity  | size_t      |
|                                  | resize()            | s.resize(n)              | Change string size         | void        |
|                                  | empty()             | s.empty()                | Checks if string empty     | bool        |
|                                  | clear()             | s.clear()                | Remove all characters      | void        |
| **Element Access**               | operator[]          | s[i]                     | Access character           | char        |
|                                  | at()                | s.at(i)                  | Safe access (bounds check) | char        |
|                                  | front()             | s.front()                | First character            | char        |
|                                  | back()              | s.back()                 | Last character             | char        |
| **Modification**                 | append()            | s.append("abc")          | Add string at end          | string&     |
|                                  | push_back()         | s.push_back('a')         | Add one character          | void        |
|                                  | pop_back()          | s.pop_back()             | Remove last character      | void        |
|                                  | insert()            | s.insert(pos,"abc")      | Insert at position         | string&     |
|                                  | erase()             | s.erase(pos,len)         | Remove characters          | string&     |
|                                  | replace()           | s.replace(pos,len,"x")   | Replace substring          | string&     |
|                                  | swap()              | s1.swap(s2)              | Swap two strings           | void        |
| **Substring**                    | substr()            | s.substr(pos,len)        | Extract substring          | string      |
|                                  | copy()              | s.copy(arr,len,pos)      | Copy into char array       | size_t      |
| **Searching**                    | find()              | s.find("abc")            | First occurrence           | size_t      |
|                                  | rfind()             | s.rfind("abc")           | Last occurrence            | size_t      |
|                                  | find_first_of()     | s.find_first_of("ae")    | First matching char        | size_t      |
|                                  | find_last_of()      | s.find_last_of("ae")     | Last matching char         | size_t      |
|                                  | find_first_not_of() | s.find_first_not_of("a") | First non-match            | size_t      |
|                                  | find_last_not_of()  | s.find_last_not_of("a")  | Last non-match             | size_t      |
| **Comparison**                   | compare()           | s1.compare(s2)           | Compare strings            | int         |
| **Concatenation**                | operator+           | s1 + s2                  | Join strings               | string      |
|                                  | operator+=          | s += "abc"               | Append string              | string&     |
| **Conversion (String → Number)** | stoi()              | stoi("123")              | string → int               | int         |
|                                  | stol()              | stol("123")              | string → long              | long        |
|                                  | stoll()             | stoll("123")             | string → long long         | long long   |
|                                  | stof()              | stof("1.2")              | string → float             | float       |
|                                  | stod()              | stod("1.2")              | string → double            | double      |
| **Conversion (Number → String)** | to_string()         | to_string(10)            | number → string            | string      |
| **Iterators**                    | begin()             | s.begin()                | Iterator to start          | iterator    |
|                                  | end()               | s.end()                  | Iterator to end            | iterator    |
|                                  | rbegin()            | s.rbegin()               | Reverse begin              | iterator    |
|                                  | rend()              | s.rend()                 | Reverse end                | iterator    |
| **C-Style Access**               | c_str()             | s.c_str()                | Convert to const char*     | const char* |
|                                  | data()              | s.data()                 | Character array pointer    | const char* |
| **Input / Output**               | getline()           | getline(cin,s)           | Read full line             | istream&    |

*/