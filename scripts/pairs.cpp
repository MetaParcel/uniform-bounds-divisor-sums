// Two disjoint progressions beyond 6.4 billion. C++17 plus unsigned __int128.
#include <cstdint>
#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
using u64=std::uint64_t;
using u128=unsigned __int128;
u64 power(u64 a,u64 k,u64 n) {
    u64 z=1;
    for(;k;k>>=1,a=u128(a)*a%n) if(k&1) z=u128(z)*a%n;
    return z;
}
int main(){
    const int L=1600000, block=1<<20;
    std::vector<bool> cross(L+1);
    std::cout<<"cofactor\tcount\tfloor_sum_1e18\n";
    for(int m:{2,4}){
        u64 hi=m==2?1280000000000ULL:25600000000ULL;
        int a=24/m,b=m==2?-1:1;
        long long left=(6400000000LL-b)/a+1,right=(static_cast<long long>(hi)-b)/a;
        std::vector<std::pair<int,int>> offsets;
        std::vector<int> mods;
        for(int r=5;r<=L;r+=2) if(r%3 && !cross[r]){
            if(1ULL*r*r>m*hi+1)break;
            for(int j=2*r;j<=L;j+=r)cross[j]=true;
            int z=power(24,r-2,r);
            offsets.push_back({((r-b*m)*1LL*z)%r,((r-b*m-1)*1LL*z)%r});
            mods.push_back(r);
        }
        u64 count=0,sum=0;
        #pragma omp parallel reduction(+:count,sum)
        {
            std::vector<unsigned char> bad(block);
            std::vector<std::pair<int,int>> next(offsets);
            long long previous=-1;
            #pragma omp for schedule(static)
            for(long long base=left;base<=right;base+=block){
                int n=std::min<long long>(block,right-base+1);
                std::fill(bad.begin(),bad.end(),0);
                for(unsigned j=0;j<mods.size();++j){
                    int r=mods[j];
                    if(base!=previous){
                        int v=base%r;
                        next[j]={(offsets[j].first-v+r)%r,(offsets[j].second-v+r)%r};
                    }
                    auto &ij=next[j];
                    int i=ij.first,k=ij.second;
                    for(;i<n;i+=r)bad[i]=1;
                    for(;k<n;k+=r)bad[k]=1;
                    ij={i-n,k-n};
                }
                previous=base+n;
                for(int i=0;i<n;i++)if(!bad[i]){
                    u64 p=a*(base+i)+b,q=m*p+1;
                    if(m==2 || power(8,p,q)==power(3,p,q)){
                        ++count;
                        sum+=1000000000000000000ULL/(q+1);
                    }
                }
            }
        }
        std::cout<<m<<'\t'<<count<<'\t'<<sum<<std::endl;
    }
}
