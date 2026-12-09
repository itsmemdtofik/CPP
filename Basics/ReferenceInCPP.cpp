/**
 * @file        ReferenceInCPP.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-07
 * @modified    2026-12-07
 *
 * @brief       Brief description
 */

#include <iostream>
using namespace std;

int main(int argc, char const *argv[])
{
     /**
      * Creating References:
      * A reference variable is an alias for an existing variable.
      * It is created using the & operator: you can use either food or meal to refer to the same value
      * string &meal = food; ka matlab hai ki meal koi naya variable nahi hai,
      * balki pehle se maujood variable food ka ek "doosra naam" (Reference / Alias) hai.
      * Dono (food aur meal) RAM mein ek hi memory location ko point karte hain.
      * Agar aap meal ko badlenge, toh food bhi apne aap badal jayega!
      */

     string food = "Pizza"; // Original variable (Memory mein ek dabba bana)
     string &meal = food;   // Reference variable (Usi dabbe par ek naya label lag gaya)

     cout << food << endl; // Output: Pizza
     cout << meal << endl; // Output: Pizza

     // Ab 'meal' ko change karte hain:
     meal = "Burger";

     // Dono ki value badal gayi!
     cout << food << endl; // Output: Burger
     cout << meal << endl; // Output: Burger

     // Memory Address check karein (Dono ka bilkul SAME hoga!):
     cout << &food << endl; // Example: 0x7ffee4b2
     cout << &meal << endl; // Example: 0x7ffee4b2

     /**
      * 3-Zaroori Rules (Jo Har C++ Programmer ko Pata Hone Chahiye):
      *
      * 1. Zero Extra Memory: meal ke liye RAM mein koi alag jagah nahi banti.
      * Isliye jab hum kisi function mein bada data (jaise 10,000 numbers ka vector ya lambi string) bhejte hain,
      * toh void func(string &s) likhte hain taaki poora data copy na ho aur program super fast chale.
      *
      * 2. Banate Hi Value Dena Zaroori Hai: Aap string &meal; likh kar khaali nahi chhod sakte—use banate waqt hi kisi variable se jodna (= food) zaroori hai.
      *
      * 3. Ek Baar Jud Gaya Toh Badal Nahi Sakta: meal ab poori zindagi food ka hi reference rahega.
      * Agar aap baad mein meal = drink; likhenge, toh meal kisi naye variable se nahi judega,
      * balki food ke andar drink ki value copy ho jayegi!
      *
      * (Note: Yahan & ka matlab "Address-of" nahi hai—jab & kisi data type ke saath declaration mein lagta hai jaise string &meal,
      * toh woh Reference banata hai; jab kisi variable ke aage lagta hai jaise &food, toh woh Memory Address nikalta hai!)
      */

     return 0;
}