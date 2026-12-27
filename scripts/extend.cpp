// Enumerate the disjoint extension of a compatible progression.
// Compile with a C++17 compiler supporting unsigned __int128. OpenMP is optional.
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <vector>
using u64=std::uint64_t;
using u128=unsigned __int128;
constexpr int s[]={1,3,1,3,7,7,13,3,13,7,19,19};
u64 power(u64 a,u64 k,u64 n) {
    u64 z=1;
    for(;k;k>>=1, a=u128(a)*a%n) if(k&1) z=u128(z)*a%n;
    return z;
}
int main(int argc,char**){
    const bool second=argc>1;
    const long long lo=second?400000001LL:25000001LL, hi=second?6400000000LL:400000000LL;
    const int width=1<<19;
    const u64 W=second?1000000000000000000ULL:100000000000000000ULL;
    // On a block, p = start + 2*i. For each r store the class of p
    // which makes m*p+1 divisible by r. Index zero sieves p itself.
    std::array<std::vector<std::pair<int,int>>,13> strike;
    std::vector<bool> composite(400001);
    for(int r=3;r<=400000;r+=2) if(!composite[r]){
        for(int j=2*r;j<=400000;j+=r) composite[j]=true;
        strike[0].push_back({r,0});
        for(int m=2;m<=24;m+=2) if(m%r)
            strike[m/2].push_back({r,int(r-power(m,r-2,r))});
    }
    u64 cnt[12]={},wt[12]={};
    #pragma omp parallel for schedule(dynamic) reduction(+:cnt[:12],wt[:12])
    for(long long start=lo;start<=hi;start+=2*width){
        int b=std::min<long long>(width,(hi-start)/2+1);
        std::vector<unsigned char> used(b),bad(b);
        for(int h=0;h<=12;h++){
            std::fill(bad.begin(),bad.end(),0);
            for(auto [r,c]:strike[h]){
                int j=(c+r-start%r)%r;
                if(j%2) j+=r;
                for(int i=j/2;i<b;i+=r) bad[i]=1;
            }
            if(h==0){used.swap(bad);continue;}
            for(int i=0;i<b;i++) if(!(used[i]|bad[i])){
                u64 p=start+2*i,q=2*h*p+1;
                if(power(2,p*s[h-1],q)==power(3,p,q)){
                    used[i]=1;
                    cnt[h-1]++;
                    wt[h-1]+=W/(q+1);
                }
            }
        }
    }
    std::cout<<"cofactor\tresidue\tcount\tfloor_sum_1e"<<(second?18:17)<<"\n";
    for(int i=0;i<12;i++) std::cout<<2*i+2<<'\t'<<s[i]<<'\t'<<cnt[i]<<'\t'<<wt[i]<<'\n';
}
