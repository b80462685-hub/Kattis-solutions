#if !defined(__i386__) && !defined(__x86_64__)
#define PORTABLE
#endif
#ifndef PORTABLE
#include <immintrin.h>
#endif
#include <array>
#include <sys/mman.h>
#include <unistd.h>
#include <algorithm>
#include <bit>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#pragma GCC optimize("O3")
using namespace std;
using U=uint64_t;
using I=uint32_t;
constexpr int MAX=177147;
static const unsigned char *cur,*last;
static I beauty[MAX], inverse[MAX], sorted[MAX], lo[730],hi[730];
static unsigned short lowRank[MAX];
static int nextRank[730], enc[730];
alignas(64) static unsigned char rank8[MAX+64];
alignas(64) static unsigned short rank16[MAX+32];


static inline unsigned number(){
    auto p=cur;
    while(p<last&&*p<=32)++p;
#ifndef PORTABLE
    if(last-p>=16){
        auto x=_mm_loadu_si128((const __m128i*)p);
        unsigned m=_mm_movemask_epi8(_mm_cmpgt_epi8(_mm_set1_epi8(33),x));
        if(m){
            unsigned w=countr_zero(m);
            if(w){
                U a;memcpy(&a,p+(w>8?w-8:0),8);
                a-=0x3030303030303030ull;
                if(w<8)a<<=(8-w)*8;
                a=(a*10+(a>>8))&0x00ff00ff00ff00ffull;
                a=(a*100+(a>>16))&0x0000ffff0000ffffull;
                cur=p+w;return unsigned(a*10000+(a>>32));
            }
        }
    }
#endif
    unsigned x=0;
    while(p<last&&*p>32)x=x*10+*p++-'0';
    cur=p;return x;
}
constexpr int pow3(int x){int a=1;while(x--)a*=3;return a;}
template<int l> constexpr int W=(pow3(l)+32)/32;
template<int l> constexpr int D=(W<l>+7)&~7;
template<int l> alignas(64) static I bits[pow3(l)*D<l>];
template<int l> alignas(64) static U rows[pow3(l)*D<l>];
static inline unsigned swar(I x){
    x=x-((x>>1)&0x55555555u);
    x=(x&0x33333333u)+((x>>2)&0x33333333u);
    x=(x+(x>>4))&0x0f0f0f0fu;
    return (x*0x01010101u)>>24;
}


static inline bool different(unsigned a,unsigned b,unsigned mask){
    unsigned x=a^b;
    return ((x|(x>>1))&mask)==mask;
}
template<int l> static void initBits(int y){
    constexpr int L=pow3(l),d=D<l>;
    const unsigned short *rank=lowRank+y*L;
    memset(bits<l>,0,sizeof bits<l>);
    for(int j=0;j<L;++j){
        unsigned t=rank[j];
        bits<l>[j*d+(t>>5)]=1u<<(t&31);
    }
}
template<int l> static void prep(int y){
    constexpr int L=pow3(l),d=D<l>;
    initBits<l>(y);
    for(int s=1;s<L;s*=3){
        for(int p=0;p<L;p+=3*s)for(int j=p;j<p+s;++j){
            I*a=bits<l>+j*d,*b=a+s*d,*c=b+s*d;
            for(int w=0;w<d;++w){
                auto x=a[w],y=b[w],z=c[w];
                a[w]=y|z;b[w]=x|z;c[w]=x|y;
            }
        }
    }
    for(int j=0;j<L;++j){
        unsigned acc=0;
        for(int w=0;w<W<l>;++w){
            I b=bits<l>[j*d+w];
            rows<l>[j*d+w]=(U(acc)<<32)|b;
            acc+=swar(b);
        }

    }
}
#ifndef PORTABLE
#pragma GCC push_options
#pragma GCC target("avx2,popcnt")
template<int l>static void prepFast(int y){
    constexpr int L=pow3(l),d=D<l>;
    initBits<l>(y);
    for(int s=1;s<L;s*=3){
        for(int p=0;p<L;p+=3*s)for(int j=p;j<p+s;++j){
            auto *a=(__m256i*)(bits<l>+j*d),*b=a+s*(d/8),*c=b+s*(d/8);
            for(int w=0;w<d/8;++w){
                auto x=_mm256_load_si256(a+w),y=_mm256_load_si256(b+w),z=_mm256_load_si256(c+w);
                _mm256_store_si256(a+w,_mm256_or_si256(y,z));
                _mm256_store_si256(b+w,_mm256_or_si256(x,z));
                _mm256_store_si256(c+w,_mm256_or_si256(x,y));
            }
        }
    }
    for(int j=0;j<L;++j){
        unsigned acc=0;
        for(int w=0;w<W<l>;++w){
            I b=bits<l>[j*d+w];
            rows<l>[j*d+w]=(U(acc)<<32)|b;
            acc+=_mm_popcnt_u32(b);
        }
    }
}
#pragma GCC pop_options
#endif
template<typename F,int l>static void thresholds(int y,int N,F *rank){
    constexpr int L=pow3(l);
    const I *b=sorted+y*L;
    int pos=0;
    for(int j=0;j<L;++j){
        int end=b[j]+1;
        if constexpr(sizeof(F)==1)memset(rank+pos,j,end-pos);
        else fill(rank+pos,rank+end,j);
        pos=end;
    }
    if constexpr(sizeof(F)==1)memset(rank+pos,L,N-pos);
    else fill(rank+pos,rank+N,L);
}
template<typename F,int l>static unsigned inner(int x,const F *rank){
    constexpr int L=pow3(l);
    const auto *v=beauty+x*L;
    unsigned s=0;
    for(int j=0;j<L;++j){
        unsigned t=rank[v[j]];
        U z=rows<l>[j*D<l>+(t>>5)];
        s+=unsigned(z>>32)+swar(unsigned(z)&((1u<<(t&31))-1));

    }
    return s;
}
#ifndef PORTABLE
#pragma GCC push_options
#pragma GCC target("avx2,popcnt,bmi2")
template<typename F,int l>static unsigned innerFast(int x,const F*rank){
    constexpr int L=pow3(l);
    const auto*v=beauty+x*L;
    unsigned acc[4]={};
    int j=0;
    for(;j+4<=L;j+=4){
        for(int d=0;d<4;++d){
            unsigned t=rank[v[j+d]];
            U z=rows<l>[(j+d)*D<l>+(t>>5)];
            acc[d]+=unsigned(z>>32)+_mm_popcnt_u32(_bzhi_u32(z,t&31));
        }
    }
    unsigned r=acc[0]+acc[1]+acc[2]+acc[3];
    for(;j<L;++j){
        unsigned t=rank[v[j]];U z=rows<l>[j*D<l>+(t>>5)];
        r+=unsigned(z>>32)+_mm_popcnt_u32(_bzhi_u32(z,t&31));
    }
    return r;
}
#pragma GCC pop_options
#endif
static bool accelerated(){
#ifdef PORTABLE
    return false;
#else
    return __builtin_cpu_supports("avx2")&&__builtin_cpu_supports("popcnt")&&__builtin_cpu_supports("bmi2");
#endif
}
template<int l,typename F>static U run(int N,int K,F *rank,[[maybe_unused]] bool avx){
    constexpr int L=pow3(l);
    int H=N/L;
    unsigned mask=0;
    for(int i=1;i<=K-l;++i)mask=(mask<<2)|1;
    for(int i=1;i<H;++i)enc[i]=(enc[i/3]<<2)|(i%3);
    for(int b=0;b<N;++b){
        unsigned i=inverse[b],y=i/L,r=nextRank[y]++;
        lowRank[i]=r;sorted[y*L+r]=b;
    }
    for(int i=0;i<H;++i){lo[i]=sorted[i*L];hi[i]=sorted[(i+1)*L-1];}
    U ans=0;
    for(int y=1;y<H;++y){
        unsigned ey=enc[y];
        int eligible[729],no=0;
        for(int x=0;x<y;++x)if(different(enc[x],ey,mask)){
#ifndef NO_SHORTCUT
            if(hi[x]<lo[y])continue;
            if(lo[x]>hi[y]){ans+=U(L)*(1u<<l);continue;}
#endif
            eligible[no++]=x;
        }
        if(!no)continue;
        thresholds<F,l>(y,N,rank);
#ifndef PORTABLE
        if(avx)prepFast<l>(y);else
#endif
        prep<l>(y);
        for(int t=0;t<no;++t){
            int x=eligible[t];
#ifndef PORTABLE
            if(avx)ans+=innerFast<F,l>(x,rank);
            else
#endif
            ans+=inner<F,l>(x,rank);
        }
    }
    return ans;
}
static U tiny(int N,int K){
    U a=0;
    for(int i=0;i<N;++i)enc[i]=(i?enc[i/3]<<2:0)|(i%3);
    unsigned mask=0;for(int z=0;z<K;++z)mask=mask*4+1;
    for(int i=1;i<N;++i)for(int j=0;j<i;++j)
        a+=beauty[j]>beauty[i]&&different(enc[i],enc[j],mask);
    return a;
}
int main(){
    off_t size=lseek(0,0,SEEK_END);
    if(size>=0)lseek(0,0,SEEK_SET);
    if(size>0){
        auto p=mmap(nullptr,size,PROT_READ,MAP_PRIVATE|MAP_POPULATE,0,0);
        if(p!=MAP_FAILED){cur=(const unsigned char*)p;last=cur+size;}
    }
    if(!cur){
        size_t used=0,cap=1<<20;
        auto p=(unsigned char*)mmap(nullptr,cap,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
        if(p==MAP_FAILED)return 1;
        for(;;){
            if(cap==used){
                auto q=(unsigned char*)mremap(p,cap,cap*2,MREMAP_MAYMOVE);
                if(q==MAP_FAILED)return 1;
                p=q;cap*=2;
            }
            ssize_t k=read(0,p+used,cap-used);
            if(k<0&&errno==EINTR)continue;
            if(k<=0)break;
            used+=k;
        }
        cur=p;last=p+used;
    }
    int N=number(),K=number();
    for(int i=0;i<N;++i){unsigned b=number();beauty[i]=b;inverse[b]=i;}
    U ans;
    if(K<=5)ans=tiny(N,K);
    else {
        bool fast=accelerated();
        if(!fast&&K>=7)ans=run<6>(N,K,rank16,false);
        else ans=run<5>(N,K,rank8,fast);
    }
    printf("%llu\n",(unsigned long long)ans);
}
