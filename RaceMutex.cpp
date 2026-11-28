#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <barrier>
int counter{0};
std::mutex m;
std::barrier start(2);
constexpr int ITERATIONS = 100000;
void increment() {
    start.arrive_and_wait();
    for (int i=0; i<ITERATIONS; ++i) { std::lock_guard<std::mutex> lock(m); ++counter; }
}
int main() {
    auto t = std::chrono::steady_clock::now();
    std::thread a(increment), b(increment);
    a.join(); b.join();
    std::cout << "Expected: " << 2*ITERATIONS
              << " Actual: " << counter << " Time(ms): "
              << std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count() << std::endl;
}
