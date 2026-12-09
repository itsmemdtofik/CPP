/**
 * @file        FunctionParameters.cpp
 * @author      Mohammad Tofik
 * @email       itsmemdtofik@gmail.com
 * @created     2026-12-07
 * @modified    2026-12-08
 *
 * @brief       Brief description
 */

#include <iostream>
#include <vector>
using namespace std;

/**
 * Function Parameters: All 4 Passing Mechanisms (Memory & Performance)
 */

// 1. Pass by Value: 'a' is copied; original remains untouched
void byValue(int a)
{
    a = 999;
}

// 2. Pass by Reference: 'b' is an alias; modifies original directly
void byReference(int &b)
{
    b = 999;
}

// 3. Pass by Const Reference: No copy (fast), read-only (safe)
void byConstRef(const vector<int> &nums)
{
    // nums.push_back(10); // COMPILER ERROR: Cannot modify const reference
    cout << "Vector size: " << nums.size() << endl;
}

// 4. Pass by Pointer: Can handle nullptr safely
void byPointer(int *ptr)
{
    if (ptr != nullptr)
    {
        *ptr = 777;
    }
}

// 5. Passing structure to a function
struct Car
{
    string brandName;
    int year;
};

void CarFunction(Car car)
{
    cout << "Brand: " << car.brandName << ", Year: " << car.year << endl;
}

// Passing a structure by reference, suing &
void updateYear(Car &car)
{
    car.year++;
}

int main()
{
    int x = 10, y = 20, z = 30;
    vector<int> bigData = {1, 2, 3, 4, 5};

    byValue(x);     // x is still 10
    byReference(y); // y becomes 999
    byConstRef(bigData);
    byPointer(&z);      // z becomes 777
    byPointer(nullptr); // Safe!

    cout << "x: " << x << ", y: " << y << ", z: " << z << endl;

    // Car car = *new Car({"Toyoto", 2020});

    Car car = {"Toyto", 2020}; // The year was 2020, now it become 2021
    updateYear(car);
    CarFunction(car);
    return 0;
}
