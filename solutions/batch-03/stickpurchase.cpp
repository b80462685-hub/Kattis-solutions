// Exact Stick Purchase. The sparse reach sweep integrates absent starts via
// triangular gap penalties; bounded reach uses threshold lanes. The parser
// streams complete record blocks and never relies on AVX-512 at dispatch.
#include <bits/stdc++.h>
#ifdef __x86_64__
#include <immintrin.h>
#endif
using namespace std;
using L=int64_t;
constexpr int N=2000005;
static int endx[N],len[N],lastY[N],n;
#ifndef BUFFER_BITS
#define BUFFER_BITS 19
#endif
constexpr size_t CH=1<<BUFFER_BITS;
alignas(64) static unsigned char in[CH+64];
static const unsigned char*p,*last;
static inline int rd(const unsigned char*& a){
    while(*a<=' ')++a;
    int x=*a++-'0';
    while(*a>' ')x=10*x+*a++-'0';
    return x;
}
static inline void add(int u,int v,int& unit){
    endx[u]=max(endx[u],v);unit|=v-u-1;
}
#ifdef __x86_64__
alignas(16) static unsigned char shuffleMask[128][16];
static void initMask(){
    for(int a=1;a<=7;++a)for(int b=1;b<=7;++b)
        for(int i=0;i<8;++i){
            shuffleMask[a*16+b][i]=i<8-a?128:i-(8-a);
            shuffleMask[a*16+b][i+8]=i<8-b?128:a+1+i-(8-b);
        }
}
constexpr auto makeCodes(){
    array<uint16_t,65536> a{};
    for(unsigned s=1;s<65536;++s){
        int i=countr_zero(s),j=countr_zero(s&(s-1)),k=j-i-1;
        if(unsigned(i-1)<=6 && unsigned(k-1)<=6)a[s]=(j+1)*256+i*16+k;
    }
    return a;
}
static constexpr auto codes=makeCodes();
template<int K>
static void split(const unsigned char** a){
    a[K]=last;a[0]=p;
    while(a[0]<last && *a[0]<=' ')++a[0];
    for(int i=1;i<K;++i){
        auto x=a[0]+(last-a[0])*i/K;
        while(x<last && (x==a[0] || x[-1]!='\n'))++x;
        a[i]=x;
    }
}
template<int K>
static void finish(const unsigned char** a,const unsigned char** stop,int& unit){
    for(int k=0;k<K;++k)
        while(a[k]<stop[k]){
            while(a[k]<stop[k] && *a[k]<=' ')++a[k];
            if(a[k]<stop[k]){int u=rd(a[k]),v=rd(a[k]);add(u,v,unit);}
        }
}
__attribute__((target("avx512f,avx512bw,avx512dq")))
static int read512(){
    const unsigned char* a[5];split<4>(a);
    const unsigned char* stop[4]={a[1],a[2],a[3],a[4]};
    int unit=0;
    auto lim=_mm512_set1_epi8('0'),m10=_mm512_set1_epi16(266),m100=_mm512_set1_epi32(65636),m10000=_mm512_set1_epi32(75536);
    while(stop[0]-a[0]>=16 && stop[1]-a[1]>=16 && stop[2]-a[2]>=16 && stop[3]-a[3]>=16){
        auto x=_mm512_castsi128_si512(_mm_loadu_si128((const __m128i*)a[0]));
        x=_mm512_inserti32x4(x,_mm_loadu_si128((const __m128i*)a[1]),1);
        x=_mm512_inserti32x4(x,_mm_loadu_si128((const __m128i*)a[2]),2);
        x=_mm512_inserti32x4(x,_mm_loadu_si128((const __m128i*)a[3]),3);
        uint64_t m=_mm512_cmplt_epi8_mask(x,lim);
        unsigned x0=codes[m&65535],x1=codes[m>>16&65535],x2=codes[m>>32&65535],x3=codes[m>>48];
        if(!(x0&&x1&&x2&&x3))break;
        auto y=_mm512_castsi128_si512(_mm_load_si128((const __m128i*)shuffleMask[x0&255]));
        y=_mm512_inserti32x4(y,_mm_load_si128((const __m128i*)shuffleMask[x1&255]),1);
        y=_mm512_inserti32x4(y,_mm_load_si128((const __m128i*)shuffleMask[x2&255]),2);
        y=_mm512_inserti32x4(y,_mm_load_si128((const __m128i*)shuffleMask[x3&255]),3);
        y=_mm512_shuffle_epi8(_mm512_sub_epi8(x,lim),y);
        y=_mm512_madd_epi16(_mm512_maddubs_epi16(y,m10),m100);
        y=_mm512_madd_epi16(_mm512_packs_epi32(y,y),m10000);
        auto s0=_mm512_castsi512_si128(y),s1=_mm512_extracti32x4_epi32(y,1),s2=_mm512_extracti32x4_epi32(y,2),s3=_mm512_extracti32x4_epi32(y,3);
        add(_mm_cvtsi128_si32(s0),_mm_extract_epi32(s0,1),unit);
        add(_mm_cvtsi128_si32(s1),_mm_extract_epi32(s1,1),unit);
        add(_mm_cvtsi128_si32(s2),_mm_extract_epi32(s2,1),unit);
        add(_mm_cvtsi128_si32(s3),_mm_extract_epi32(s3,1),unit);
        a[0]+=x0>>8;a[1]+=x1>>8;a[2]+=x2>>8;a[3]+=x3>>8;
    }
    finish<4>(a,stop,unit);return unit;
}
// Two AVX2 pairs maintain four independent line-aligned byte ranges.
__attribute__((target("avx2"),always_inline))
static inline bool pair256(const unsigned char*& a,const unsigned char*& b,int& unit){
    auto lim=_mm256_set1_epi8('0'),m10=_mm256_set1_epi16(266),m100=_mm256_set1_epi32(65636),m10000=_mm256_set1_epi32(75536);
        auto x=_mm256_castsi128_si256(_mm_loadu_si128((const __m128i*)a));
        x=_mm256_inserti128_si256(x,_mm_loadu_si128((const __m128i*)b),1);
        unsigned m=_mm256_movemask_epi8(_mm256_cmpgt_epi8(lim,x));
        unsigned x0=codes[m&65535],x1=codes[m>>16];
        if(!(x0&&x1))return false;
        auto y=_mm256_castsi128_si256(_mm_load_si128((const __m128i*)shuffleMask[x0&255]));
        y=_mm256_inserti128_si256(y,_mm_load_si128((const __m128i*)shuffleMask[x1&255]),1);
        y=_mm256_shuffle_epi8(_mm256_sub_epi8(x,lim),y);
        y=_mm256_madd_epi16(_mm256_maddubs_epi16(y,m10),m100);
        y=_mm256_madd_epi16(_mm256_packs_epi32(y,y),m10000);
        auto s0=_mm256_castsi256_si128(y),s1=_mm256_extracti128_si256(y,1);
        add(_mm_cvtsi128_si32(s0),_mm_extract_epi32(s0,1),unit);
        add(_mm_cvtsi128_si32(s1),_mm_extract_epi32(s1,1),unit);
        a+=x0>>8;b+=x1>>8;
    return true;
}
__attribute__((target("avx2")))
static int read256(){
    const unsigned char* a[5];split<4>(a);
    const unsigned char* stop[4]={a[1],a[2],a[3],a[4]};
    int unit=0;
    while(stop[0]-a[0]>=16 && stop[1]-a[1]>=16 && stop[2]-a[2]>=16 && stop[3]-a[3]>=16){
        if(!pair256(a[0],a[1],unit) || !pair256(a[2],a[3],unit))break;
    }
    finish<4>(a,stop,unit);return unit;
}
__attribute__((target("avx512f,avx512bw,avx512vbmi2")))
static const unsigned char* clean(){
    const unsigned char* a=p;
    while(a<last && *a<=' ')++a;
    auto b=const_cast<unsigned char*>(p);
    uint64_t previousSpace=0,parity=0;
    const auto lim=_mm512_set1_epi8(32),lf=_mm512_set1_epi8(10);
    while(last-a>=64){
        auto x=_mm512_loadu_si512(a);
        uint64_t ws=_mm512_cmple_epi8_mask(x,lim);
        uint64_t keepSpace=ws&~((ws<<1)|previousSpace),seq=keepSpace;
        previousSpace=ws>>63;
        seq^=seq<<1;seq^=seq<<2;seq^=seq<<4;seq^=seq<<8;seq^=seq<<16;seq^=seq<<32;
        seq^=0-parity;parity=seq>>63;
        x=_mm512_mask_mov_epi8(x,keepSpace,lim);
        x=_mm512_mask_mov_epi8(x,keepSpace&~seq,lf);
        uint64_t keep=~ws|keepSpace;
        _mm512_mask_compressstoreu_epi8(b,keep,x);b+=popcount(keep);
        a+=64;
    }
    while(a<last){
        unsigned x=*a++;
        if(x>32)*b++=x,previousSpace=0;
        else if(!previousSpace){*b++=parity?'\n':' ';parity^=1;previousSpace=1;}
    }
    return b;
}
static bool irregular(){
    int n=min<ptrdiff_t>(256,last-p);
    bool prev=false;
    for(int i=1;i<n;++i){
        unsigned x=p[i];
        if(x<32 && x!='\n')return true;
        if(x<=32 && prev)return true;
        prev=x<=32;
    }
    return false;
}
#endif
static inline L tri(L n){return n*(n+1)/2;}
static inline L tetra(L n){return n*(n+1)*(n+2)/6;}
// Sum triangular penalties for the gap to a fixed predecessor.
static inline L gapSum(int x,int a,int b,int prev){
    if(prev<0)return L(b-a+1)*tri(x);
    int h=x+b-prev-1;
    if(h<=0)return 0;
    int l=x+a-prev-2;
    if(l+1==h)return tri(h);
    return tetra(h)-tetra(max(l,0));
}
#ifdef __x86_64__
// One lane per threshold. last[t] is the number of possible left endpoints
// whose latest feasible start has been seen by position x.
template<int K>
__attribute__((target("avx512f,avx512dq")))
static L reach512(){
    const auto t0=_mm512_setr_epi32(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16);
    const auto zero=_mm512_setzero_si512();
    __m512i seen[K],threshold[K];
    for(int k=0;k<K;++k){seen[k]=zero;threshold[k]=_mm512_add_epi32(t0,_mm512_set1_epi32(16*k));}
    int mx=0,x=0;
    L ans=0;
    const int limit=max(0,n-16*K+1);
    while(x<limit){
        __m512i part[K];for(int k=0;k<K;++k)part[k]=zero;
        int stop=min(limit,x+512);
        for(;x<stop;++x){
            mx=max(mx,endx[x]);
            auto reach=_mm512_set1_epi32(mx-x),here=_mm512_set1_epi32(x+1);
            // Make the bounded threshold groups register-resident, even at -O2.
            [&]<size_t... J>(index_sequence<J...>) __attribute__((target("avx512f,avx512dq"),always_inline)){
                ((seen[J]=_mm512_mask_mov_epi32(seen[J],_mm512_cmpge_epi32_mask(reach,threshold[J]),here),
                    part[J]=_mm512_add_epi32(part[J],seen[J])),...);
            }(make_index_sequence<K>{});
        }
        for(int k=0;k<K;++k){
            auto u=_mm512_cvtepu32_epi64(_mm512_castsi512_si256(part[k]));
            auto v=_mm512_cvtepu32_epi64(_mm512_extracti64x4_epi64(part[k],1));
            ans+=_mm512_reduce_add_epi64(_mm512_add_epi64(u,v));
        }
    }
    for(;x<n;++x){
        mx=max(mx,endx[x]);
        auto reach=_mm512_set1_epi32(mx-x),here=_mm512_set1_epi32(x+1),cap=_mm512_set1_epi32(n-x);
        for(int k=0;k<K;++k){
            seen[k]=_mm512_mask_mov_epi32(seen[k],_mm512_cmpge_epi32_mask(reach,threshold[k]),here);
            ans+=_mm512_mask_reduce_add_epi32(_mm512_cmpge_epi32_mask(cap,threshold[k]),seen[k]);
        }
    }
    return ans;
}
template<int K>
__attribute__((target("avx2")))
static L reach256(){
    const auto t0=_mm256_setr_epi32(0,1,2,3,4,5,6,7);
    const auto zero=_mm256_setzero_si256();
    __m256i seen[K],threshold[K];
    for(int k=0;k<K;++k){seen[k]=zero;threshold[k]=_mm256_add_epi32(t0,_mm256_set1_epi32(8*k));}
    int mx=0,x=0;L ans=0;
    const int limit=max(0,n-8*K+1);
    while(x<limit){
        __m256i part[K];for(int k=0;k<K;++k)part[k]=zero;
        int stop=min(limit,x+512);
        for(;x<stop;++x){
            mx=max(mx,endx[x]);
            auto reach=_mm256_set1_epi32(mx-x),here=_mm256_set1_epi32(x+1);
            [&]<size_t... J>(index_sequence<J...>) __attribute__((target("avx2"),always_inline)){
                ((seen[J]=_mm256_blendv_epi8(seen[J],here,_mm256_cmpgt_epi32(reach,threshold[J])),
                    part[J]=_mm256_add_epi32(part[J],seen[J])),...);
            }(make_index_sequence<K>{});
        }
        for(int k=0;k<K;++k){
            auto u=_mm256_cvtepu32_epi64(_mm256_castsi256_si128(part[k]));
            auto v=_mm256_cvtepu32_epi64(_mm256_extracti128_si256(part[k],1));
            alignas(32) L z[4];_mm256_store_si256((__m256i*)z,_mm256_add_epi64(u,v));
            ans+=z[0]+z[1]+z[2]+z[3];
        }
    }
    for(;x<n;++x){
        mx=max(mx,endx[x]);
        auto reach=_mm256_set1_epi32(mx-x),here=_mm256_set1_epi32(x+1),cap=_mm256_set1_epi32(n-x);
        for(int k=0;k<K;++k){
            seen[k]=_mm256_blendv_epi8(seen[k],here,_mm256_cmpgt_epi32(reach,threshold[k]));
            alignas(32) int z[8];
            _mm256_store_si256((__m256i*)z,_mm256_and_si256(_mm256_cmpgt_epi32(cap,threshold[k]),seen[k]));
            for(int u:z)ans+=u;
        }
    }
    return ans;
}
#endif
static int readBlock(int mode,bool allowClean){
#ifdef __x86_64__
    if(mode==2){
        if(!allowClean || !irregular())return read512();
        auto cut=last;last=clean();if(last<cut)*const_cast<unsigned char*>(last)=0;int q=read512();last=cut;return q;
    }
    if(mode==1)return read256();
#endif
    int f=0;const unsigned char* a=p;
    while(a<last){
        while(a<last && *a<=' ')++a;
        if(a==last)break;
        int u=rd(a),v=rd(a);add(u,v,f);
    }
    return f;
}
// Oversized whitespace or lines without an available cut use a streaming
// scalar token reader. Its state is independent of buffer boundaries.
static int readUnaligned(size_t read){
    int f=0,u=0,v=0;bool haveLeft=false,word=false;
    const unsigned char* a=p;
    auto put=[&]{
        if(haveLeft)add(u,v,f);else u=v;
        haveLeft=!haveLeft;v=0;word=false;
    };
    for(;;){
        const unsigned char* e=in+read;
        for(;a<e;++a){
            if(*a>32){word=true;v=10*v+(*a-'0');}
            else if(word)put();
        }
        if(read<CH)break;
        read=fread(in,1,CH,stdin);a=in;
    }
    if(word)put();
    return f;
}
int main(){
    size_t read=fread(in,1,CH,stdin),carry=0;
    p=in;
    auto header=[&]{
        int u=0;
        bool word=false;
        for(;;){
            if(p==in+read){
                read=fread(in,1,CH,stdin);p=in;
                if(!read)return u;
            }
            if(*p>32){u=10*u+(*p++-'0');word=true;}
            else if(word)return u;
            else ++p;
        }
    };
    n=header();int m=header(),mode=0;
    memset(in+read,0,64);
#if defined(__x86_64__) && !defined(SP_SCALAR)
    if(m>=256 && __builtin_cpu_supports("avx2")){
        initMask();mode=1;
#ifndef SP_AVX2
        if(__builtin_cpu_supports("avx512f") && __builtin_cpu_supports("avx512bw") && __builtin_cpu_supports("avx512dq"))mode=2;
#endif
    }
#endif
    int flags=0;bool allowClean=false;
#if defined(__x86_64__) && !defined(SP_SCALAR) && !defined(SP_AVX2)
    if(mode==2)allowClean=__builtin_cpu_supports("avx512vbmi2");
#endif
    for(;;){
        last=in+read;
        if(read==CH)
            while(last>p && last[-1]!='\n')--last;
        if(read==CH && last==p){flags|=readUnaligned(read);break;}
        flags|=readBlock(mode,allowClean);
        if(read<CH)break;
        carry=in+read-last;
        memmove(in,last,carry);
        read=carry+fread(in+carry,1,CH-carry,stdin);
        memset(in+read,0,64);p=in;
    }
    L sum=0;
    if(flags==0){
        int p=-1;L miss=0;
        for(int x=0;x<n;++x)if(endx[x]){
            int d=x-p-1;miss+=L(d)*(d+1);p=x;
        }
        int d=n-p-1;miss+=L(d)*(d+1);
        sum=tri(n)-(miss>>1);
    }else if((mode==2 && flags<=63) || (mode==1 && flags<=31)){
#if defined(__x86_64__) && !defined(SP_SCALAR)
#ifndef SP_AVX2
        if(mode==2)sum=flags<=15?reach512<1>():flags<=31?reach512<2>():reach512<4>();else
#endif
        {
            if(flags<=7)sum=reach256<1>();
            else if(flags<=15)sum=reach256<2>();
            else sum=reach256<4>();
        }
#endif
    }else{
        // Longer records pop obsolete predecessors and expose exactly
        // the disjoint threshold bands formerly covered by those records.
        int ymax=0,top=0;L loss=0;
        for(int x=0;x<n;++x){
            int y=endx[x];if(y<=ymax)continue;
            ymax=y;
            int d=y-x,a=1;
            while(top && len[top-1]<d){
                --top;int e=len[top];
                loss+=gapSum(x,a,e,lastY[top]);a=e+1;
            }
            loss+=gapSum(x,a,d,top?lastY[top-1]:-1);
            if(top && len[top-1]==d)--top;
            len[top]=d;lastY[top++]=y;
        }
        // The surviving predecessor of each threshold determines
        // its trailing gap; the base is the sum with no missing starts.
        int prior=0;
        for(int i=top-1;i>=0;--i){
            loss+=L(len[i]-prior)*tri(n-lastY[i]);prior=len[i];
        }
        sum=tetra(n)-tetra(n-prior)-loss;
    }
    printf("%.12f\n",double(sum)/tri(n));
#ifdef NUM_EXACT
    fprintf(stderr,"%lld\n",(long long)sum);
#endif
}
