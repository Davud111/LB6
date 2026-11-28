#include <iostream>
#include <thread>
#include <mutex>
#include <barrier>
std::mutex A,B;
std::barrier syncPoint(2);
void task(int id) {
    syncPoint.arrive_and_wait();
    if(id==1) { std::scoped_lock lock(A,B); std::cout << "Thread 1: both locked\n"; }
    else { std::scoped_lock lock(B,A); std::cout << "Thread 2: both locked\n"; }
}
int main() {
    std::thread a(task,1), b(task,2);
    a.join(); b.join();
    std::cout << "Program finished\n";
}
