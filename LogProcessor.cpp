#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <string>
#include <chrono>
#include <vector>
#include <fstream>
#include <random>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>
struct Log { int id; std::string time, text; };
std::queue<Log> q;
std::mutex qm, om;
std::condition_variable cv;
bool finished=false;
int peak=0;
std::vector<int> counts(13);
std::ofstream file;
void producer(bool notify) {
    std::mt19937 gen(42);
    const std::string texts[]={"INFO: service started", "WARN: high load", "ERROR: connection lost", "INFO: backup complete"};
    for(int i=1;i<=12;++i) {
        auto now=std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::tm tm=*std::localtime(&now); // only producer calls localtime
        std::ostringstream stamp; stamp<<std::put_time(&tm,"%Y-%m-%d %H:%M:%S");
        { std::lock_guard lock(qm); q.push({i,stamp.str(),texts[gen()%4]}); peak=std::max(peak,int(q.size())); }
        { std::lock_guard lock(om); std::cout<<"[Producer] Created #"<<i<<'\n'; }
        if(notify) cv.notify_one();
        std::this_thread::sleep_for(std::chrono::milliseconds(80));
    }
    { std::lock_guard lock(qm); finished=true; }
    cv.notify_all();
}
void consumer(int id,int delay) {
    while(true) {
        Log item;
        { std::unique_lock lock(qm); cv.wait(lock,[]{return !q.empty()||finished;});
          if(q.empty()&&finished) break;
          item=q.front(); q.pop(); }
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
        { std::lock_guard lock(om);
          file<<item.id<<" | "<<item.time<<" | "<<item.text<<" | consumer "<<id<<'\n';
          ++counts[item.id];
          std::cout<<"[Consumer "<<id<<"] Saved #"<<item.id<<" "<<item.text<<'\n'; }
    }
}
int main(int argc,char**argv) {
    int n=argc>1?std::stoi(argv[1]):2, delay=argc>2?std::stoi(argv[2]):120;
    bool notify=argc<4||std::string(argv[3])!="off";
    if(n<1||n>32||delay<0) return 1;
    file.open("events.log"); if(!file) return 1;
    auto start=std::chrono::steady_clock::now();
    std::cout<<"Consumers: "<<n<<" Delay(ms): "<<delay<<" notify_one: "<<notify<<'\n';
    std::vector<std::thread> workers;
    for(int i=1;i<=n;++i) workers.emplace_back(consumer,i,delay);
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    std::thread prod(producer,notify); prod.join();
    for(auto& t:workers) t.join();
    file.flush();
    bool ok=std::all_of(counts.begin()+1,counts.end(),[](int x){return x==1;})&&bool(file);
    std::cout<<"Generated: 12 | Processed: "<<std::count(counts.begin()+1,counts.end(),1)
             <<" | Peak queue: "<<peak<<" | Time(ms): "
             <<std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count()
             <<" | "<<(ok?"PASS":"FAIL")<<'\n';
    return ok?0:1;
}
