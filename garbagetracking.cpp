// Exact one-sweep solution for Kattis Garbage Tracking.
// Horizontal prefixes count rows inclusively; vertical prefixes integrate
// active per-column rates up to the query ordinate. See rework_validation.
#include <bits/stdc++.h>
#ifdef __x86_64__
#include <immintrin.h>
#endif
using namespace std;
using U=uint64_t;
using I=int64_t;
constexpr int N=200005,W=4501,W2=4512,BL=W2/8, MASK=8191;
static U pat[N],qry[N],moveRow[2*N],req[2*N];
static I ans[N];
static int diff[W+1],diffPos[W+1],diffNeg[W+1],hc[W+1],qc[W+1],hs[W+1],qs[W+1];
static int vert[W2],vc[BL+16],vBase[BL+16];
alignas(64) static I vtime[W2],tmb[BL+16],mBase[BL+16];
alignas(64) static int rateDelta[BL],rate[BL];
alignas(64) static uint32_t corr[W2];
static U base[BL];
static unsigned char* in;
static const unsigned char*p,*last;
static int16_t values[9*N+32],other[9*N+32];
static int16_t *valp,*seg[4]={values,other},*lim[4];
static int nseg;
static char ob[N*16],*out=ob;
static uint32_t decimal[10000];
static void load(){
    size_t i=0,cap=1<<24;
    in=(unsigned char*)malloc(cap+64);
    for(;;){
        size_t lim=cap-i,z=fread(in+i,1,lim,stdin);
        i+=z;
        if(z!=lim)break;
        cap*=2;in=(unsigned char*)realloc(in,cap+64);
    }
    memset(in+i,0,64);p=in;last=in+i;
}
static inline int rd(){
    auto q=p;
    while(*q<=' ')++q;
    bool neg=*q=='-';q+=neg;
    int x=*q++-'0';
    while(*q>' ')x=10*x+(*q++-'0');
    p=q;return neg?-x:x;
}
#ifdef __x86_64__
alignas(32) static unsigned char parseMask[65536][32];
static unsigned parseCode[65536];
static unsigned makeCode(unsigned m){
    int offset=0,len=0;unsigned bits=m,start=0;
    auto tab=parseMask[m],sgn=tab+16;
    while(bits && len<4){
        int end=countr_zero(bits),d=end-offset;
        bits&=bits-1;
        if(!d){++offset;continue;}
        if(d>5)break;
        for(int j=0;j<4;++j){
            tab[len*4+j]=j<4-d?128:end+j-4;
            sgn[len*4+j]=offset;
        }
        start|=1u<<offset; ++len;offset=end+1;
    }
    return parseCode[m]=len?offset|(len<<8)|(start<<16):1;
}
static inline int bounded(const unsigned char*& a){
    bool neg=*a=='-';a+=neg;
    int x=*a++-'0';
    while(*a>' ')x=10*x+(*a++-'0');
    return neg?-x:x;
}
static int16_t v2[9*N+32],v3[9*N+32];
__attribute__((target("avx2"),always_inline))
static inline bool decodePair(const unsigned char*& a,const unsigned char*& b,int16_t*& i,int16_t*& j){
    auto gt=_mm256_set1_epi8(32),minus=_mm256_set1_epi8('-'),zero=_mm256_setzero_si256();
    auto digit=_mm256_set1_epi8('0'),m10=_mm256_set1_epi16(266),m100=_mm256_set1_epi32(65636);
        auto x=_mm256_inserti128_si256(_mm256_castsi128_si256(_mm_loadu_si128((const __m128i*)a)),
                                     _mm_loadu_si128((const __m128i*)b),1);
        unsigned m=~unsigned(_mm256_movemask_epi8(_mm256_cmpgt_epi8(x,gt)));
        unsigned lo=m&65535,hi=m>>16,c=parseCode[lo],d=parseCode[hi];
        if(!c)c=makeCode(lo);
        if(!d)d=makeCode(hi);
        if(c==1 || d==1)return false;
        auto t=_mm256_inserti128_si256(_mm256_castsi128_si256(_mm_load_si128((const __m128i*)parseMask[lo])),
                                      _mm_load_si128((const __m128i*)parseMask[hi]),1);
        auto u=_mm256_inserti128_si256(_mm256_castsi128_si256(_mm_load_si128((const __m128i*)(parseMask[lo]+16))),
                                      _mm_load_si128((const __m128i*)(parseMask[hi]+16)),1);
        auto neg=_mm256_shuffle_epi8(_mm256_cmpeq_epi8(x,minus),u);
        auto y=_mm256_shuffle_epi8(_mm256_max_epi8(_mm256_sub_epi8(x,digit),zero),t);
        y=_mm256_maddubs_epi16(y,m10);
        y=_mm256_madd_epi16(y,m100);
        y=_mm256_sub_epi32(_mm256_xor_si256(y,neg),neg);
        y=_mm256_packs_epi32(y,y);
        _mm_storel_epi64((__m128i*)(i),_mm256_castsi256_si128(y));
        _mm_storel_epi64((__m128i*)(j),_mm256_extracti128_si256(y,1));
        a+=c&255;i+=((c>>8)&255);
        b+=d&255;j+=((d>>8)&255);
    return true;
}
// Two paired vectors decode four independent byte ranges. This overlaps
// the table lookup and arithmetic latencies without requiring BMI2.
__attribute__((target("avx2")))
static void decode(){
    const unsigned char* q[5];q[4]=last;q[0]=p;
    while(q[0]<last && *q[0]<=' ')++q[0];
    for(int i=1;i<4;++i){
        q[i]=q[0]+(last-q[0])*i/4;
        while(q[i]<last && *q[i]>' ')++q[i];
        while(q[i]<last && *q[i]<=' ')++q[i];
    }
    const unsigned char* to[4]={q[1],q[2],q[3],last};
    int16_t* a=values,*b=other,*c=v2,*d=v3;
    auto u=q[0],v=q[1],w=q[2],z=q[3];
    while(to[0]-u>=16 && to[1]-v>=16 && to[2]-w>=16 && to[3]-z>=16){
        if(!decodePair(u,v,a,b) || !decodePair(w,z,c,d))break;
    }
    q[0]=u;q[1]=v;q[2]=w;q[3]=z;
    int16_t* outv[4]={a,b,c,d};
    for(int i=0;i<4;++i)
        while(q[i]<to[i]){
            while(q[i]<to[i] && *q[i]<=' ')++q[i];
            if(q[i]<to[i])*outv[i]++=bounded(q[i]);
        }
    nseg=4;seg[2]=v2;seg[3]=v3;memcpy(lim,outv,sizeof lim);
}
__attribute__((target("avx512f,avx512bw,avx512dq,bmi2")))
static void decode512(){
    const unsigned char* q[5];q[4]=last;q[0]=p;
    while(q[0]<last && *q[0]<=' ')++q[0];
    for(int i=1;i<4;++i){
        q[i]=q[0]+(last-q[0])*i/4;
        while(q[i]<last && *q[i]>' ')++q[i];
        while(q[i]<last && *q[i]<=' ')++q[i];
    }
    const unsigned char* to[4]={q[1],q[2],q[3],last};
    int16_t* outv[4]={values,other,v2,v3};
    auto gt=_mm512_set1_epi8(32),minus=_mm512_set1_epi8('-'),zero=_mm512_setzero_si512();
    auto digit=_mm512_set1_epi8('0'),m10=_mm512_set1_epi16(266),m100=_mm512_set1_epi32(65636);
    while(to[0]-q[0]>=16 && to[1]-q[1]>=16 && to[2]-q[2]>=16 && to[3]-q[3]>=16){
        auto x=_mm512_castsi128_si512(_mm_loadu_si128((const __m128i*)q[0]));
        x=_mm512_inserti32x4(x,_mm_loadu_si128((const __m128i*)q[1]),1);
        x=_mm512_inserti32x4(x,_mm_loadu_si128((const __m128i*)q[2]),2);
        x=_mm512_inserti32x4(x,_mm_loadu_si128((const __m128i*)q[3]),3);
        U m=~U(_mm512_cmpgt_epi8_mask(x,gt));
        unsigned m0=m&65535,m1=m>>16&65535,m2=m>>32&65535,m3=m>>48;
        unsigned c0=parseCode[m0],c1=parseCode[m1],c2=parseCode[m2],c3=parseCode[m3];
        if(!c0)c0=makeCode(m0);
        if(!c1)c1=makeCode(m1);
        if(!c2)c2=makeCode(m2);
        if(!c3)c3=makeCode(m3);
        if(c0==1 || c1==1 || c2==1 || c3==1)break;
        auto y=_mm512_castsi128_si512(_mm_load_si128((const __m128i*)parseMask[m0]));
        y=_mm512_inserti32x4(y,_mm_load_si128((const __m128i*)parseMask[m1]),1);
        y=_mm512_inserti32x4(y,_mm_load_si128((const __m128i*)parseMask[m2]),2);
        y=_mm512_inserti32x4(y,_mm_load_si128((const __m128i*)parseMask[m3]),3);
        U minusbits=_mm512_cmpeq_epi8_mask(x,minus);
        unsigned neg=_pext_u32(minusbits,c0>>16)|(_pext_u32(minusbits>>16,c1>>16)<<4)
                    |(_pext_u32(minusbits>>32,c2>>16)<<8)|(_pext_u32(minusbits>>48,c3>>16)<<12);
        y=_mm512_shuffle_epi8(_mm512_max_epi8(_mm512_sub_epi8(x,digit),zero),y);
        y=_mm512_madd_epi16(_mm512_maddubs_epi16(y,m10),m100);
        y=_mm512_mask_sub_epi32(y,neg,zero,y);
        y=_mm512_packs_epi32(y,y);
        _mm_storel_epi64((__m128i*)outv[0],_mm512_castsi512_si128(y));
        _mm_storel_epi64((__m128i*)outv[1],_mm512_extracti32x4_epi32(y,1));
        _mm_storel_epi64((__m128i*)outv[2],_mm512_extracti32x4_epi32(y,2));
        _mm_storel_epi64((__m128i*)outv[3],_mm512_extracti32x4_epi32(y,3));
        q[0]+=c0&255;q[1]+=c1&255;q[2]+=c2&255;q[3]+=c3&255;
        outv[0]+=((c0>>8)&255);outv[1]+=((c1>>8)&255);outv[2]+=((c2>>8)&255);outv[3]+=((c3>>8)&255);
    }
    for(int w=0;w<4;++w)
        while(q[w]<to[w]){
            while(q[w]<to[w] && *q[w]<=' ')++q[w];
            if(q[w]<to[w])*outv[w]++=bounded(q[w]);
        }
    nseg=4;seg[2]=v2;seg[3]=v3;memcpy(lim,outv,sizeof lim);
}
#endif
static void initOut(){
    for(int x=0;x<10000;++x)
        decimal[x]=(x/1000+48)|((x/100%10+48)<<8)|((x/10%10+48)<<16)|unsigned(x%10+48)<<24;
}
static inline void lead(unsigned x){
    auto v=decimal[x];int s=x<10?3:x<100?2:x<1000?1:0;
    v>>=s*8;memcpy(out,&v,4);out+=4-s;
}
static inline void emit4(unsigned x){
    auto v=decimal[x];memcpy(out,&v,4);out+=4;
}
static inline void wr(U x){
#if __BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__
    if(x<10000)lead(x);
    else{
        U v=x/10000;unsigned a=x-v*10000;
        if(v<10000)lead(v);
        else{
            U w=v/10000;unsigned b=v-w*10000;
            if(w<10000)lead(w);
            else{unsigned a=w/10000;lead(a);emit4(w-a*10000);}
            emit4(b);
        }
        emit4(a);
    }
#else
    out=to_chars(out,out+16,x).ptr;
#endif
    *out++='\n';
}
// Coordinates fit 13 bits; row buckets carry the ends in one word.
static inline U enc(int l,int r,int c){return l|(U(r)<<13)|(U(c)<<26);}
static inline U prefix(int x){
    int b=x>>3,d=x&7;
    return base[b]+(d?uint32_t(corr[x-1]+uint32_t(rate[b])*d):0);
}
static inline I vprefix(int x,int y){
    int b=x>>3,d=x&7,c=vBase[b];I m=mBase[b];
    for(int i=b*8;i<b*8+d;++i)c+=vert[i],m+=vtime[i];
    return I(y)*c-m;
}
static inline void vertical(int p,int c,int y){
    I t=I(c)*y;
    vert[p]+=c;vc[p/8]+=c;
    vtime[p]+=t;tmb[p/8]+=t;
}
template<bool fast>
static inline int integer(){
    if constexpr(fast)return *valp++;
    else return rd();
}
template<bool fast>
static inline void readRobot(int i){
    int l=integer<fast>()+2250,y=integer<fast>()+2250,r=l+integer<fast>(),Y=y+integer<fast>(),c=integer<fast>();
    int ll=min(l,r),rr=max(l,r),yy=min(y,Y),YY=max(y,Y);l=ll;r=rr;y=yy;Y=YY;
    U z=enc(l,r,y)|(U(Y)<<39)|(U(c)<<52);
    pat[i]=z;
    ++hc[y+1];++hc[Y+1];diff[l]+=2*c;diff[r]-=2*c;diffPos[l]+=2*c;diffNeg[r]+=2*c;
}
template<bool fast>
static inline void readQuery(int i){
    int l=integer<fast>()+2250,y=integer<fast>()+2250,r=l+integer<fast>(),Y=y+integer<fast>();
    int ll=min(l,r),rr=max(l,r),yy=min(y,Y),YY=max(y,Y);l=ll;r=rr;y=yy;Y=YY;
    U z=enc(l,r,y)|(U(Y)<<39);
    qry[i]=z;
    if(y)++qc[y];++qc[Y+1];
}
static void readInputFast(int n,int q){
    int i=0,j=0;
    int16_t tail[8];
    int have=0;
    for(int k=0;k<nseg;++k){
        valp=seg[k];auto end=lim[k];
        while(have && valp<end){
            tail[have++]=*valp++;
            if(have==(i<n?5:4)){
                auto saved=valp;valp=tail;
                if(i<n)readRobot<true>(i++);
                else if(j<q)readQuery<true>(j++);
                valp=saved;have=0;
            }
        }
        int a=min<int>(n-i,(end-valp)/5)+i;
        for(;i<a;++i)readRobot<true>(i);
        if(i==n){
            int b=min<int>(q-j,(end-valp)/4)+j;
            for(;j<b;++j)readQuery<true>(j);
        }
        while(valp<end)tail[have++]=*valp++;
    }
}
// A robot contributes horizontal intervals at both rows and a vertical
// rate change at each corner. A query uses only two paired row events.
static void build(int n,int q){
    for(int y=1;y<=W;++y)hc[y]+=hc[y-1],qc[y]+=qc[y-1];
    memcpy(hs,hc,W*sizeof(int));memcpy(qs,qc,W*sizeof(int));
    for(int i=0;i<n;++i){
        U a=pat[i];int y=a>>26&MASK,Y=a>>39&MASK;
        U b=(a&((1ull<<26)-1))|((a>>52)<<26);
        b|=U(y==Y)<<38;
        moveRow[hs[y]++]=b;moveRow[hs[Y]++]=b|(1ull<<37);
    }
    for(int i=0;i<q;++i){
        U a=qry[i];int y=a>>26&MASK,Y=a>>39&MASK;
        U b=(a&((1ull<<26)-1))|(U(i)<<27);
        if(y)req[qs[y-1]++]=b|(1u<<26);
        req[qs[Y]++]=b;
    }
}
// Each vertical prefix is y times the sum of rate changes, minus their
// ordinate-weighted sum. A lower query event has y_query = y_sweep + 1.
static inline void scanVertical(){
    int c=0;I m=0;
    for(int i=0;i<BL;++i){
        vBase[i]=c;mBase[i]=m;c+=vc[i];m+=tmb[i];
    }
}
#ifdef __x86_64__
alignas(64) static uint32_t tail[BL+16],rt[BL+16];
alignas(64) static U bs64[BL+16];
alignas(64) static int corner[W2+32],vcorn[W2+32],tag[W2+32],touched[W2+32];
template<int b,bool signedLocal>
static inline U endF(int x){
    int a=x/b,d=x&(b-1);
    if constexpr(signedLocal)return bs64[a]+(d?I(int32_t(corr[x-1]))+I(rt[a])*d:0);
    else return bs64[a]+(d?uint32_t(corr[x-1]+rt[a]*d):0);
}
__attribute__((target("avx512f,avx512bw,avx512dq")))
static inline __m512i prefix32(__m512i v){
    auto id=_mm512_setr_epi32(0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15);
    v=_mm512_add_epi32(v,_mm512_maskz_permutexvar_epi32(65534,_mm512_sub_epi32(id,_mm512_set1_epi32(1)),v));
    v=_mm512_add_epi32(v,_mm512_maskz_permutexvar_epi32(65532,_mm512_sub_epi32(id,_mm512_set1_epi32(2)),v));
    v=_mm512_add_epi32(v,_mm512_maskz_permutexvar_epi32(65520,_mm512_sub_epi32(id,_mm512_set1_epi32(4)),v));
    v=_mm512_add_epi32(v,_mm512_maskz_permutexvar_epi32(65280,_mm512_sub_epi32(id,_mm512_set1_epi32(8)),v));
    return v;
}
__attribute__((target("avx512f,avx512bw,avx512dq")))
static inline __m512i prefix64(__m512i v){
    auto id=_mm512_setr_epi64(0,1,2,3,4,5,6,7);
    v=_mm512_add_epi64(v,_mm512_maskz_permutexvar_epi64(254,_mm512_sub_epi64(id,_mm512_set1_epi64(1)),v));
    v=_mm512_add_epi64(v,_mm512_maskz_permutexvar_epi64(252,_mm512_sub_epi64(id,_mm512_set1_epi64(2)),v));
    v=_mm512_add_epi64(v,_mm512_maskz_permutexvar_epi64(240,_mm512_sub_epi64(id,_mm512_set1_epi64(4)),v));
    return v;
}
template<int B,bool signedLocal>
__attribute__((target("avx512f,avx512bw,avx512dq")))
static inline void blockScan(){
    int v=0;U w=0;
    constexpr int NB=(W+B-1)/B;
    for(int a=0;a+16<=NB;a+=16){
        auto y=_mm512_load_si512(rateDelta+a);
        auto u=_mm512_add_epi32(_mm512_set1_epi32(v),prefix32(y));
        auto r=_mm512_sub_epi32(u,y);
        _mm512_store_si512(rt+a,r);
        __m512i z0,z1;
        if constexpr(signedLocal){
            auto tailv=_mm512_load_si512(tail+a);
            z0=_mm512_add_epi64(_mm512_cvtepi32_epi64(_mm512_castsi512_si256(tailv)),_mm512_slli_epi64(_mm512_cvtepi32_epi64(_mm512_castsi512_si256(r)),countr_zero(unsigned(B))));
            z1=_mm512_add_epi64(_mm512_cvtepi32_epi64(_mm512_extracti64x4_epi64(tailv,1)),_mm512_slli_epi64(_mm512_cvtepi32_epi64(_mm512_extracti64x4_epi64(r,1)),countr_zero(unsigned(B))));
        }else{
            auto x=_mm512_add_epi32(_mm512_slli_epi32(r,countr_zero(unsigned(B))),_mm512_load_si512(tail+a));
            z0=_mm512_cvtepu32_epi64(_mm512_castsi512_si256(x));
            z1=_mm512_cvtepu32_epi64(_mm512_extracti64x4_epi64(x,1));
        }
        auto c0=_mm512_add_epi64(prefix64(z0),_mm512_set1_epi64(w));
        auto carry=_mm512_permutexvar_epi64(_mm512_set1_epi64(7),c0);
        auto c1=_mm512_add_epi64(prefix64(z1),carry);
        _mm512_store_si512(bs64+a,_mm512_sub_epi64(c0,z0));
        _mm512_store_si512(bs64+a+8,_mm512_sub_epi64(c1,z1));
        w=_mm_cvtsi128_si64(_mm_srli_si128(_mm512_extracti64x2_epi64(c1,3),8));
        v=_mm_cvtsi128_si32(_mm_srli_si128(_mm512_extracti32x4_epi32(u,3),12));
    }
    for(int a=NB&~15;a<NB;++a){
        rt[a]=v;bs64[a]=w;
        if constexpr(signedLocal)w+=I(int32_t(tail[a]))+I(v)*B;
        else w+=uint32_t(tail[a]+uint32_t(v)*B);
        v+=rateDelta[a];
    }
}
template<int B>
__attribute__((target("avx512f,avx512bw,avx512dq")))
static inline void revise512(int x,int c,const __m512i* r0,const __m512i* r1){
    int a=x/B,t=x&(B-1),k=x-t;
    rateDelta[a]+=c;tail[a]+=uint32_t(c)*(B-t);
    auto w=_mm512_set1_epi32(c),v=_mm512_mullo_epi32(r0[t],w);
    if constexpr(B>=16)_mm512_store_si512(corr+k,_mm512_add_epi32(_mm512_load_si512(corr+k),v));
    else _mm256_store_si256((__m256i*)(corr+k),_mm256_add_epi32(_mm256_load_si256((const __m256i*)(corr+k)),_mm512_castsi512_si256(v)));
    if constexpr(B==32)
        _mm512_store_si512(corr+k+16,_mm512_add_epi32(_mm512_load_si512(corr+k+16),_mm512_mullo_epi32(r1[t],w)));
}
template<int B>
__attribute__((target("avx512f,avx512bw,avx512dq")))
static inline void horizontal512(int l,int r,int c,const __m512i* r0,const __m512i* r1){
    if(l/B!=r/B){
        revise512<B>(l,c,r0,r1);
        revise512<B>(r,-c,r0,r1);
        return;
    }
    if(l==r)return;
    const int a=l/B,k=a*B,lo=l&(B-1),ro=r&(B-1);
    tail[a]+=c*(r-l);
    auto w=_mm512_set1_epi32(c),v=_mm512_mullo_epi32(_mm512_sub_epi32(r0[lo],r0[ro]),w);
    if constexpr(B>=16)_mm512_store_si512(corr+k,_mm512_add_epi32(_mm512_load_si512(corr+k),v));
    else _mm256_store_si256((__m256i*)(corr+k),_mm256_add_epi32(_mm256_load_si256((const __m256i*)(corr+k)),_mm512_castsi512_si256(v)));
    if constexpr(B==32)
        _mm512_store_si512(corr+k+16,_mm512_add_epi32(_mm512_load_si512(corr+k+16),_mm512_mullo_epi32(_mm512_sub_epi32(r1[lo],r1[ro]),w)));
}
alignas(64) static int vrt[W2+32], vtotal[BL+16], vbefore[BL+16];
alignas(64) static I vtm[W2+32], mtotal[BL+16], mbefore[BL+16];
__attribute__((target("avx512f,avx512bw,avx512dq,avx512vl")))
static inline void vertical512(int x,int c,int y){
    int a=x/8,k=x&~7;
    I t=I(c)*y;
    vtotal[a]+=c; mtotal[a]+=t;
    unsigned m=254u<<(x&7);
    auto v=_mm256_load_si256((__m256i*)(vrt+k));
    auto u=_mm512_load_si512(vtm+k);
    _mm256_store_si256((__m256i*)(vrt+k),_mm256_mask_add_epi32(v,m,v,_mm256_set1_epi32(c)));
    _mm512_store_si512(vtm+k,_mm512_mask_add_epi64(u,m,u,_mm512_set1_epi64(t)));
}
__attribute__((target("avx512f,avx512bw,avx512dq")))
static inline void scanVertical512(){
    int c=0;I m=0;
    for(int i=0;i+16<=BL;i+=16){
        auto x=_mm512_load_si512(vtotal+i);
        auto u=_mm512_add_epi32(prefix32(x),_mm512_set1_epi32(c));
        _mm512_store_si512(vbefore+i,_mm512_sub_epi32(u,x));
        c=_mm_cvtsi128_si32(_mm_srli_si128(_mm512_extracti32x4_epi32(u,3),12));
        auto z0=_mm512_load_si512(mtotal+i);
        auto z1=_mm512_load_si512(mtotal+i+8);
        auto c0=_mm512_add_epi64(prefix64(z0),_mm512_set1_epi64(m));
        auto c1=_mm512_add_epi64(prefix64(z1),_mm512_permutexvar_epi64(_mm512_set1_epi64(7),c0));
        _mm512_store_si512(mbefore+i,_mm512_sub_epi64(c0,z0));
        _mm512_store_si512(mbefore+i+8,_mm512_sub_epi64(c1,z1));
        m=_mm_cvtsi128_si64(_mm_srli_si128(_mm512_extracti64x2_epi64(c1,3),8));
    }
    for(int i=BL&~15;i<BL;++i){
        vbefore[i]=c;mbefore[i]=m;c+=vtotal[i];m+=mtotal[i];
    }
}
static inline I vintervalVector(int l,int r,int y){
    int a=l/8,b=r/8;
    int c=vrt[r]-vrt[l]+(vbefore[b]-vbefore[a]);
    I m=vtm[r]-vtm[l]+(mbefore[b]-mbefore[a]);
    return I(y)*c-m;
}
template<int B,bool signedLocal=false>
__attribute__((target("avx512f,avx512bw,avx512dq,avx512vl")))
static void sweep512(){
    auto h=hc,z=qc;auto mv=moveRow,rq=req;
    memset(corr,0,sizeof corr);memset(rateDelta,0,sizeof rateDelta);memset(tail,0,sizeof tail);
    memset(tag,0,sizeof tag);
    __m512i r0[B],r1[B],zero=_mm512_setzero_si512();
    auto seq=_mm512_setr_epi32(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16);
    for(int i=0;i<B;++i){
        r0[i]=_mm512_max_epi32(zero,_mm512_sub_epi32(seq,_mm512_set1_epi32(i)));
        if constexpr(B==32)
            r1[i]=_mm512_max_epi32(zero,_mm512_sub_epi32(seq,_mm512_set1_epi32(i-16)));
    }
    for(int y=0;y<W;++y){
        if(h[y+1]-h[y]>=512){
            int n=0,t=y+1;
            for(int i=h[y];i<h[y+1];++i){
                U z=mv[i];int l=z&MASK,r=z>>13&MASK,c=(z>>26)&2047,d=z>>38?0:(z>>37?-c:c);
                if(tag[l]!=t){tag[l]=t;corner[l]=vcorn[l]=0;touched[n++]=l;}
                if(tag[r]!=t){tag[r]=t;corner[r]=vcorn[r]=0;touched[n++]=r;}
                corner[l]+=c;corner[r]-=c;vcorn[l]+=d;vcorn[r]+=d;
            }
            for(int i=0;i<n;++i){
                int x=touched[i],c=corner[x],d=vcorn[x];
                if(c)revise512<B>(x,c,r0,r1);
                if(d)vertical512(x,d,y);
            }
        }else{
            for(int i=h[y];i<h[y+1];++i){
                U z=mv[i];int l=z&MASK,r=z>>13&MASK,c=(z>>26)&2047,d=z>>38?0:(z>>37?-c:c);
                horizontal512<B>(l,r,c,r0,r1);
                if(d) {if(l==r)vertical512(l,2*d,y);else{vertical512(l,d,y);vertical512(r,d,y);}}
            }
        }
        if(z[y]==z[y+1])continue;
        blockScan<B,signedLocal>();scanVertical512();
        for(int i=z[y];i<z[y+1];++i){
            U p=rq[i];int l=p&MASK,r=p>>13&MASK,b=(p>>26)&1;
            I ans0=I(endF<B,signedLocal>(r)-endF<B,signedLocal>(l))+vintervalVector(l,r+1,y+b);
            ans[p>>27]+=b?-ans0:ans0;
        }
    }
}
// If the positive and negative ramp masses each fit, the signed local
// correction fits independently of the size of the incoming integral.
static bool signedSafe(){
    I p=0,m=0;
    for(int x=0;x<W;++x){
        p+=I(32-(x&31))*diffPos[x];m+=I(32-(x&31))*diffNeg[x];
        if((x&31)==31){if(max(p,m)>INT32_MAX)return false;p=m=0;}
    }
    return max(p,m)<=INT32_MAX;
}
// A modular local sum can be lifted exactly if its final nonnegative
// block integral fits uint32_t. Live horizontal integrals only increase.
static int choose(){
    U sums[2]{},peak[2]{};
    int c=0;
    for(int i=0;i<W;++i){
        c+=diff[i];
        sums[0]+=c;sums[1]+=c;
        if((i&15)==15){peak[0]=max(peak[0],sums[0]);sums[0]=0;}
        if((i&31)==31){peak[1]=max(peak[1],sums[1]);sums[1]=0;}
    }
    if(max(peak[1],sums[1])<=UINT32_MAX)return 32;
    if(max(peak[0],sums[0])<=UINT32_MAX)return 16;
    return 8;
}

template<int B>
__attribute__((target("avx2")))
static inline void revise256(int x,int c,const __m256i (*r0)[B/8]){
    const int a=x/B,t=x&(B-1),k=x-t;
    rateDelta[a]+=c;tail[a]+=uint32_t(c)*(B-t);
    auto w=_mm256_set1_epi32(c);
    for(int j=0;j<B/8;++j){
        auto ptr=(__m256i*)(corr+k+j*8);
        _mm256_store_si256(ptr,_mm256_add_epi32(_mm256_load_si256(ptr),_mm256_mullo_epi32(r0[t][j],w)));
    }
}
template<int B>
__attribute__((target("avx2")))
static inline void horizontal256(int l,int r,int c,const __m256i (*r0)[B/8]){
    if(l/B!=r/B){
        revise256<B>(l,c,r0);revise256<B>(r,-c,r0);return;
    }
    if(l==r)return;
    const int a=l/B,k=a*B,lo=l&(B-1),ro=r&(B-1);
    tail[a]+=c*(r-l);
    auto w=_mm256_set1_epi32(c);
    for(int j=0;j<B/8;++j){
        auto ptr=(__m256i*)(corr+k+j*8);
        auto r=_mm256_sub_epi32(r0[lo][j],r0[ro][j]);
        _mm256_store_si256(ptr,_mm256_add_epi32(_mm256_load_si256(ptr),_mm256_mullo_epi32(r,w)));
    }
}
// Store exact exclusive local prefixes of eight columns. Update the rate
// and moment lanes strictly to the right of that impulse within the block.
__attribute__((target("avx2")))
static inline void vertical256(int x,int c,int y){
    const int a=x/8,k=x&~7,i=x&7;
    I t=I(c)*y;
    vtotal[a]+=c; mtotal[a]+=t;
    auto b=_mm256_set1_epi32(i),d=_mm256_set1_epi64x(i),v=_mm256_set1_epi32(c),m=_mm256_set1_epi64x(t);
    auto vp=(__m256i*)(vrt+k),mp=(__m256i*)(vtm+k);
    _mm256_store_si256(vp,_mm256_add_epi32(_mm256_load_si256(vp),_mm256_and_si256(v,_mm256_cmpgt_epi32(_mm256_setr_epi32(0,1,2,3,4,5,6,7),b))));
    _mm256_store_si256(mp,_mm256_add_epi64(_mm256_load_si256(mp),_mm256_and_si256(m,_mm256_cmpgt_epi64(_mm256_setr_epi64x(0,1,2,3),d))));
    _mm256_store_si256(mp+1,_mm256_add_epi64(_mm256_load_si256(mp+1),_mm256_and_si256(m,_mm256_cmpgt_epi64(_mm256_setr_epi64x(4,5,6,7),d))));
}
static inline void scanVertical256(){
    int c=0;I m=0;
    for(int i=0;i<BL;++i){
        vbefore[i]=c;mbefore[i]=m;c+=vtotal[i];m+=mtotal[i];
    }
}
template<int B>
__attribute__((target("avx2")))
static inline void blockScan256(){
    int v=0;U w=0;
    constexpr int NB=(W+B-1)/B;
    for(int a=0;a<NB;++a){
        rt[a]=v;bs64[a]=w;
        w+=uint32_t(tail[a]+uint32_t(v)*B);
        v+=rateDelta[a];
    }
}
template<int B>
__attribute__((target("avx2")))
static void sweep256(){
    auto h=hc,z=qc;auto mv=moveRow,rq=req;
    memset(corr,0,sizeof corr);memset(rateDelta,0,sizeof rateDelta);memset(tail,0,sizeof tail);
    memset(tag,0,sizeof tag);
    alignas(32) __m256i r0[B][B/8];
    auto seq=_mm256_setr_epi32(1,2,3,4,5,6,7,8),zero=_mm256_setzero_si256();
    for(int i=0;i<B;++i)
        for(int k=0;k<B/8;++k)
            r0[i][k]=_mm256_max_epi32(zero,_mm256_add_epi32(seq,_mm256_set1_epi32(8*k-i)));
    for(int y=0;y<W;++y){
        if(h[y+1]-h[y]>=512){
            int n=0,t=y+1;
            for(int i=h[y];i<h[y+1];++i){
                U z=mv[i];int l=z&MASK,r=z>>13&MASK,c=(z>>26)&2047,d=z>>38?0:(z>>37?-c:c);
                if(tag[l]!=t){tag[l]=t;corner[l]=vcorn[l]=0;touched[n++]=l;}
                if(tag[r]!=t){tag[r]=t;corner[r]=vcorn[r]=0;touched[n++]=r;}
                corner[l]+=c;corner[r]-=c;vcorn[l]+=d;vcorn[r]+=d;
            }
            for(int i=0;i<n;++i){
                int x=touched[i],c=corner[x],d=vcorn[x];
                if(c)revise256<B>(x,c,r0);
                if(d)vertical256(x,d,y);
            }
        }else{
            for(int i=h[y];i<h[y+1];++i){
                U z=mv[i];int l=z&MASK,r=z>>13&MASK,c=(z>>26)&2047,d=z>>38?0:(z>>37?-c:c);
                horizontal256<B>(l,r,c,r0);
                if(d) {if(l==r)vertical256(l,2*d,y);else{vertical256(l,d,y);vertical256(r,d,y);}}
            }
        }
        if(z[y]==z[y+1])continue;
        blockScan256<B>();scanVertical256();
        for(int i=z[y];i<z[y+1];++i){
            U p=rq[i];int l=p&MASK,r=p>>13&MASK,b=(p>>26)&1;
            I ans0=I(endF<B,false>(r)-endF<B,false>(l))+vintervalVector(l,r+1,y+b);
            ans[p>>27]+=b?-ans0:ans0;
        }
    }
}
// If the positive and negative ramp masses each fit, the signed local
// correction fits independently of the size of the incoming integral.
#endif
static void sweepScalar(){
    auto h=hc,z=qc;auto mv=moveRow,rq=req;
    memset(corr,0,sizeof corr);memset(rateDelta,0,sizeof rateDelta);
    for(int y=0;y<W;++y){
        for(int i=h[y];i<h[y+1];++i){
            U z=mv[i];int l=z&MASK,r=z>>13&MASK,c=(z>>26)&2047,d=z>>38?0:(z>>37?-c:c);
            vertical(l,d,y);vertical(r,d,y);
            int a=l/8,b=r/8;
            rateDelta[a]+=c;rateDelta[b]-=c;
            for(int j=l&7;j<8;++j)corr[a*8+j]+=c*(j-(l&7)+1);
            for(int j=r&7;j<8;++j)corr[b*8+j]-=c*(j-(r&7)+1);
        }
        if(z[y]==z[y+1])continue;
        int v=0;U w=0;
        for(int b=0;b<BL;++b){
            rate[b]=v;base[b]=w;
            w+=uint32_t(corr[8*b+7]+uint32_t(v)*8);
            v+=rateDelta[b];
        }
        scanVertical();
        for(int i=z[y];i<z[y+1];++i){
            U p=rq[i];int l=p&MASK,r=p>>13&MASK,b=(p>>26)&1;
            I ans0=I(prefix(r)-prefix(l))+vprefix(r+1,y+b)-vprefix(l,y+b);
            ans[p>>27]+=b?-ans0:ans0;
        }
    }
}
int main(){
    load();int n=rd(),q=rd();
#if defined(__x86_64__) && !defined(GT_SCALAR)
    if(n+q>=4096 && __builtin_cpu_supports("avx2")){
#if !defined(GT_AVX2)
        if(__builtin_cpu_supports("avx512f") && __builtin_cpu_supports("avx512dq") && __builtin_cpu_supports("avx512bw") && __builtin_cpu_supports("bmi2"))decode512();
        else
#endif
        decode();
        readInputFast(n,q);
    }else
#endif
    {for(int i=0;i<n;++i)readRobot<false>(i);for(int i=0;i<q;++i)readQuery<false>(i);}
    build(n,q);
#if defined(__x86_64__) && !defined(GT_SCALAR) && !defined(GT_AVX2)
    if(__builtin_cpu_supports("avx512f") && __builtin_cpu_supports("avx512dq") && __builtin_cpu_supports("avx512bw") && __builtin_cpu_supports("avx512vl")){
        int b=choose();
        if(b==32)sweep512<32>();
        else if(signedSafe())sweep512<32,true>();
        else if(b==16)sweep512<16>();
        else sweep512<8>();
    }else
#endif
#if defined(__x86_64__) && !defined(GT_SCALAR)
    if(__builtin_cpu_supports("avx2")){
        int b=choose();
        if(b>=16)sweep256<16>();
        else sweep256<8>();
    }else
#endif
    sweepScalar();
    initOut();
    for(int i=0;i<q;++i)wr(ans[i]);
    fwrite(ob,1,out-ob,stdout);
}
