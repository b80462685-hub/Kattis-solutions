#include <immintrin.h>
#include <sys/mman.h>
#include <unistd.h>
#include <algorithm>
#include <bit>
#include <cerrno>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstring>
#pragma GCC target("avx2,fma,popcnt,bmi")
#pragma GCC optimize("O3")
using namespace std;
using U=uint64_t;
using W=__uint128_t;
constexpr U M=10000003233ull;
constexpr unsigned P=3000301,S=1<<18,G=59049;
alignas(2097152) static unsigned f[S*12];
static unsigned ternary[G];
static unsigned char v11[121*121],v101[101*101];
static unsigned w11[121*121],w101[101*101];
static const unsigned char *cur,*last,*base;
static char output[2400016],*wr=output;
static bool ready;

static inline unsigned pack(unsigned a,const unsigned char*b,unsigned c){
    unsigned r=1;
    for(;a||c;a/=11,c/=11){
        unsigned x=a%11,y=c%11;
        if(x+y>=11)return 0;
        r=r*b[(x+y)*11+x]%11;
    }
    return r;
}
static void initSmall(){
    for(unsigned i=1;i<G;++i)ternary[i]=(ternary[i/3]<<2)|(i%3);
    unsigned char pas11[11*11]={1},pas101[101*101]={1};
    for(unsigned i=1;i<101;++i){
        pas101[i*101]=pas101[i*101+i]=1;
        for(unsigned j=1;j<i;++j)pas101[i*101+j]=(pas101[(i-1)*101+j-1]+pas101[(i-1)*101+j])%101;
        if(i<11){
            pas11[i*11]=pas11[i*11+i]=1;
            for(unsigned j=1;j<i;++j)pas11[i*11+j]=(pas11[(i-1)*11+j-1]+pas11[(i-1)*11+j])%11;
        }
    }
    for(unsigned a=0;a<121;++a)
        for(unsigned b=0;b<121;++b)w11[a*121+b]=v11[a*121+b]=pack(a,pas11,b);
    for(unsigned a=0;a<101;++a)
        for(unsigned b=0;a+b<101;++b)w101[a*101+b]=v101[a*101+b]=pas101[(a+b)*101+a];
}
// Stripe seeds are factorials of 0, S, 2S,...,11S mod P (see verify.py).
static void initLarge(){
    madvise(f,sizeof(f),MADV_HUGEPAGE);
    constexpr unsigned seed[]={1,130401,1781010,491859,2527604,2808415,
                               1789660,2669494,1147301,1923124,2418749,2248563};
    auto a=_mm256_setr_pd(seed[0],seed[1],seed[2],seed[3]);
    auto b=_mm256_setr_pd(seed[4],seed[5],seed[6],seed[7]);
    auto c=_mm256_setr_pd(seed[8],seed[9],seed[10],seed[11]);
    auto u=_mm256_setr_pd(1,S+1,2*S+1,3*S+1);
    auto v=_mm256_setr_pd(4*S+1,5*S+1,6*S+1,7*S+1);
    auto w=_mm256_setr_pd(8*S+1,9*S+1,10*S+1,11*S+1);
    auto p=_mm256_set1_pd(P), inv=_mm256_set1_pd(1.0/P),one=_mm256_set1_pd(1);
    auto mul=[&](__m256d x,__m256d y){
        auto z=_mm256_mul_pd(x,y);
        return _mm256_fnmadd_pd(_mm256_floor_pd(_mm256_mul_pd(z,inv)),p,z);
    };
    for(unsigned i=0;i<S;++i){
        _mm_store_si128((__m128i*)(f+12*i),_mm256_cvttpd_epi32(a));
        _mm_store_si128((__m128i*)(f+12*i+4),_mm256_cvttpd_epi32(b));
        _mm_store_si128((__m128i*)(f+12*i+8),_mm256_cvttpd_epi32(c));
        a=mul(a,u);b=mul(b,v);c=mul(c,w);
        u=_mm256_add_pd(u,one);v=_mm256_add_pd(v,one);w=_mm256_add_pd(w,one);
    }
    ready=true;
}
constexpr int BATCH=64;
static U aarr[BATCH],barr[BATCH],direct[BATCH];
static int sizes[BATCH];
static unsigned ids[BATCH][3][3],signs[BATCH][3];
static inline unsigned index(unsigned a){return (a&(S-1))*12+(a>>18);}
static void prepare(int q,U a,U b){
    int n=0;
    while(a){
        unsigned x=a%P,y=b%P;
        if(x+y>=P){sizes[q]=-1;return;}
        if(x&&y){
            ids[q][n][0]=index(x+y);
            ids[q][n][1]=index(P-1-x);
            ids[q][n][2]=index(P-1-y);
            signs[q][n++]=(x+y)&1;
        }
        a/=P;b/=P;
    }
    sizes[q]=n;
    if(n){
        if(!ready)initLarge();
        for(int i=0;i<n;++i){
            __builtin_prefetch(f+ids[q][i][0],0,1);
            __builtin_prefetch(f+ids[q][i][1],0,1);
            __builtin_prefetch(f+ids[q][i][2],0,1);
        }
    }
}
static inline unsigned digit(const unsigned *r,unsigned sign){
    auto f0=f;
    unsigned a=f0[r[0]],b=f0[r[1]],c=f0[r[2]];
    unsigned x=U(a)*b%P;
    unsigned y=U(x)*c%P;
    return sign?P-y:y;
}
static unsigned big(int q){
    int n=sizes[q];
    if(n<=0)return n==0;
    unsigned x=digit(ids[q][0],signs[q][0]);
    if(n>=2)x=U(x)*digit(ids[q][1],signs[q][1])%P;
    if(n>=3)x=U(x)*digit(ids[q][2],signs[q][2])%P;
    return x;
}
static unsigned small3(U a,U b){
    unsigned sign=0;
    constexpr unsigned l=0x55555;
    while(a){
        unsigned x=ternary[a%G],y=ternary[b%G];
        unsigned a1=x&l,a2=(x>>1)&l,b1=y&l,b2=(y>>1)&l;
        if((a2&(b1|b2))||(b2&a1))return 0;
        sign^=a1&b1;
        a/=G;b/=G;
    }
    return 1+(popcount(sign)&1);
}
template<unsigned p,unsigned g>static unsigned small(U a,U b,const unsigned char*t){
    unsigned r=1;
    while(a){
        unsigned x=t[(a%g)*g+b%g];
        if(!x)return 0;
        r=r*x%p;
        a/=g;b/=g;
    }
    return r;
}
static inline U solve(int q){
    U a=aarr[q],b=barr[q];
    U h=U(big(q))*183018363ull;
    h+=U(small3(a,b))*6666668822ull;
    h+=U(small<11,121>(a,b,v11))*9090912030ull;
    h+=U(small<101,101>(a,b,v101))*4059407253ull;
    return h%M;
}
static inline const unsigned char* gap(const unsigned char*p){
    while(p<last&&*p<=32)++p;
    return p;
}
static inline unsigned len(const unsigned char*p){
    const auto*s=p;
    while(last-p>=32){
        auto x=_mm256_loadu_si256((const __m256i*)p);
        unsigned m=_mm256_movemask_epi8(_mm256_cmpgt_epi8(_mm256_set1_epi8(33),x));
        if(m)return p-s+countr_zero(m);
        p+=32;
    }
    while(p<last&&*p>32)++p;
    return p-s;
}
static inline unsigned eight(const unsigned char*p){
    U a;memcpy(&a,p,8);
    a-=0x3030303030303030ull;
    a=(a*10+(a>>8))&0x00ff00ff00ff00ffull;
    a=(a*100+(a>>16))&0x0000ffff0000ffffull;
    return unsigned(a*10000+(a>>32));
}
static inline U integer(){
    auto p=gap(cur);
    unsigned j=len(p);
    cur=p+j;
    if(j>19){p+=j-19;j=19;}
    U v=0;
    while(j>=8){
        v=v*100000000ull+eight(p);p+=8;j-=8;
    }
    while(j--)v=v*10+*p++-'0';
    return v;
}
static inline unsigned dec3(const unsigned char *e,int w){
    if(w<=16)return 0;
    if(w==17)return e[-17]-'0';
    if(w==18)return 10*(e[-18]-'0')+e[-17]-'0';
    return 100*(e[-19]-'0')+10*(e[-18]-'0')+e[-17]-'0';
}
static inline U tail8(__m128i x){
    x=_mm_mullo_epi32(x,_mm_setr_epi32(10000,1,10000,1));
    x=_mm_hadd_epi32(x,x);
    return U(uint32_t(_mm_cvtsi128_si32(x)))*100000000ull+uint32_t(_mm_extract_epi32(x,1));
}
static inline pair<U,U> input(){
    auto p=gap(cur);
    if(last-p>=64&&p-base>=16){
        auto cmp=_mm256_set1_epi8(33);
        U d=unsigned(_mm256_movemask_epi8(_mm256_cmpgt_epi8(cmp,_mm256_loadu_si256((const __m256i*)p))));
        d|=U(unsigned(_mm256_movemask_epi8(_mm256_cmpgt_epi8(cmp,_mm256_loadu_si256((const __m256i*)(p+32))))))<<32;
        U ends=d&~(d<<1);
        int e0=countr_zero(ends);ends&=ends-1;
        int e1=countr_zero(ends);ends&=ends-1;
        if(!ends&&last-p>=96&&e0!=64&&e1!=64){
            unsigned z=_mm256_movemask_epi8(_mm256_cmpgt_epi8(cmp,_mm256_loadu_si256((const __m256i*)(p+64))));
            ends=z&~((z<<1)|unsigned(d>>63));
            if(ends){
                int e2=64+countr_zero(ends);
                auto x=p+e0,y=p+e2;
                int wa=e0,wb=y-gap(p+e1);
                cur=y;
                auto u=_mm256_set_m128i(_mm_loadu_si128((const __m128i*)(y-16)),_mm_loadu_si128((const __m128i*)(x-16)));
                auto pos=_mm256_broadcastsi128_si256(_mm_setr_epi8(0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15));
                auto cut=_mm256_set_m128i(_mm_set1_epi8(16-wb),_mm_set1_epi8(16-wa));
                u=_mm256_andnot_si256(_mm256_cmpgt_epi8(cut,pos),_mm256_sub_epi8(u,_mm256_set1_epi8('0')));
                u=_mm256_maddubs_epi16(u,_mm256_set1_epi16(0x010a));
                u=_mm256_madd_epi16(u,_mm256_set1_epi32(0x00010064));
                return {U(dec3(x,wa))*10000000000000000ull+tail8(_mm256_castsi256_si128(u)),
                        U(dec3(y,wb))*10000000000000000ull+tail8(_mm256_extracti128_si256(u,1))};
            }
        } else if(ends){
            int e2=countr_zero(ends);
            auto x=p+e0,y=p+e2;
            int wa=e0,wb=y-gap(p+e1);
            cur=y;
            auto u=_mm256_set_m128i(_mm_loadu_si128((const __m128i*)(y-16)),_mm_loadu_si128((const __m128i*)(x-16)));
            auto pos=_mm256_broadcastsi128_si256(_mm_setr_epi8(0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15));
            auto cut=_mm256_set_m128i(_mm_set1_epi8(16-wb),_mm_set1_epi8(16-wa));
            u=_mm256_andnot_si256(_mm256_cmpgt_epi8(cut,pos),_mm256_sub_epi8(u,_mm256_set1_epi8('0')));
            u=_mm256_maddubs_epi16(u,_mm256_set1_epi16(0x010a));
            u=_mm256_madd_epi16(u,_mm256_set1_epi32(0x00010064));
            return {U(dec3(x,wa))*10000000000000000ull+tail8(_mm256_castsi256_si128(u)),
                    U(dec3(y,wb))*10000000000000000ull+tail8(_mm256_extracti128_si256(u,1))};
        }
    }
    U n=integer();
    auto skip=gap(cur);
    cur=skip+len(skip);
    U c=integer();
    return {n,c};
}
static uint32_t dec[10000];
static void initOut(){
    for(unsigned i=0;i<10000;++i) {
        dec[i]=(i/1000+'0')|((i/100%10+'0')<<8)|((i/10%10+'0')<<16)|((i%10+'0')<<24);
    }
}
static inline void number(U a){
    unsigned high=a/10000,low=a-high*10000ull,top=high/10000;
    auto first=[](unsigned x){
        uint32_t z=dec[x];
        int skip=(x<1000)+(x<100)+(x<10);
        z>>=skip*8;
        memcpy(wr,&z,4);wr+=4-skip;
    };
    if(top){
        first(top);
        unsigned m=dec[high-top*10000];
        memcpy(wr,&m,4);wr+=4;
    }else if(high)first(high);
    if(high){
        unsigned x=dec[low];memcpy(wr,&x,4);wr+=4;
    }else first(low);
    *wr++='\n';
}
#pragma GCC push_options
#pragma GCC target("avx512f,avx512dq,avx512vl")
using V=__m512i;
using I=__m256i;
template<U g>static inline V split(V&a){
    const auto d=_mm512_set1_epi64(g), one=_mm512_set1_epi64(1);
    auto q=_mm512_cvttpd_epu64(_mm512_mul_pd(_mm512_cvtepu64_pd(a),_mm512_set1_pd((1.0/g)*(1.0-0x1p-50))));
    auto r=_mm512_sub_epi64(a,_mm512_mullo_epi64(q,d));
    auto high=_mm512_cmpge_epu64_mask(r,d);
    r=_mm512_mask_sub_epi64(r,high,r,d);
    a=_mm512_mask_add_epi64(q,high,q,one);
    return r;
}
static inline I ternV(V a,V b){
    auto sign=_mm256_setzero_si256();
    auto mask=_mm256_set1_epi32(0x55555);
    __mmask8 good=255;
    while(good&_mm512_cmpneq_epi64_mask(a,_mm512_setzero_si512())){
        auto x=_mm256_i32gather_epi32((const int*)ternary,_mm512_cvtepi64_epi32(split<G>(a)),4);
        auto y=_mm256_i32gather_epi32((const int*)ternary,_mm512_cvtepi64_epi32(split<G>(b)),4);
        auto a1=_mm256_and_si256(x,mask), b1=_mm256_and_si256(y,mask);
        auto a2=_mm256_and_si256(_mm256_srli_epi32(x,1),mask);
        auto b2=_mm256_and_si256(_mm256_srli_epi32(y,1),mask);
        auto bad=_mm256_or_si256(_mm256_and_si256(a2,_mm256_or_si256(b1,b2)),_mm256_and_si256(b2,a1));
        good &= _mm256_cmpeq_epi32_mask(bad,_mm256_setzero_si256());
        sign=_mm256_xor_si256(sign,_mm256_and_si256(a1,b1));
    }
    sign=_mm256_xor_si256(sign,_mm256_srli_epi32(sign,16));
    sign=_mm256_xor_si256(sign,_mm256_srli_epi32(sign,8));
    sign=_mm256_xor_si256(sign,_mm256_srli_epi32(sign,4));
    auto p=_mm256_srlv_epi32(_mm256_set1_epi32(0x6996),_mm256_and_si256(sign,_mm256_set1_epi32(15)));
    return _mm256_maskz_add_epi32(good,_mm256_and_si256(p,_mm256_set1_epi32(1)),_mm256_set1_epi32(1));
}
template<unsigned p>static inline I div24(I x){
    return _mm256_srli_epi32(_mm256_mullo_epi32(x,_mm256_set1_epi32(((1u<<24)+p-1)/p)),24);
}
template<unsigned p>static inline I rem24(I x){
    return _mm256_sub_epi32(x,_mm256_mullo_epi32(div24<p>(x),_mm256_set1_epi32(p)));
}
template<unsigned p,unsigned g>static inline I smallV(V a,V b,const unsigned*t){
    auto prod=_mm256_set1_epi32(1), zero=_mm256_setzero_si256();
    while(_mm256_cmpneq_epi32_mask(prod,zero)&_mm512_cmpneq_epi64_mask(a,_mm512_setzero_si512())){
        auto r=_mm512_cvtepi64_epi32(split<g*g>(a));
        auto s=_mm512_cvtepi64_epi32(split<g*g>(b));
        auto x=div24<g>(r),y=div24<g>(s);
        auto z=rem24<g>(r),w=rem24<g>(s);
        auto l1=_mm256_add_epi32(_mm256_mullo_epi32(x,_mm256_set1_epi32(g)),y);
        auto l2=_mm256_add_epi32(_mm256_mullo_epi32(z,_mm256_set1_epi32(g)),w);
        auto u=_mm256_i32gather_epi32((const int*)t,l1,4);
        auto v=_mm256_i32gather_epi32((const int*)t,l2,4);
        prod=rem24<p>(_mm256_mullo_epi32(prod,u));
        prod=rem24<p>(_mm256_mullo_epi32(prod,v));
    }
    return prod;
}
static inline I facIndex(I a){
    auto x=_mm256_and_si256(a,_mm256_set1_epi32(S-1));
    auto y=_mm256_add_epi32(_mm256_slli_epi32(x,3),_mm256_slli_epi32(x,2));
    return _mm256_add_epi32(y,_mm256_srli_epi32(a,18));
}
alignas(32) static I xidx[BATCH/8][3],yidx[BATCH/8][3],zidx[BATCH/8][3];
static __mmask8 gMask[BATCH/8],lMask[BATCH/8][3],nMask[BATCH/8][3];
static void prepareV(int j,V a,V b){
    I v[3],w[3];
    __mmask8 good=255, alive[3];
    for(int i=0;i<3;++i){
        auto x=i==2?a:split<P>(a),y=i==2?b:split<P>(b);
        auto s=_mm512_add_epi64(x,y);
        good&=_mm512_cmplt_epi64_mask(s,_mm512_set1_epi64(P));
        auto z=_mm512_setzero_si512();
        alive[i]=_mm512_cmpneq_epi64_mask(x,z)&_mm512_cmpneq_epi64_mask(y,z);
        v[i]=_mm512_cvtepi64_epi32(x);w[i]=_mm512_cvtepi64_epi32(y);
    }
    gMask[j]=good;
    if((good&(alive[0]|alive[1]|alive[2]))&&!ready)initLarge();
    I one=_mm256_set1_epi32(1),py=_mm256_set1_epi32(P-1);
    for(int i=0;i<3;++i){
        unsigned live=good&alive[i];lMask[j][i]=live;
        if(!live)continue;
        I s=_mm256_add_epi32(v[i],w[i]);
        nMask[j][i]=live&_mm256_test_epi32_mask(s,one);
        auto x=facIndex(s),y=facIndex(_mm256_sub_epi32(py,v[i])),z=facIndex(_mm256_sub_epi32(py,w[i]));
        xidx[j][i]=x;yidx[j][i]=y;zidx[j][i]=z;
        alignas(32) unsigned X[8],Y[8],Z[8];
        _mm256_store_si256((I*)X,x);_mm256_store_si256((I*)Y,y);_mm256_store_si256((I*)Z,z);
        while(live){
            int k=countr_zero(live);
            __builtin_prefetch(f+X[k],0,2);
            __builtin_prefetch(f+Y[k],0,2);
            __builtin_prefetch(f+Z[k],0,2);
            live&=live-1;
        }
    }
}
static inline I bigV(int j){
    auto prod=_mm512_set1_pd(1),p=_mm512_set1_pd(P),inv=_mm512_set1_pd(1.0/P);
    auto mul=[&](__m512d x,__m512d y){
        auto z=_mm512_mul_pd(x,y);
        return _mm512_fnmadd_pd(_mm512_floor_pd(_mm512_mul_pd(z,inv)),p,z);
    };
    I one=_mm256_set1_epi32(1);
    for(int i=0;i<3;++i){
        __mmask8 live=lMask[j][i];
        if(!live)continue;
        auto x=_mm256_mmask_i32gather_epi32(one,live,xidx[j][i],(const void*)f,4);
        auto y=_mm256_mmask_i32gather_epi32(one,live,yidx[j][i],(const void*)f,4);
        auto z=_mm256_mmask_i32gather_epi32(one,live,zidx[j][i],(const void*)f,4);
        auto d=mul(mul(_mm512_cvtepu32_pd(x),_mm512_cvtepu32_pd(y)),_mm512_cvtepu32_pd(z));
        prod=mul(prod,_mm512_mask_sub_pd(d,nMask[j][i],p,d));
    }
    return _mm256_maskz_mov_epi32(gMask[j],_mm512_cvttpd_epi32(prod));
}
static void allV(int count,U*out){
    for(int i=0;i<count;i+=8){
        prepareV(i/8,_mm512_loadu_si512(aarr+i),_mm512_loadu_si512(barr+i));
    }
    for(int i=0;i<count;i+=8){
        auto a=_mm512_loadu_si512(aarr+i),b=_mm512_loadu_si512(barr+i);
        auto three=ternV(a,b);
        auto eleven=smallV<11,121>(a,b,w11);
        auto hundred=smallV<101,101>(a,b,w101);
        auto big=bigV(i/8);
        auto h=_mm512_mullo_epi64(_mm512_cvtepu32_epi64(big),_mm512_set1_epi64(183018363ull));
        h=_mm512_add_epi64(h,_mm512_mullo_epi64(_mm512_cvtepu32_epi64(three),_mm512_set1_epi64(6666668822ull)));
        h=_mm512_add_epi64(h,_mm512_mullo_epi64(_mm512_cvtepu32_epi64(eleven),_mm512_set1_epi64(9090912030ull)));
        h=_mm512_add_epi64(h,_mm512_mullo_epi64(_mm512_cvtepu32_epi64(hundred),_mm512_set1_epi64(4059407253ull)));
        _mm512_storeu_si512(out+i,split<M>(h));
    }
}
#pragma GCC pop_options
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
    base=cur;
    initSmall();initOut();
    bool fast=__builtin_cpu_supports("avx512f")&&__builtin_cpu_supports("avx512dq")&&__builtin_cpu_supports("avx512vl");
#ifdef FORCE_PORTABLE
    fast=false;
#endif
    U vals[BATCH];
    for(int q=integer();q>0;){
        int count=min(q,BATCH);q-=count;
        if(fast){memset(aarr,0,sizeof aarr);memset(barr,0,sizeof barr);}
        for(int i=0;i<count;++i){
            auto [n,c]=input();
            if(c>n){direct[i]=0;continue;}
            U a=min(c-1,n-c),b=n-1-a;
            if(!a){direct[i]=2;continue;}
            if(a==1){direct[i]=2*(b+1)%M;continue;}
            if(a==2){direct[i]=W((n-1)%M)*((n-2)%M)%M;continue;}
            direct[i]=M;
            aarr[i]=a;barr[i]=b;if(!fast)prepare(i,a,b);
        }
        if(fast)allV(count,vals);
        for(int i=0;i<count;++i){
            U v=direct[i]<M?direct[i]:fast?vals[i]:solve(i);
            number(v);
        }
    }
    for(char*p=output;p<wr;){
        ssize_t z=write(1,p,wr-p);
        if(z<0&&errno==EINTR)continue;
        if(z<=0)break;
        p+=z;
    }
    return 0;
}
