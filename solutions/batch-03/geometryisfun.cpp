#include <bits/stdc++.h>
#include <sys/mman.h>
#include <unistd.h>
#if defined(__x86_64__)
#include <immintrin.h>
#endif
using namespace std;
using ll=long long;
using U=uint64_t;
using P=pair<int,int>;
constexpr ll MOD=10000003233LL, INF=1LL<<60;
constexpr int MAXQ=1000000, X=10000, COL=2*X+1, OUT=1<<20;
const unsigned char *cursor,*inputEnd;
unsigned char *fallbackInput;
alignas(64) char output[OUT+64];
alignas(64) uint32_t text4[10000],leadText[10001];
unsigned char leadSize[10001];

void loadInput() {
    off_t begin=lseek(0,0,SEEK_CUR);
    if(begin>=0) {
        off_t end=lseek(0,0,SEEK_END);
        lseek(0,begin,SEEK_SET);
        if(end>begin) {
            void *p=mmap(nullptr,end,PROT_READ,MAP_PRIVATE,0,0);
            if(p!=MAP_FAILED) {
                cursor=static_cast<const unsigned char*>(p)+begin;
                inputEnd=static_cast<const unsigned char*>(p)+end;
                return;
            }
        }
    }
    size_t off=0,capacity=1<<24;
    fallbackInput=static_cast<unsigned char*>(malloc(capacity));
    for(;;) {
        if(off==capacity) {
            capacity*=2;
            fallbackInput=static_cast<unsigned char*>(realloc(fallbackInput,capacity));
        }
        ssize_t got=read(0,fallbackInput+off,capacity-off);
        if(got<0 && errno==EINTR)continue;
        if(got<=0)break;
        off+=got;
    }
    cursor=fallbackInput;inputEnd=fallbackInput+off;
}

inline int decimal8(U w,unsigned n) {
    w=(w<<((8-n)*8))&0x0f0f0f0f0f0f0f0fULL;
    w=(10*w+(w>>8))&0x00ff00ff00ff00ffULL;
    w=(100*w+(w>>16))&0x0000ffff0000ffffULL;
    return uint32_t(10000*w+(w>>32));
}
inline int number() {
    const unsigned char *p=cursor;
    while(p<inputEnd && *p<=32)++p;
    int sign=*p=='-';
    p+=sign;
    if(inputEnd-p>=8) {
        U w;
        memcpy(&w,p,8);
        if constexpr(endian::native==endian::big)w=__builtin_bswap64(w);
        U mark=(w-0x3030303030303030ULL)&0x8080808080808080ULL;
        if(mark) {
            unsigned n=__builtin_ctzll(mark)>>3;
            cursor=p+n+1;
            int x=decimal8(w,n);
            return (x^(-sign))+sign;
        }
    }
    int x=0;
    for(;p<inputEnd && *p>32;++p)x=10*x+*p-'0';
    cursor=p+(p<inputEnd);
    return (x^(-sign))+sign;
}

inline unsigned decimal4(uint32_t w,unsigned n) {
    w=(w<<((4-n)*8))&0x0f0f0f0fU;
    w=(10*w+(w>>8))&0x00ff00ffU;
    return 100*(w&255)+(w>>16);
}
inline int coord() {
    const unsigned char *p=cursor;
    if(inputEnd-p<7 || *p<=32)return number();
    int sign=*p=='-';
    p+=sign;
    uint32_t w;
    memcpy(&w,p,4);
    if constexpr(endian::native==endian::big)w=__builtin_bswap32(w);
    uint32_t mark=(w-0x30303030U)&0x80808080U;
    unsigned n=mark ? __builtin_ctz(mark)>>3 : 4;
    int x;
    if(n==4 && p[4]>32) {
        if(w!=0x30303031U || p[4]!='0' || p[5]>32)return number();
        x=10000;n=5;
    } else x=decimal4(w,n);
    cursor=p+n+1;
    return (x^(-sign))+sign;
}
inline int growth() {
    const unsigned char *p=cursor;
    if(inputEnd-p<5 || *p<=32)return number();
    if(p[1]<=32) {
        cursor=p+2;
        return *p-'0';
    }
    uint32_t w;
    memcpy(&w,p,4);
    if constexpr(endian::native==endian::big)w=__builtin_bswap32(w);
    uint32_t mark=(w-0x30303030U)&0x80808080U;
    if(!mark && p[4]>32)return number();
    unsigned n=mark ? __builtin_ctz(mark)>>3 : 4;
    cursor=p+n+1;
    return decimal4(w,n);
}

vector<array<int,3>> runs;
void readFactors(int out[],int n) {
    const unsigned char *start=cursor;
    int q=growth(),f=q,i=1,len=cursor-start;
    out[0]=f;
    if(len>=2 && len<=5 && cursor[-1]==' ' && *start>32 &&
       n>=17 && inputEnd-cursor>=16*len && memcmp(cursor,start,len)==0) {
        unsigned char pattern[80];
        memcpy(pattern,start,len);
        for(int p=len;p<16*len;p+=len)memcpy(pattern+p,pattern,len);
        while(i<n) {
            int from=i;
            while(i+16<=n && inputEnd-cursor>=16*len && memcmp(cursor,pattern,16*len)==0) {
                for(int j=0;j<16;++j)out[i+j]=f+(j+1)*q;
                i+=16;f+=16*q;cursor+=16*len;
            }
            if(i-from>=16)runs.push_back({from,i,q});
            if(i<n)out[i++]=(f+=growth());
        }
    } else for(;i<n;++i)out[i]=(f+=growth());
}

void initText() {
    for(int i=0;i<10000;++i) {
        char s[4]={char('0'+i/1000),char('0'+i/100%10),char('0'+i/10%10),char('0'+i%10)};
        memcpy(text4+i,s,4);
        int start=i>=1000?0:i>=100?1:i>=10?2:3;
        memcpy(leadText+i,s+start,4-start);leadSize[i]=4-start;
    }
    memcpy(leadText+10000,"1000",4);
}
inline char *printCode(char *dst,U x) {
    if(x>=100000000) {
        U a=x/10000,b=x/100000000;
        uint32_t d=leadText[b];
        memcpy(dst,&d,4);
        dst+=leadSize[b];
        uint32_t words[2]={text4[a-10000*b],text4[x-10000*a]};
        memcpy(dst,words,8);
        dst+=8;
    } else if(x>=10000) {
        unsigned a=x/10000;
        uint32_t d=leadText[a],low=text4[x-10000*a];
        memcpy(dst,&d,4);
        dst+=leadSize[a];
        memcpy(dst,&low,4);dst+=4;
    } else {
        uint32_t d=leadText[x];
        memcpy(dst,&d,4);dst+=leadSize[x];
    }
    *dst++='\n';
    return dst;
}
inline ll modularProduct(ll x,ll y) {
    ll q=(ll)(double(x)*double(y)*(1.0/MOD));
    ll r=ll(U(x)*U(y)-U(q)*MOD);
    r+=(r>>63)&MOD;
    if(r>=MOD)r-=MOD;
    return r;
}
char *scalarEmit(const int *f,int n,ll price,char *dst) {
    for(int i=0;i<n;++i)dst=printCode(dst,modularProduct(price,ll(f[i])*f[i]%MOD));
    return dst;
}
#if defined(__x86_64__)
__attribute__((target("avx2")))
char *vectorEmit(const int *f,int n,ll price,char *dst) {
    const auto M=_mm256_set1_epi64x(MOD),ML=_mm256_set1_epi64x(uint32_t(MOD));
    const auto one=_mm256_set1_epi64x(MOD-1),zero=_mm256_setzero_si256();
    const auto Price=_mm256_set1_epi64x(price),PH=_mm256_srli_epi64(Price,32);
    const auto B=_mm256_set1_pd(4503599627370496.0);
    const auto Bm=_mm256_castpd_si256(B);
    const auto inv=_mm256_set1_pd(1.0/MOD),pd=_mm256_set1_pd(price);
    const auto ip=_mm256_mul_pd(pd,inv);
    const auto one52=_mm256_set1_epi64x((1ULL<<52)-1);
    int i=0;
    for(;i+4<=n;i+=4) {
        auto ft=_mm_loadu_si128(reinterpret_cast<const __m128i*>(f+i));
        auto fu=_mm256_cvtepi32_epi64(ft);
        auto fd=_mm256_cvtepi32_pd(ft);
        auto q=_mm256_cvtepi32_epi64(_mm256_cvttpd_epi32(_mm256_mul_pd(_mm256_mul_pd(fd,fd),inv)));
        auto mx=_mm256_add_epi64(_mm256_mul_epu32(q,ML),_mm256_slli_epi64(q,33));
        auto r=_mm256_sub_epi64(_mm256_mul_epu32(fu,fu),mx);
        r=_mm256_add_epi64(r,_mm256_and_si256(_mm256_cmpgt_epi64(zero,r),M));
        r=_mm256_sub_epi64(r,_mm256_and_si256(_mm256_cmpgt_epi64(r,one),M));
        auto rd=_mm256_sub_pd(_mm256_castsi256_pd(_mm256_or_si256(r,Bm)),B);
        auto q2=_mm256_and_si256(_mm256_castpd_si256(_mm256_add_pd(_mm256_mul_pd(rd,ip),B)),one52);
        auto prod=_mm256_add_epi64(
            _mm256_mul_epu32(r,Price),
            _mm256_slli_epi64(_mm256_add_epi64(_mm256_mul_epu32(r,PH),
                                              _mm256_mul_epu32(_mm256_srli_epi64(r,32),Price)),32));
        auto mlow=_mm256_add_epi64(_mm256_mul_epu32(q2,ML),
                                  _mm256_slli_epi64(_mm256_mul_epu32(_mm256_srli_epi64(q2,32),ML),32));
        auto residue=_mm256_sub_epi64(prod,_mm256_add_epi64(mlow,_mm256_slli_epi64(q2,33)));
        residue=_mm256_add_epi64(residue,_mm256_and_si256(_mm256_cmpgt_epi64(zero,residue),M));
        residue=_mm256_sub_epi64(residue,_mm256_and_si256(_mm256_cmpgt_epi64(residue,one),M));
        alignas(32) U r4[4];
        _mm256_store_si256(reinterpret_cast<__m256i*>(r4),residue);
        for(U x:r4)dst=printCode(dst,x);
    }
    return scalarEmit(f+i,n-i,price,dst);
}
__attribute__((target("avx512f,avx512dq")))
char *wideEmit(const int *f,int n,ll price,char *dst) {
    auto m=_mm512_set1_epi64(MOD),u=_mm512_set1_epi64(MOD-1),z=_mm512_setzero_si512();
    auto p=_mm512_set1_epi64(price);
    auto inv=_mm512_set1_pd(1.0/MOD),ip=_mm512_set1_pd(double(price)/MOD);
    int i=0;
    for(;i+8<=n;i+=8) {
        auto ft=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(f+i));
        auto fu=_mm512_cvtepi32_epi64(ft),sq=_mm512_mullo_epi64(fu,fu);
        auto fd=_mm512_cvtepi32_pd(ft);
        auto q=_mm512_cvttpd_epi64(_mm512_mul_pd(_mm512_mul_pd(fd,fd),inv));
        auto r=_mm512_sub_epi64(sq,_mm512_mullo_epi64(q,m));
        r=_mm512_mask_add_epi64(r,_mm512_cmplt_epi64_mask(r,z),r,m);
        r=_mm512_mask_sub_epi64(r,_mm512_cmpgt_epi64_mask(r,u),r,m);
        auto q2=_mm512_cvttpd_epi64(_mm512_mul_pd(_mm512_cvtepi64_pd(r),ip));
        r=_mm512_sub_epi64(_mm512_mullo_epi64(r,p),_mm512_mullo_epi64(q2,m));
        r=_mm512_mask_add_epi64(r,_mm512_cmplt_epi64_mask(r,z),r,m);
        r=_mm512_mask_sub_epi64(r,_mm512_cmpgt_epi64_mask(r,u),r,m);
        alignas(64) U r8[8];
        _mm512_store_si512(r8,r);
        for(U x:r8)dst=printCode(dst,x);
    }
    return scalarEmit(f+i,n-i,price,dst);
}

__attribute__((target("avx2")))
char *progressionEmit(const int *f,int n,ll price,int step,char *dst) {
    if(n<8)return vectorEmit(f,n,price,dst);
    ll q=4LL*step;
    alignas(32) ll r0[4],dr0[4];
    for(int i=0;i<4;++i) {
        r0[i]=modularProduct(price,ll(f[i])*f[i]%MOD);
        dr0[i]=modularProduct(price,(q*(q+2LL*f[i]))%MOD);
    }
    const auto M=_mm256_set1_epi64x(MOD),lim=_mm256_set1_epi64x(MOD-1);
    const auto dd=_mm256_set1_epi64x(modularProduct(price,2*q*q%MOD));
    auto r=_mm256_load_si256(reinterpret_cast<const __m256i*>(r0));
    auto d=_mm256_load_si256(reinterpret_cast<const __m256i*>(dr0));
    int i=0;
    for(;i+4<=n;i+=4) {
        alignas(32) U r4[4];
        _mm256_store_si256(reinterpret_cast<__m256i*>(r4),r);
        for(U x:r4)dst=printCode(dst,x);
        r=_mm256_add_epi64(r,d);
        r=_mm256_sub_epi64(r,_mm256_and_si256(_mm256_cmpgt_epi64(r,lim),M));
        d=_mm256_add_epi64(d,dd);
        d=_mm256_sub_epi64(d,_mm256_and_si256(_mm256_cmpgt_epi64(d,lim),M));
    }
    return scalarEmit(f+i,n-i,price,dst);
}

#endif
int fvals[MAXQ];

void writeOutput(char *end) {
    for(char *p=output;p<end;) {
        ssize_t z=write(1,p,end-p);
        if(z<0 && errno==EINTR)continue;
        if(z<=0)break;
        p+=z;
    }
}

P operator+(P a,P b){return {a.first+b.first,a.second+b.second};}
P operator-(P a,P b){return {a.first-b.first,a.second-b.second};}
P operator-(P a){return {-a.first,-a.second};}
inline ll cross(P a,P b){return ll(a.first)*b.second-ll(a.second)*b.first;}
inline ll dot(P a,P b){return ll(a.first)*b.first+ll(a.second)*b.second;}
inline bool half(P a){return a.second<0 || (a.second==0 && a.first<0);}
inline bool angle(P a,P b){
    bool x=half(a),y=half(b);
    return x!=y ? x<y : cross(a,b)>0;
}
inline bool lowerPoint(P a,P b) {
    return pair{a.second,a.first}<pair{b.second,b.first};
}
vector<P> hull(const vector<P>&a) {
    vector<P> p;
    for(P v:a){
        while(p.size()>=2 && cross(p.back()-p[p.size()-2],v-p.back())<=0)p.pop_back();
        p.push_back(v);
    }
    int z=p.size();
    for(int i=int(a.size())-2;i>=0;--i){
        P v=a[i];
        while(int(p.size())>z && cross(p.back()-p[p.size()-2],v-p.back())<=0)p.pop_back();
        p.push_back(v);
    }
    if(p.size()>1)p.pop_back();
    rotate(p.begin(),min_element(p.begin(),p.end(),lowerPoint),p.end());
    return p;
}
vector<P> edges(const vector<P>&p) {
    vector<P> e;
    if(p.size()>1) {
        e.reserve(p.size());
        for(int j=1;j<int(p.size());++j)e.push_back(p[j]-p[j-1]);
        e.push_back(p[0]-p.back());
    }
    return e;
}

alignas(64) U used[(COL+63)/64];
short lowY[COL],highY[COL];
inline void insertPoint(int x,int y) {
    int t=x+X, i=t>>6;
    U bit=1ULL<<(t&63);
    if(!(used[i]&bit)) {
        used[i]|=bit;
        lowY[t]=highY[t]=y;
    } else {
        lowY[t]=min<int>(lowY[t],y);
        highY[t]=max<int>(highY[t],y);
    }
}
vector<P> columns(int reserve) {
    vector<P> sorted;
    sorted.reserve(reserve);
    for(int i=0;i<(COL+63)/64;++i)for(U bits=used[i];bits;bits&=bits-1) {
        int t=64*i+__builtin_ctzll(bits);
        sorted.emplace_back(t-X,lowY[t]);
        if(lowY[t]!=highY[t])sorted.emplace_back(t-X,highY[t]);
    }
    return sorted;
}
vector<P> readHull(int k) {
    fill_n(used,(COL+63)/64,0);
    insertPoint(0,0);
    int sample=min(k,clamp(k/20,128,768));
    for(int i=0;i<sample;++i) {
        int x=coord(),y=coord();
        insertPoint(x,y);
    }
    if(sample==k)return hull(columns(2*sample+2));
    constexpr int Shift=7,Delta=1<<Shift,G=(COL+Delta-1)/Delta+1;
    int lo[G],hi[G];
    fill_n(lo,G,X+1);fill_n(hi,G,-X-1);
    auto p=hull(columns(2*sample+2));
    if(p.size()>=3) {
        for(int i=0;i<int(p.size());++i) {
            P a=p[i],b=p[(i+1)%p.size()];
            if(a.first==b.first)continue;
            bool lower=a.first<b.first;
            if(!lower)swap(a,b);
            int l=(a.first+X+Delta-1)>>Shift, r=(b.first+X)>>Shift;
            int width=b.first-a.first;
            for(int j=l;j<=r;++j) {
                int val=a.second*width+(b.second-a.second)*((j<<Shift)-X-a.first);
                if(lower)lo[j]=(val>=0?val+width-1:val)/width;
                else hi[j]=(val>=0?val:val-width+1)/width;
            }
        }
    }
    int inside[G][2];
    for(int j=0;j<G-1;++j) {
        int l=max(lo[j],lo[j+1]),r=min(hi[j],hi[j+1]);
        inside[j][0]=l<=r?l:X+1;
        inside[j][1]=max(0,r-l);
    }
    for(int i=sample;i<k;++i) {
        int x=coord(),y=coord();
        int t=(x+X)>>Shift;
        if(unsigned(y-inside[t][0])>unsigned(inside[t][1]))insertPoint(x,y);
    }
    return hull(columns(2*sample+2));
}

inline ll need(ll x,ll grow) {
    if(x<=0)return 0;
    if(grow<=0)return INF;
    return (x+grow-1)/grow;
}
ll slowContact(P d,const vector<P>&p,const vector<P>&q,P a) {
    if(p.empty() && q.empty())return d==P{0,0}?0:INF;
    int i=0,j=0;
    P e0=p.empty()?q[0]:p[0];
    bool line=true;
    ll lo=dot(e0,a),hi=lo, f=0;
    while(i<int(p.size()) || j<int(q.size())) {
        P e;
        if(i==int(p.size()))e=q[j++];
        else if(j==int(q.size()))e=p[i++];
        else if(angle(p[i],q[j]))e=p[i++];
        else if(angle(q[j],p[i]))e=q[j++];
        else e=p[i++]+q[j++];
        f=max(f,need(-cross(e,d),-cross(e,a)));
        if(f==INF)return f;
        line=line && cross(e0,e)==0;
        a=a+e;
        ll z=dot(e0,a);lo=min(lo,z);hi=max(hi,z);
    }
    if(line) {
        ll z=dot(e0,d);
        f=max({f,need(z,hi),need(-z,-lo)});
    }
    return f;
}
constexpr int ABINS=256;
using Shape=tuple<vector<P>,vector<P>,vector<unsigned char>,array<unsigned short,ABINS+1>,int>;
auto &vertices(auto &s){return get<0>(s);}
auto &directions(auto &s){return get<1>(s);}
auto &codes(auto &s){return get<2>(s);}
auto &offsets(auto &s){return get<3>(s);}
int &typeOfAngles(Shape &s){return get<4>(s);}
int typeOfAngles(const Shape &s){return get<4>(s);}
vector<vector<P>> anglePatterns;
unordered_map<U,vector<int>> patternIndex;

inline int angleBin(P d) {
    ll x=d.first,y=d.second;
    ll sum=abs(x)+abs(y);
    if(y>=0) {
        if(x>=0)return y*64/sum;
        return 64+(-x)*64/sum;
    }
    if(x<=0)return 128+(-y)*64/sum;
    return 192+x*64/sum;
}
void makeShape(Shape &s,vector<P> p) {
    vertices(s)=move(p);
    directions(s)=edges(vertices(s));
    auto &c=codes(s);
    c.reserve(directions(s).size());
    for(P d:directions(s))c.push_back(angleBin(d));
    size_t i=0;
    for(int b=0;b<=ABINS;++b) {
        while(i<c.size() && c[i]<b)++i;
        offsets(s)[b]=i;
    }
    if(c.size()>=48) {
        U hash=c.size();
        for(unsigned char b:c)hash=hash*0x85ebca6b27d4eb2fULL+b;
        auto &possible=patternIndex[hash];
        for(int j:possible) {
            const auto &prior=anglePatterns[j],&now=directions(s);
            if(prior.size()!=now.size())continue;
            bool same=true;
            for(size_t k=0;k<now.size();++k)
                if(half(prior[k])!=half(now[k]) || cross(prior[k],now[k])!=0) {same=false;break;}
            if(same) {typeOfAngles(s)=j+1;return;}
        }
        typeOfAngles(s)=anglePatterns.size()+1;
        possible.push_back(anglePatterns.size());
        anglePatterns.push_back(directions(s));
    } else typeOfAngles(s)=0;

}
inline int angleLower(const Shape &s,P e,int bin) {
    const auto &v=directions(s);
    const auto &r=offsets(s);
    return lower_bound(v.begin()+r[bin],v.begin()+r[bin+1],e,angle)-v.begin();
}
inline P before(const Shape &a,const Shape &b,int i){
    int j=angleLower(b,directions(a)[i],codes(a)[i]);
    if(j==int(directions(b).size()))j=0;
    return vertices(a)[i]+vertices(b)[j];
}
int crossing(P d,int bin,const Shape &a,const Shape &b) {
    const auto &e=directions(a);
    int h=e.size();
    if(!h)return -1;
    int start=angleLower(a,d,bin);
    if(start<h && codes(a)[start]==bin && !angle(d,e[start]))++start;
    int end=angleLower(a,-d,(bin+128)&255);
    if(start==h)start=0;
    if(end==h)end=0;
    int width=end-start;
    if(width<0)width+=h;
    int l=-1,r=width;
    while(r-l>1) {
        int m=(l+r)>>1;
        int j=start+m;
        if(j>=h)j-=h;
        if(cross(d,before(a,b,j))<=0)l=m;
        else r=m;
    }
    if(l<0)return -1;
    int j=start+l;
    return j>=h ? j-h : j;
}

ll linearRay(P d,const Shape &a,const Shape &b) {
    const auto &p=directions(a), &q=directions(b);
    P v=vertices(a)[0]+vertices(b)[0];
    ll height=cross(d,v);
    int i=0,j=0;
    while(i<int(p.size()) || j<int(q.size())) {
        P e;
        if(i==int(p.size()))e=q[j++];
        else if(j==int(q.size()))e=p[i++];
        else if(angle(p[i],q[j]))e=p[i++];
        else if(angle(q[j],p[i]))e=q[j++];
        else e=p[i++]+q[j++];
        ll dy=cross(d,e);
        if(dy>0 && height<=0 && height+dy>=0)return need(dy,cross(v,e));
        v=v+e;
        height+=dy;
    }
    return INF;
}

ll matchingAngles(P d,int bin,const Shape &a,const Shape &b) {
    const auto &e=directions(a);
    const auto &p=vertices(a), &q=vertices(b);
    int h=e.size(),start=angleLower(a,d,bin);
    if(start<h && codes(a)[start]==bin && !angle(d,e[start]))++start;
    int end=angleLower(a,-d,(bin+128)&255);
    if(start==h)start=0;
    if(end==h)end=0;
    int width=end-start;
    if(width<0)width+=h;
    int l=-1,r=width;
    while(r-l>1) {
        int m=(l+r)>>1;
        int j=start+m;if(j>=h)j-=h;
        if(cross(d,p[j]+q[j])<=0)l=m;
        else r=m;
    }
    if(l<0)return INF;
    int j=start+l;if(j>=h)j-=h;
    return need(cross(d,e[j]),cross(p[j]+q[j],e[j]));
}

ll fastContact(P d,const Shape &a,const Shape &b) {
    if(d==P{0,0})return 0;
    if(directions(a).size()<=2 && directions(b).size()<=2)
        return slowContact(d,directions(a),directions(b),vertices(a)[0]+vertices(b)[0]);
#ifndef FORCE_RAY
    if(directions(a).size()+directions(b).size()<110)return linearRay(d,a,b);
#endif
    int bin=angleBin(d);
    if(typeOfAngles(a) && typeOfAngles(a)==typeOfAngles(b))return matchingAngles(d,bin,a,b);
    int i=crossing(d,bin,a,b),j=crossing(d,bin,b,a);
    if(i<0 && j<0)return INF;
    if(i<0)return need(cross(d,directions(b)[j]),cross(before(b,a,j),directions(b)[j]));
    if(j<0)return need(cross(d,directions(a)[i]),cross(before(a,b,i),directions(a)[i]));
    P x=directions(a)[i],y=directions(b)[j];
    bool xwrap=angle(x,d),ywrap=angle(y,d);
    if(xwrap!=ywrap ? ywrap : angle(x,y))
        return need(cross(d,y),cross(before(b,a,j),y));
    return need(cross(d,x),cross(before(a,b,i),x));
}

Shape minkowski(const Shape &a,const Shape &b) {
    const auto &p=directions(a),&q=directions(b);
    vector<P> v;
    P current=vertices(a)[0]+vertices(b)[0];
    int i=0,j=0;
    while(i<int(p.size()) || j<int(q.size())) {
        v.push_back(current);
        P e;
        if(i==int(p.size()))e=q[j++];
        else if(j==int(q.size()))e=p[i++];
        else if(angle(p[i],q[j]))e=p[i++];
        else if(angle(q[j],p[i]))e=q[j++];
        else e=p[i++]+q[j++];
        current=current+e;
    }
    if(v.empty())v.push_back(current);
    Shape s;
    makeShape(s,move(v));
    return s;
}
ll cachedContact(P d,const Shape &a,P shift) {
    if(d==P{0,0})return 0;
    const auto &e=directions(a);
    const auto &p=vertices(a);
    int h=e.size(),bin=angleBin(d);
    int start=angleLower(a,d,bin);
    if(start<h && codes(a)[start]==bin && !angle(d,e[start]))++start;
    int end=angleLower(a,-d,(bin+128)&255);
    if(start==h)start=0;
    if(end==h)end=0;
    int width=end-start;
    if(width<0)width+=h;
    int l=-1,r=width;
    while(r-l>1) {
        int m=(l+r)>>1;
        int j=start+m;if(j>=h)j-=h;
        if(cross(d,p[j]+shift)<=0)l=m;
        else r=m;
    }
    if(l<0)return INF;
    int j=start+l;if(j>=h)j-=h;
    return need(cross(d,e[j]),cross(p[j]+shift,e[j]));
}

constexpr int MAXV=202,QW=4;
ll cap[MAXV][MAXV];
U live[MAXV][QW],byLevel[MAXV][QW],reach[QW];
int dist[MAXV],cur[MAXV],S,T,V;
inline bool marked(const U bits[QW],int x){return (bits[x>>6]>>(x&63))&1;}
inline void mark(U bits[QW],int x){bits[x>>6]|=1ULL<<(x&63);}
inline void arc(int x,int y,ll c) {
    cap[x][y]=c;
    if(c)mark(live[x],y);
}
bool level() {
    int q[MAXV],a=0,b=1;
    q[0]=S;dist[S]=0;
    fill_n(reach,QW,0);
    memset(byLevel,0,V*QW*sizeof(U));
    mark(reach,S);mark(byLevel[0],S);
    while(a<b) {
        int x=q[a++],d=dist[x]+1;
        auto adj=live[x];
        for(int word=0;word<QW;++word) {
            U fresh=adj[word]&~reach[word];
            if(!fresh)continue;
            reach[word]|=fresh;
            byLevel[d][word]|=fresh;
            while(fresh) {
                int y=word*64+__builtin_ctzll(fresh);
                dist[y]=d;
                q[b++]=y;
                fresh&=fresh-1;
            }
        }
    }
    return marked(reach,T);
}
ll push(int x,ll f) {
    if(x==T)return f;
    if(dist[x]>=dist[T])return 0;
    for(int y=cur[x];y<V;) {
        int b=y>>6;
        U bits=live[x][b]&byLevel[dist[x]+1][b]&(~0ULL<<(y&63));
        if(!bits){y=(b+1)<<6;continue;}
        y=(b<<6)+__builtin_ctzll(bits);
        ll z=push(y,min(f,cap[x][y]));
        if(z){
            if(!(cap[x][y]-=z))live[x][b]&=~(1ULL<<(y&63));
            if(!cap[y][x])mark(live[y],x);
            cap[y][x]+=z;
            cur[x]=y;
            return z;
        }
        ++y;
    }
    cur[x]=V;
    return 0;
}
using Event=array<ll,3>;
vector<pair<int,ll>> cutSweep(vector<Event> &events,int m,ll all) {
    sort(events.begin(),events.end());
    vector<pair<int,ll>> cuts;
    ll total=0;
    int pos=0;
    level();
    for(size_t a=0,b;a<events.size();a=b) {
        ll t=events[a][0];
        pos=lower_bound(fvals+pos,fvals+m,t)-fvals;
        if(pos==m)break;
        int now=fvals[pos];
        int q[MAXV],r=0;
        for(b=a;b<events.size() && events[b][0]<=now;++b) {
            auto [_,x,y]=events[b];
            arc(x,y,INF);
            if(marked(reach,x) && !marked(reach,y))mark(reach,y),q[r++]=y;
        }
        for(int j=0;j<r && !marked(reach,T);++j) {
            int x=q[j];
            for(int w=0;w<QW;++w) {
                U fresh=live[x][w]&~reach[w];
                reach[w]|=fresh;
                while(fresh) {
                    q[r++]=(w<<6)+__builtin_ctzll(fresh);
                    fresh&=fresh-1;
                }
            }
        }
        if(!marked(reach,T))continue;
        while(level()) {
            fill_n(cur,V,0);
            while(ll f=push(S,INF))total+=f;
        }
        cuts.emplace_back(now,total%MOD);
        if(total==all)break;
    }
    return cuts;
}

int main() {
    loadInput();
    int h=number(),n=number();
    S=n*2;T=S+1;V=T+1;
    ll all=0;
    vector<Shape> pp(n),nn(n);
    vector<P> origin(n);
    vector<Event> events;
    for(int i=0;i<n;++i) {
        int k=number(),c=number();
        int ox=number(),oy=number();origin[i]={ox,oy};
        makeShape(pp[i],readHull(k));
        auto p=vertices(pp[i]);
        ll area=0;int yl=0,yh=0;
        for(int j=0;j<int(p.size());++j) {
            area+=cross(p[j],p[(j+1)%p.size()]);
            yl=min(yl,p[j].second);yh=max(yh,p[j].second);
        }
        ll cost=area*(c/2);all+=cost;
        arc(i,i+n,cost);
        events.push_back({need(h-oy,yh),S,i});
        events.push_back({need(h+oy,-yl),i+n,T});
        for(P &q:p)q=-q;
        rotate(p.begin(),min_element(p.begin(),p.end(),lowerPoint),p.end());
        makeShape(nn[i],move(p));
    }
    int m=number();
    char *dst=output;
    int start=m;
    vector<pair<int,ll>> cuts;
    if(all) {
        readFactors(fvals,m);
        int f=fvals[m-1];
        vector<int> type(n),reps,freq;
        vector<U> keys;
        for(int i=0;i<n;++i) {
            U key=directions(pp[i]).size();
            for(auto [x,y]:directions(pp[i]))key=key*0x9e3779b97f4a7c15ULL+(x+40000)*80001ULL+y+40000;
            int k=0;
            while(k<int(keys.size()) && (keys[k]!=key || directions(pp[reps[k]])!=directions(pp[i])))++k;
            if(k==int(keys.size()))keys.push_back(key),reps.push_back(i),freq.push_back(0);
            type[i]=k;++freq[k];
        }
        int types=reps.size();
        vector<int> cacheAt(types*types,-1);
        vector<Shape> cached;
        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j) {
            int a=type[i],b=type[j],u=i,v=j;
            if(a>b)swap(a,b),swap(u,v);
            int ra=reps[a],rb=reps[b],encoded=a*types+b;
            int times=(a==b ? freq[a]*(freq[a]-1)/2 : freq[a]*freq[b]);
            ll t;
            if(times>=4 && directions(pp[u]).size()+directions(pp[v]).size()>=96 &&
               (directions(pp[u]).size()>2 || directions(pp[v]).size()>2)) {
                if(cacheAt[encoded]<0) {
                    cacheAt[encoded]=cached.size();
                    cached.push_back(minkowski(pp[ra],nn[rb]));
                }
                P shift=(vertices(pp[u])[0]-vertices(pp[ra])[0])-(vertices(pp[v])[0]-vertices(pp[rb])[0]);
                t=cachedContact(origin[v]-origin[u],cached[cacheAt[encoded]],shift);
            } else t=fastContact(origin[v]-origin[u],pp[u],nn[v]);
            if(t<=f)events.push_back({t,i+n,j}),events.push_back({t,j+n,i});
        }
        cuts=cutSweep(events,m,all);
        if(!cuts.empty())start=lower_bound(fvals,fvals+m,cuts[0].first)-fvals;
    }
    for(int j=0;j<start;) {
        int take=min(start-j,OUT/2);
        for(int i=0;i<take;++i)*dst++='0',*dst++='\n';
        j+=take;
        if(j<start)writeOutput(dst),dst=output;
    }
    if(start<m) {
        initText();
        auto emit=scalarEmit;
#if defined(__x86_64__) && !defined(NO_AVX)
        bool avx2=__builtin_cpu_supports("avx2");
        if(avx2)emit=vectorEmit;
#ifndef NO_AVX512
        if(__builtin_cpu_supports("avx512f") && __builtin_cpu_supports("avx512dq"))emit=wideEmit;
#endif
#endif
        size_t bucket=0,run=0;
        while(start<m) {
            if(dst-output>OUT-96)writeOutput(dst),dst=output;
            int fit=(OUT-(dst-output))/12;
            while(bucket+1<cuts.size() && cuts[bucket+1].first<=fvals[start])++bucket;
            int end=m;
            if(bucket+1<cuts.size())end=lower_bound(fvals+start+1,fvals+m,cuts[bucket+1].first)-fvals;
            end=min(end,start+fit);
#if defined(__x86_64__) && !defined(NO_AVX)
            while(run<runs.size() && runs[run][1]<=start)++run;
            if(avx2 && run<runs.size()) {
                auto [l,r,q]=runs[run];
                if(start>=l) {
                    end=min(end,r);
                    dst=progressionEmit(fvals+start,end-start,cuts[bucket].second,q,dst);
                } else {
                    end=min(end,l);
                    dst=emit(fvals+start,end-start,cuts[bucket].second,dst);
                }
            } else
#endif
                dst=emit(fvals+start,end-start,cuts[bucket].second,dst);
            start=end;
        }
    }
    writeOutput(dst);
    return 0;
}
