// Optional reference enumeration for the later *reported* progressions.
// No argument runs five short test windows. "full" is a much longer calculation.
// This is separate from the computations used by the paper.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using U=std::uint64_t;
constexpr U unit=1000000000000000000ULL;
U power(U a,U b,U q){
    U z=1;
    for(;b;b>>=1,a=(unsigned __int128)a*a%q)
        if(b&1)z=(unsigned __int128)z*a%q;
    return z;
}
struct Range { U lo,hi; int mode; };
const int residue[]={1,3,1,3,7,7,13,3,13,7,19,19};
bool permitted(int mode,int m,U p){
    if(mode==2)return m==4;
    if(mode==3)return m==2;
    if(mode==1)return m!=8 && m!=12 && m!=16;
    switch(p%12){
        case 1:return m==4||m==18||m==22||m==24;
        case 5:return m==14||m==18||m==20||m==24;
        case 7:return m==4||m==6||m==10||m==24;
        case 11:return m==2||m==6||m==20||m==24;
    }
    return false;
}
int main(int argc,char**argv){
    bool full=argc==2 && std::string(argv[1])=="full";
    constexpr int limit=2800000,block=1<<20;
    std::vector<bool> c(limit+1);
    std::vector<int> primes;
    for(int r=3;r<=limit;r+=2)if(!c[r]){
        primes.push_back(r);
        for(int j=2*r;j<=limit;j+=r)c[j]=true;
    }
    const Range ranges[]={{6400000000,64000000000,1},{64000000000,256000000000,2},
        {256000000000,1280000000000,2},{1280000000000,3840000000000,3},
        {64000000000,102400000000,4}};
    std::cout<<"lower_exclusive\tupper_inclusive\tmode\tnew_count\tfloor_sum_1e18\n";
    for(auto r:ranges){
        U hi=full?r.hi:r.lo+200000;
        std::vector<int> forms={0};
        for(int m=2;m<=24;m+=2){
            for(int i:{1,5,7,11}) if(permitted(r.mode,m,i)){forms.push_back(m);break;}
        }
        std::vector<std::vector<std::pair<int,int>>> sieve(25);
        for(int m:forms)for(int d:primes){
            if(U(d)*d>(m?m*hi+1:hi))break;
            if(!m)sieve[0].push_back({d,0});
            else if(m%d)sieve[m].push_back({d,int(d-power(m,d-2,d))});
        }
        U count=0,total=0;
        #pragma omp parallel for schedule(dynamic) reduction(+:count,total)
        for(long long a=r.lo+1;a<=(long long)hi;a+=2*block){
            int len=std::min<U>((hi-a)/2+1,block);
            std::vector<unsigned char> used(len),bad(len);
            for(int m:forms){
                std::fill(bad.begin(),bad.end(),0);
                for(auto [d,b]:sieve[m]){
                    int j=(b+d-a%d)%d;
                    if(j&1)j+=d;
                    for(int i=j/2;i<len;i+=d)bad[i]=1;
                }
                if(!m){used.swap(bad);continue;}
                for(int i=0;i<len;i++)if(!(used[i]|bad[i])){
                    U p=a+2*i,q=m*p+1;
                    if(!permitted(r.mode,m,p))continue;
                    if(power(2,p*residue[m/2-1],q)!=power(3,p,q))continue;
                    used[i]=1;
                    if((r.mode==1 && (m==2||(m==4 && p<=25600000000ULL)))||
                       (r.mode==4 && m<=4))continue;
                    ++count;total+=unit/(q+1);
                }
            }
        }
        std::cout<<r.lo<<'\t'<<hi<<'\t'<<r.mode<<'\t'<<count<<'\t'<<total<<std::endl;
    }
}
