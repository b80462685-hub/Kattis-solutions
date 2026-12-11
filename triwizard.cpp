#pragma GCC optimize("O3")
#include <immintrin.h>
#include <sys/mman.h>
#include <unistd.h>
#include <algorithm>
#include <bit>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <utility>
#pragma GCC target("avx2,popcnt,bmi")
using namespace std;
using P=pair<int,int>;
alignas(64) static unsigned freq[10016];
alignas(32) static unsigned char shuffleA[65536][16], shuffleB[65536][16];
static unsigned char countN[65536];
static const unsigned char *cur,*last;

static void build(unsigned m){
    unsigned x=m;int j=0,base=0;
    memset(shuffleA[m],128,16);memset(shuffleB[m],128,16);
    while(x){
        int end=countr_zero(x);
        int k=end-base;
        if(k){
            unsigned char* dest=j<4 ? shuffleA[m]+4*j : shuffleB[m]+4*(j-4);
            for(int u=0;u<min(k,4);++u) dest[3-u]=end-1-u;
            ++j;
        }
        base=end+1;x&=x-1;
    }
    countN[m]=j+1;
}
static inline int scalar(){
    while(cur<last && *cur<=32)++cur;
    int x=0;
    while(cur<last && *cur>32)x=10*x+*cur++-'0';
    return x;
}
static inline __m128i decode(__m128i x,__m128i order){
    x=_mm_shuffle_epi8(x,order);
    x=_mm_maddubs_epi16(x,_mm_set1_epi16(0x010a));
    x=_mm_madd_epi16(x,_mm_set1_epi32(0x00010064));
    return x;
}
static inline void addOne(int x,unsigned& top){
    if(x)++freq[x];else ++top;
}
static inline void addN(__m128i v,int n,unsigned& top){
    switch(n){
        case 4:addOne(_mm_extract_epi32(v,3),top);[[fallthrough]];
        case 3:addOne(_mm_extract_epi32(v,2),top);[[fallthrough]];
        case 2:addOne(_mm_extract_epi32(v,1),top);[[fallthrough]];
        case 1:addOne(_mm_cvtsi128_si32(v),top);[[fallthrough]];
        default:break;
    }
}
static inline void add3(__m128i v){
    ++freq[_mm_cvtsi128_si32(v)];
    ++freq[_mm_extract_epi32(v,1)];
    ++freq[_mm_extract_epi32(v,2)];
}
template<bool rapid,bool tower=false>static const unsigned char* feed(int&N){
    const auto* p=cur;
    const auto fixed16=_mm_setr_epi8(0,1,2,3,5,6,7,8,10,11,12,13,-1,-1,-1,-1);
    const auto fixed32=_mm256_broadcastsi128_si256(fixed16);
    const auto threshold=_mm_set1_epi8(33), z=_mm_set1_epi8('0');
    unsigned top=0;
    while(N>=8 && last-p>=16){
        if constexpr(tower){
            constexpr uint64_t sig=0x3030303031ull, mask=0xffffffffffull;
            uint64_t u;memcpy(&u,p,8);
            if((u&mask)==sig&&p[5]<=32){
                if(last-p>=24&&!memcmp(p,"10000 10000 10000 10000 ",24)){
                    p+=24;N-=4;top+=4;continue;
                }
                p+=6;--N;++top;continue;
            }
        }
        auto x=_mm_loadu_si128((const __m128i*)p);
        unsigned m=_mm_movemask_epi8(_mm_cmpgt_epi8(threshold,x));
        if constexpr(rapid){
            if((m&0x7fff)==0x4210){
                if(last-p>=31){
                    auto y=_mm_loadu_si128((const __m128i*)(p+15));
                    unsigned m2=_mm_movemask_epi8(_mm_cmpgt_epi8(threshold,y));
                    if((m2&0x7fff)==0x4210){
                        auto a=_mm256_set_m128i(y,x);
                        a=_mm256_shuffle_epi8(_mm256_xor_si256(a,_mm256_broadcastsi128_si256(z)),fixed32);
                        a=_mm256_maddubs_epi16(a,_mm256_set1_epi16(0x010a));
                        a=_mm256_madd_epi16(a,_mm256_set1_epi32(0x00010064));
                        add3(_mm256_castsi256_si128(a));
                        add3(_mm256_extracti128_si256(a,1));
                        p+=30;N-=6;continue;
                    }
                }
                add3(decode(_mm_xor_si128(x,z),fixed16));
                p+=15;N-=3;continue;
            }
        }
        if(!m)break;
        int k=countN[m];
        if(!k){build(m);k=countN[m];}
        --k;
        x=_mm_xor_si128(x,z);
        auto v=decode(x,_mm_load_si128((const __m128i*)shuffleA[m]));
        if(k>=4){
            addOne(_mm_cvtsi128_si32(v),top);
            addOne(_mm_extract_epi32(v,1),top);
            addOne(_mm_extract_epi32(v,2),top);
            addOne(_mm_extract_epi32(v,3),top);
            if(k>4)addN(decode(x,_mm_load_si128((const __m128i*)shuffleB[m])),k-4,top);
        }else addN(v,k,top);
        p+=bit_width(m);N-=k;
    }
    freq[10000]+=top;
    return p;
}
static int layout(int N){
    if(N<1000||last-cur<512)return 0;
    int hits=0, towers=0;
    for(int j=0;j<12;++j){
        auto p=cur+30*j+(j*j)%11;
        while(p<last&&*p>32)++p;
        while(p<last&&*p<=32)++p;
        if(last-p<16)break;
        auto a=_mm_loadu_si128((const __m128i*)p);
        unsigned m=_mm_movemask_epi8(_mm_cmpgt_epi8(_mm_set1_epi8(33),a));
        hits+=(m&0x7fff)==0x4210;
        towers+=p[5]<=32&&!memcmp(p,"10000",5);
    }
    return towers>=5?2:hits>=8;
}
static inline void readFreq(int N){
    int mode=layout(N);
    if(mode==2)cur=feed<false,true>(N);
    else if(mode==1)cur=feed<true>(N);
    else cur=feed<false>(N);
    while(N--)++freq[scalar()];
}
constexpr int inf=1<<30;
static inline int pairsFor(int span){
    int pairs=0;
    for(int i=1,j=span-1;i<j;++i,--j)pairs+=min(freq[i],freq[j]);
    if(span%2==0)pairs+=freq[span/2]/2;
    return pairs;
}
static int ways(int span,int rows){
    if(rows<=0)return inf;
    int s=min<unsigned>(rows,freq[span]);rows-=s;
    if(!rows)return s;
    return pairsFor(span)<rows?inf:s+2*rows;
}
static inline const unsigned char* whitespace(const unsigned char* p){
    while(p<last&&*p<=32)++p;
    return p;
}
// Traverse just the token starts; optional exact counts for at most two lengths.
template<bool tally,bool residues=false>static P narrow(int n,int a=0,int b=0,int mask=0,bool* allowed=nullptr){
    int va=0,vb=0,la=0,lb=0;
    unsigned char sa[8]={},sb[8]={};
    if constexpr(tally){
        if(a)la=snprintf((char*)sa,sizeof sa,"%d",a);
        if(b)lb=snprintf((char*)sb,sizeof sb,"%d",b);
    }
    __m256i rtab;
    if constexpr(residues){
        alignas(16) unsigned char lut[16]={};
        for(int i=0;i<10;++i)lut[i]=(mask>>i&1)?0:255;
        rtab=_mm256_broadcastsi128_si256(_mm_load_si128((const __m128i*)lut));
    }
    const unsigned char*p=cur;
    unsigned prev=0, carry=0;
    auto eq=[](const unsigned char*s,const unsigned char*t,int n){
        return last-s>n&&s[n]<=32&&!memcmp(s,t,n);
    };
    for(int rem=n;rem>16&&last-p>=33;p+=32){
        auto x=_mm256_loadu_si256((const __m256i*)p);
        unsigned digit=~unsigned(_mm256_movemask_epi8(_mm256_cmpgt_epi8(_mm256_set1_epi8(33),x)));
        unsigned starts=digit&~((digit<<1)|prev);
        prev=digit>>31;rem-=popcount(starts);
        if constexpr(residues){
            unsigned ends=digit&~(digit>>1);
            if(p[32]>32)ends&=0x7fffffffu;
            if(ends&unsigned(_mm256_movemask_epi8(_mm256_shuffle_epi8(rtab,x)))){
                *allowed=false;
                return {0,0};
            }
        }
        if constexpr(tally){
            // Carries traverse exactly the zero-run at a token's beginning.
            // Retaining the carry across chunks also admits decimal leading zeros.
            unsigned zeros=_mm256_movemask_epi8(_mm256_cmpeq_epi8(x,_mm256_set1_epi8('0')));
            uint64_t endZero=uint64_t(zeros)+starts+carry;
            starts=unsigned(endZero)&~zeros&digit;
            carry=endZero>>32;
            if(a){
                unsigned m=starts&unsigned(_mm256_movemask_epi8(_mm256_cmpeq_epi8(x,_mm256_set1_epi8(sa[0]))));
                if(la>1)m&=(unsigned(_mm256_movemask_epi8(_mm256_cmpeq_epi8(x,_mm256_set1_epi8(sa[1]))))>>1)|0x80000000u;
                else m&=~(digit>>1);
                for(;m;m&=m-1)va+=eq(p+countr_zero(m),sa,la);
            }
            if(b){
                unsigned m=starts&unsigned(_mm256_movemask_epi8(_mm256_cmpeq_epi8(x,_mm256_set1_epi8(sb[0]))));
                if(lb>1)m&=(unsigned(_mm256_movemask_epi8(_mm256_cmpeq_epi8(x,_mm256_set1_epi8(sb[1]))))>>1)|0x80000000u;
                else m&=~(digit>>1);
                for(;m;m&=m-1)vb+=eq(p+countr_zero(m),sb,lb);
            }
        }
        n=rem;
    }
    if(prev){
        if constexpr(residues){
            // The ending digit of a split token was either inspected in the
            // last vector or is the last digit of this scalar continuation.
            const auto* q=p;
            while(q<last&&*q>32)++q;
            if(q>p&&!(mask>>(q[-1]-'0')&1))*allowed=false;
        }
        if constexpr(tally){
            if(carry){
                int v=0;
                while(p<last&&*p>32)v=10*v+*p++-'0';
                va+=v==a;vb+=v==b;
            }
        }
        while(p<last&&*p>32)++p;
    }
    cur=p;
    for(int i=0;i<n;++i){
        if constexpr(tally){
            int v=scalar();va+=v==a;vb+=v==b;
            if constexpr(residues) if(!(mask>>(v%10)&1))*allowed=false;
        }
        else {
            cur=whitespace(cur);
            while(cur<last&&*cur>32)++cur;
        }
    }
    return {va,vb};
}
static int repetition(int k){
    const auto *p=whitespace(cur),*e=p;
    int x=0;
    while(e<last&&*e>32&&e-p<=5)x=x*10+*e++-'0';
    if(e>=last||*e!=' '||e==p||e-p>5)return 0;
    int step=e-p+1, len=k*step-1;
    if(last-p<=len||p[len]>32)return 0;
    if(memcmp(p,p+step,len-step))return 0;
    cur=p+len;
    return x;
}
static int countTokens(const unsigned char*p,const unsigned char*e){
    unsigned carry=0;int n=0;
    for(;e-p>=32;p+=32){
        auto x=_mm256_loadu_si256((const __m256i*)p);
        unsigned digit=~unsigned(_mm256_movemask_epi8(_mm256_cmpgt_epi8(_mm256_set1_epi8(33),x)));
        n+=popcount(digit&~((digit<<1)|carry));carry=digit>>31;
    }
    for(;p<e;++p){
        unsigned x=*p>32;
        n+=x&&!carry;carry=x;
    }
    return n;
}
static int tryTail(int a,int b,int m,int n,int k,int seen,int wa,int wb,const unsigned char*begin) {
    if(k<25000||k-seen<10000)return -1;
    auto tooOneSided=[&](int dim,int pairs){
        if(!pairs)return 0;
        int low=0,high=0;
        for(int i=1;i*2<dim;++i){low+=freq[i];high+=freq[dim-i];}
        if(low+high<seen/2)return 0;
        return low<high/10?-1:high<low/10?1:0;
    };
    int sideA=tooOneSided(m,a&&wa==inf),sideB=tooOneSided(n,b&&wb==inf);
    if(!sideA&&!sideB)return -1;
    auto e=(const unsigned char*)memchr(cur,'\n',min<ptrdiff_t>(last-cur,8*k));
    if(!e||e-cur<800||e-begin<2*k-1)return -1;
    int hits=0;
    for(int i=0;i<8;++i){
        auto p=e-15-37*i;
        while(p<e&&*p>32)++p;
        while(p<e&&*p<=32)++p;
        int v=0;
        while(p<e&&*p>32)v=v*10+*p++-'0';
        hits+=(sideA&&v>0&&v<m&&sideA*(2*v-m)>0)||(sideB&&v>0&&v<n&&sideB*(2*v-n)>0);
    }
    if(hits<3)return -1;
    int target=min((k-seen)/2,max(a,b)+max(m,n)/3+512);
    auto tail=e-(e-begin)*target/k;
    if(tail<=cur)return -1;
    while(tail<e&&*tail>32)++tail;
    while(tail<e&&*tail<=32)++tail;
    int t=countTokens(tail,e);
    if(!t||t>=k-seen)return -1;
    alignas(64) unsigned saved[10016];
    memcpy(saved,freq,sizeof freq);
    auto save=cur;cur=tail;
    readFreq(t);
    wa=ways(m,a);wb=ways(n,b);
    int best=min(wa,wb);
    if(best<inf&&(wa<inf||a>=best||!a)&&(wb<inf||b>=best||!b)){
        cur=save;
        auto [x,y]=narrow<true>(k-seen-t,wa<inf?m:0,wb<inf?n:0);
        if(whitespace(cur)==tail){
            cur=e;
            return min(wa<inf?2*a-min<int>(a,freq[m]+x):inf,
                       wb<inf?2*b-min<int>(b,freq[n]+y):inf);
        }
    }
    cur=save;
    memcpy(freq,saved,sizeof freq);
    return -1;
}
// A pair either has its smaller member above the cut, or its larger
// member at least span-cut. Count these disjoint ranges (including singles).
alignas(16) static uint16_t decoded[100008];
template<bool withTop>static int cutSuffix(int span,int rows,int remaining,int initial,int cut){
    int mid=span/2;
    auto lo1=_mm_set1_epi32(bit_cast<int>(0x80000000u-unsigned(cut+1)));
    auto lo2=_mm_set1_epi32(bit_cast<int>(0x80000000u-unsigned(span-cut)));
    auto hi1=_mm_set1_epi32(bit_cast<int>(0x80000000u+unsigned(mid-cut)));
    auto hi2=_mm_set1_epi32(bit_cast<int>(0x80000000u+unsigned(cut+1)));
    auto count=[&](__m128i x,int k){
        auto a=_mm_cmpgt_epi32(hi1,_mm_add_epi32(x,lo1));
        auto b=_mm_cmpgt_epi32(hi2,_mm_add_epi32(x,lo2));
        if constexpr(withTop)b=_mm_or_si128(b,_mm_cmpeq_epi32(x,_mm_setzero_si128()));
        unsigned hits=_mm_movemask_ps(_mm_castsi128_ps(_mm_or_si128(a,b)));
        if constexpr(withTop)hits&=(1u<<k)-1;
        return int(popcount(hits));
    };
    auto p=cur;
    int done=0;
    while(remaining>=8&&last-p>=16){
        auto x=_mm_loadu_si128((const __m128i*)p);
        unsigned m=_mm_movemask_epi8(_mm_cmpgt_epi8(_mm_set1_epi8(33),x));
        if(!m)break;
        int k=countN[m];
        if(!k){build(m);k=countN[m];}
        --k;
        x=_mm_xor_si128(x,_mm_set1_epi8('0'));
        auto v=decode(x,_mm_load_si128((const __m128i*)shuffleA[m]));
        initial+=count(v,min(k,4));
        if(k>4){
            auto u=decode(x,_mm_load_si128((const __m128i*)shuffleB[m]));
            initial+=count(u,k-4);
            _mm_storeu_si128((__m128i*)(decoded+done),_mm_packus_epi32(v,u));
        } else {
            _mm_storel_epi64((__m128i*)(decoded+done),_mm_packus_epi32(v,v));
        }
        p+=bit_width(m);remaining-=k;done+=k;
        if(initial>=rows)break;
    }
    cur=p;
    while(initial<rows&&remaining>0){
        int x=scalar();--remaining;
        decoded[done++]=(x==10000)?0:x;
        initial+=(cut<x&&x<=mid)||(span-cut<=x&&x<=span);
    }
    if(initial<rows)return 0;
    int top=0;
    for(int i=0;i<done;++i){
        int x=decoded[i];
        if(x)++freq[x];else ++top;
    }
    freq[10000]+=top;
    return done;
}
static int tryCut(int span,int rows,int remaining,int seen){
    int mid=span/2, score=freq[span];
    for(int i=1;i<=mid;++i)score+=freq[i];
    int first=score, best=score, cut=0;
    for(int h=1;h<=mid;++h){
        score+=int(freq[span-h])-int(freq[h]);
        if(score<best){best=score;cut=h;}
    }
    if(best>=rows||min(first,score)-best<max(128,seen/32)
       ||int64_t(best)*(seen+remaining)>int64_t(rows+rows/8)*seen)return -1;
    if(span==10000)return cutSuffix<true>(span,rows,remaining,best,cut);
    return cutSuffix<false>(span,rows,remaining,best,cut);
}
static int calculate(int a,int b,int m,int n,int k){
    if(!a&&!b){narrow<false>(k);return inf;}
    if(k>=128){
        if(int x=repetition(k)){
            auto cost=[&](int dim,int strips){
                if(!strips)return inf;
                if(x==dim)return strips;
                if(x*2==dim && 2*strips<=k)return 2*strips;
                return inf;
            };
            return min(cost(m,a),cost(n,b));
        }
    }
    auto sCost=[](int r,int s){return r?2*r-min(r,s):inf;};
    if(k>=5000&&(!a||2*a>k)&&(!b||2*b>k)){
        const auto *save=cur;
        auto [x,y]=narrow<true>(k,a?m:0,b?n:0);
        if(a&&(sCost(a,x)>k))a=0;
        if(b&&(sCost(b,y)>k))b=0;
        if(!a&&!b)return inf;
        if((!a||x>=a)&&(!b||y>=b))return min(sCost(a,x),sCost(b,y));
        cur=save;
    }
    memset(freq,0,sizeof freq);
    if(k<7000){
        readFreq(k);
        return min(ways(m,a),ways(n,b));
    }
    const auto* begin=whitespace(cur);
    int r=max(a,b), s=min(a?a:inf,b?b:inf),maxDim=max(m,n);
    int first=min(k,max(512,min(r*2+maxDim*3/4,s*3+maxDim)));
    readFreq(first);
    int done=first;
    bool tried=false;
    while(done<k){
        int wa=ways(m,a),wb=ways(n,b),best=min(wa,wb);
        if(best<inf && (wa<inf||a>=best||!a) && (wb<inf||b>=best||!b)){
            // Once all relevant directions have enough pairs, only their exact straight pieces matter.
            auto [x,y]=narrow<true>(k-done,wa<inf?m:0,wb<inf?n:0);
            return min(wa<inf?sCost(a,freq[m]+x):inf,wb<inf?sCost(b,freq[n]+y):inf);
        }
        if(done==first){
            int result=tryTail(a,b,m,n,k,done,wa,wb,begin);
            if(result>=0)return result;
            if((!a||!b)&&best==inf&&k-done>=10000){
                int scanned=tryCut(a?m:n,a?a:b,k-done,done);
                if(scanned==0)return inf;
                if(scanned>0){done+=scanned;continue;}
            }
        }
        if(!tried && k-done>=4096 && (wa<inf||!a||wb<inf||!b)){
            tried=true;
            int mask=0;
            for(int j=1;j<=10000&&mask!=1023;++j)if(freq[j])mask|=1<<(j%10);
            auto noPairs=[&](int dim){
                for(int j=0;j<10;++j)
                    if((mask>>j&1)&&(mask>>((dim-j%10+10)%10)&1))return false;
                return true;
            };
            bool fa=a&&wa==inf,fb=b&&wb==inf;
            if((fa||fb)&&(!fa||noPairs(m))&&(!fb||noPairs(n))){
                bool yes=true;
                const auto* save=cur;
                auto [x,y]=narrow<true,true>(k-done,a?m:0,b?n:0,mask,&yes);
                if(yes){
                    x+=freq[m];y+=freq[n];
                    return min(a&&(wa<inf||x>=a)?sCost(a,x):inf,b&&(wb<inf||y>=b)?sCost(b,y):inf);
                }
                cur=save;
            }
        }
        int step=min(k-done,max(4096,first/2));
        readFreq(step);
        done+=step;
    }
    return min(ways(m,a),ways(n,b));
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
    for(;;){
        int n=scalar(),m=scalar();
        if(!n&&!m)break;
        int w=scalar(),k=scalar();
        int a=(100*n)%w?0:100*n/w;
        int b=(100*m)%w?0:100*m/w;
        if(a>k)a=0;
        if(b>k||n==m)b=0;
        int ans=calculate(a,b,m,n,k);
        if(ans==1<<30) puts("The Yule Ball can't happen, Draco's father will hear about this");
        else printf("%d\n",ans);
    }
}
