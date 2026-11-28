#include <iostream>
#include <vector>
#include <future>
#include <numeric>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <functional>
using Sum=long long;
using Clock=std::chrono::steady_clock;
Sum rangeSum(const std::vector<int>& a,size_t begin,size_t end) {
    return std::accumulate(a.begin()+begin,a.begin()+end,0LL);
}
Sum parallelSum(const std::vector<int>& a,size_t k) {
    std::vector<std::future<Sum>> futures;
    for(size_t i=0;i<k;++i) {
        futures.push_back(std::async(std::launch::async,rangeSum,std::cref(a),a.size()*i/k,a.size()*(i+1)/k));
    }
    Sum result=0; for(auto& f:futures) result+=f.get(); return result;
}
int main() {
    std::cout<<"N Tasks Seq_ms Par_ms Speedup Efficiency Sum Check\n"<<std::fixed<<std::setprecision(3);
    bool all=true;
    for(size_t n:{1000000,10000000,50000000}) {
        std::vector<int> a(n); for(size_t i=0;i<n;++i) a[i]=int(i%100)+1;
        for(size_t k:{2,4,8}) {
            double ts=0,tp=0; Sum s=0,t=0; bool ok=true;
            for(int r=0;r<3;++r) {
                auto start=Clock::now(); s=rangeSum(a,0,a.size());
                auto mid=Clock::now(); t=parallelSum(a,k); auto end=Clock::now();
                ts+=std::chrono::duration<double,std::milli>(mid-start).count();
                tp+=std::chrono::duration<double,std::milli>(end-mid).count();
                ok &= s==t && s==static_cast<Sum>(n)*101/2;
            }
            all &= ok;
            std::cout<<n<<' '<<k<<' '<<ts/3<<' '<<tp/3<<' '<<ts/tp<<' '<<ts/tp/k<<' '<<s<<' '<<(ok?"PASS":"FAIL")<<'\n';
        }
    }
    return all?0:1;
}
