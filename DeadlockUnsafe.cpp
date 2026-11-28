#include <iostream>
#include <thread>
#include <mutex>
#include <barrier>
std::mutex A,B;
std::barrier syncPoint(2);
void task(int id) {
    if(id==1) {
        std::lock_guard a(A);
        std::cout << "Thread 1: A locked" << std::endl;
        syncPoint.arrive_and_wait();
        std::cout << "Thread 1: waiting for B" << std::endl;
        std::lock_guard b(B);
    } else {
        std::lock_guard b(B);
        std::cout << "Thread 2: B locked" << std::endl;
        syncPoint.arrive_and_wait();
        std::cout << "Thread 2: waiting for A" << std::endl;
        std::lock_guard a(A);
    }
}
int main() {
    std::thread a(task,1), b(task,2);
    a.join(); b.join();
    std::cout << "Program finished\n";
}
