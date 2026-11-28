#include <iostream>
#include <thread>
#include <mutex>
#include <barrier>
std::mutex A,B;
std::barrier syncPoint(2);
void task(int id) {
    syncPoint.arrive_and_wait();
    std::lock_guard a(A);
    std::lock_guard b(B);
    std::cout << "Thread " << id << ": both locked\n";
}
int main() {
    std::thread a(task,1), b(task,2);
    a.join(); b.join();
    std::cout << "Program finished\n";
}
