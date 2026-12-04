#include <iostream>
#include <thread>
using namespace std;

/*
Thread function 1
*/
void task1() {
    for (int i = 0; i < 5; i++) {
        cout << "Task 1 running\n";
    }
}

/*
Thread function 2
*/
void task2() {
    for (int i = 0; i < 5; i++) {
        cout << "Task 2 running\n";
    }
}

int main() {
    /*
    Create threads
    */
    thread t1(task1); // thread 1
    thread t2(task2); // thread 2

    /*
    Join threads (wait for them to finish)
    */
    t1.join();
    t2.join();

    return 0;
}
