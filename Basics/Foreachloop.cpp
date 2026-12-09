/**
 * @file        Foreachloop.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-06
 * @modified    2026-12-06
 *
 * @brief       Brief description
 *
 *
 */

#include <iostream>
#include <vector>
#include <map>
using namespace std;

int main()
{

	vector<int> nums = {10, 20, 30, 40};

	for (int num : nums)
	{
		cout << num << " ";
	}

	vector<string> names = {"Rahul", "Priya"};

	// 1. Copy banegi (Slow for strings) + Original change nahi hoga
	for (string s : names)
	{
		s += " Ji";
	} // names abhi bhi {"Rahul", "Priya"} hai

	// 2. Reference (Fast!) + Original change hoga
	for (auto &s : names)
	{
		s += " Ji";
	} // Ab names = {"Rahul Ji", "Priya Ji"} ban gaya!

	// 3. Const Reference (Fastest & Safest for Reading)
	for (const auto &s : names)
	{
		cout << s << endl; // Na copy bani, na galti se modify hoga
	}

	/**
	 * map aur pair ke Saath (Structured Bindings — C++17)
	 * map ke andar har element ek std::pair<Key, Value> hota hai.
	 * C++17 mein aap ise seedha [key, val] mein tod sakte hain:
	 */

	map<string, int> marks = {{"Aman", 90}, {"Neha", 95}};

	// Purana C++ tarika
	for (const auto &p : marks)
	{
		cout << p.first << ": " << p.second << endl;
	}

	// Modern C++17 tarika (Structured Bindings - Super Clean!):
	for (const auto &[name, score] : marks)
	{
		cout << name << "Scored: " << score << endl;
	}

	return 0;
}
