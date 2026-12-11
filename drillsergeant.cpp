#include <bits/stdc++.h>
#include <unistd.h>
#include <sys/mman.h>
#if defined(__x86_64__)
#include <immintrin.h>
#endif
using namespace std;
using U=uint64_t;
using I=uint32_t;
constexpr int Q=300000,M=100000,N=2*M+Q+4,C=1<<20;
constexpr int Mask=(1<<19)-1;
const unsigned char *in,*endIn;
unsigned char *memoryInput;
alignas(64) char output[1<<20];
uint32_t four[10000],lead[10000];
unsigned char lens[10000];
I answers[Q];

void beginInput() {
    off_t l=lseek(0,0,SEEK_CUR);
    if(l>=0) {
        off_t h=lseek(0,0,SEEK_END);
        lseek(0,l,SEEK_SET);
        if(h>l) {
            void *p=mmap(nullptr,h,PROT_READ,MAP_PRIVATE,0,0);
            if(p!=MAP_FAILED) {
                in=static_cast<const unsigned char*>(p)+l;
                endIn=static_cast<const unsigned char*>(p)+h;
                return;
            }
        }
    }
    size_t off=0,cap=1<<23;
    memoryInput=static_cast<unsigned char*>(malloc(cap));
    for(;;) {
        if(off==cap)cap*=2,memoryInput=static_cast<unsigned char*>(realloc(memoryInput,cap));
        ssize_t z=read(0,memoryInput+off,cap-off);
        if(z<0 && errno==EINTR)continue;
        if(z<=0)break;
        off+=z;
    }
    in=memoryInput;endIn=memoryInput+off;
}
inline I decimal(U x) {
    x&=0x0f0f0f0f0f0f0f0fULL;
    x=(10*x+(x>>8))&0x00ff00ff00ff00ffULL;
    x=(100*x+(x>>16))&0x0000ffff0000ffffULL;
    return uint32_t(10000*x+(x>>32));
}
inline U word(const unsigned char *p) {
    U x;
    memcpy(&x,p,8);
    if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);
    return x;
}
inline I number() {
    const unsigned char *p=in;
    while(p<endIn && *p<=32)++p;
#if defined(__x86_64__)
    if(endIn-p>=16) {
        auto z=_mm_loadu_si128(reinterpret_cast<const __m128i*>(p));
        unsigned m=_mm_movemask_epi8(_mm_cmplt_epi8(z,_mm_set1_epi8('0')));
        if(m) {
            int n=__builtin_ctz(m);
            if(n>=1 && n<=10) {
                in=p+n+1;
                if(n<=8)return decimal(word(p)<<((8-n)*8));
                I hi=*p-'0';
                if(n==10)hi=10*hi+p[1]-'0';
                return 100000000*hi+decimal(word(p+n-8));
            }
        }
    }
#endif
    I x=0;
    while(p<endIn && *p>32)x=10*x+*p++-'0';
    in=p+(p<endIn);
    return x;
}
inline I command() {
    if(endIn-in>=2 && (in[0]=='1'||in[0]=='2') && in[1]==' ') {
        I d=in[0]-'1';
        in+=2;
        return d;
    }
    return number()-1;
}

inline I query(I &d) {
#if defined(__x86_64__)
    const unsigned char*p=in;
    if(endIn-p>=18 && (p[0]=='1'||p[0]=='2') && p[1]==' ') {
        const unsigned char*z=p+2;
        auto w=_mm_loadu_si128(reinterpret_cast<const __m128i*>(z));
        unsigned m=_mm_movemask_epi8(_mm_cmplt_epi8(w,_mm_set1_epi8('0')));
        if(m) {
            unsigned n=__builtin_ctz(m);
            if(n>=1 && n<=10) {
                d=p[0]-'1';in=z+n+1;
                if(n<=8)return decimal(word(z)<<((8-n)*8));
                I hi=*z-'0';
                if(n==10)hi=10*hi+z[1]-'0';
                return 100000000*hi+decimal(word(z+n-8));
            }
        }
    }
#endif
    d=command();return number();
}

void flush(char *e) {
    for(char *p=output;p<e;) {
        ssize_t z=write(1,p,e-p);
        if(z<0 && errno==EINTR)continue;
        if(z<=0)break;
        p+=z;
    }
}
void display(int q) {
    for(int i=0;i<10000;++i) {
        char d[4]={char('0'+i/1000),char('0'+i/100%10),char('0'+i/10%10),char('0'+i%10)};
        memcpy(four+i,d,4);
        int k=i>=1000?0:i>=100?1:i>=10?2:3;
        memcpy(lead+i,d+k,4-k);lens[i]=4-k;
    }
    char *p=output;
    for(int i=0;i<q;++i) {
        if(p-output>int(sizeof output)-16)flush(p),p=output;
        I x=answers[i],a=x/10000;
        if(a>=10000) {
            I b=x/100000000, w[2]={four[a-10000*b],four[x-10000*a]};
            *p++=char('0'+b);
            memcpy(p,w,8);p+=8;
        } else if(a) {
            memcpy(p,lead+a,4);p+=lens[a];
            memcpy(p,four+(x-10000*a),4);p+=4;
        } else {
            memcpy(p,lead+x,4);p+=lens[x];
        }
        *p++='\n';
    }
    flush(p);
}

I ax[M],ay[M],raw[Q],ops[Q],mapDense[C],slot[N],degree[N];
bool incident[N], inert[N];
int counts[N];
int m,q,pairs,k;

int baseOnly() {
    int a=0;
    for(int i=0;i<q;++i) {
        a+=(ops[i]&1)?-3:3;
        answers[i]=a;
    }
    display(q);
    return 0;
}
I singleA,singleB;
int soleEdge() {
    int a=0,between=0,l=0,r=0;
    for(int i=0;i<q;++i) {
        I p=raw[i];int delta=(ops[i]&1)?-1:1;
        a+=3*delta;
        if(p==singleA)l+=delta;
        else if(p==singleB)r+=delta;
        else if(singleA<p && p<singleB)between+=delta;
        answers[i]=a+349*(l && r && !between);
    }
    display(q);
    return 0;
}

void prepDense(I origin,I span) {
    for(int i=0;i<q;++i)mapDense[raw[i]-origin]=1;
    for(int j=0;j<m;++j) {
        I a=ax[j]-origin,b=ay[j]-origin;
        if(a<span && b<span && mapDense[a] && mapDense[b]) {
            ax[pairs]=a;ay[pairs++]=b;
            mapDense[a]=mapDense[b]=2;
        }
    }
    bool gap=false;
    for(I i=0;i<span;++i)if(mapDense[i]) {
        if(mapDense[i]==2)++k,gap=false;
        else if(!gap)inert[++k]=gap=true;
        mapDense[i]=k;
    }
    for(int i=0;i<q;++i) {
        I v=mapDense[raw[i]-origin];
        ops[i]|=(v<<2)|(inert[v]<<1);
    }
    for(int i=0;i<pairs;++i)ax[i]=mapDense[ax[i]],ay[i]=mapDense[ay[i]];
}
constexpr int LOW=13, SETS=1<<(30-LOW), TOTAL=Q+2*M;
I groupEnd[SETS+1], names[TOTAL+8],localTmp[TOTAL];

inline void smallSort(I *a,int n) {
    for(int i=1;i<n;++i) {
        I z=a[i];int j=i;
        for(;j && a[j-1]>z;--j)a[j]=a[j-1];
        a[j]=z;
    }
}
void longSort(I *a,int n) {
    if(n<100){sort(a,a+n);return;}
    I hist0[128]={},hist1[64]={};
    for(int i=0;i<n;++i){++hist0[(a[i]>>19)&127];++hist1[a[i]>>26];}
    for(I i=0,s=0;i<128;++i){I z=hist0[i];hist0[i]=s;s+=z;}
    for(I i=0,s=0;i<64;++i){I z=hist1[i];hist1[i]=s;s+=z;}
    for(int i=0;i<n;++i)localTmp[hist0[(a[i]>>19)&127]++]=a[i];
    for(int i=0;i<n;++i)a[hist1[localTmp[i]>>26]++]=localTmp[i];
}
#if defined(__x86_64__)
__attribute__((target("avx2")))
void avxGroups() {
    auto idx=_mm256_set_epi32(7,6,5,4,3,2,1,0),one=_mm256_set1_epi32(-1);
    int l=0;
    for(int g=0;g<SETS;++g) {
        int e=groupEnd[g],n=e-l;
        I *a=names+l;
        if(n==2) {
            I x=a[0],y=a[1];a[0]=min(x,y);a[1]=max(x,y);
        } else if(n==3) {
            I x=a[0],y=a[1],z=a[2],lo=min(x,y),hi=max(x,y);
            a[0]=min(lo,z);a[1]=min(hi,max(lo,z));a[2]=max(hi,z);
        } else if(n>=4 && n<=8) {
            auto ok=_mm256_cmpgt_epi32(_mm256_set1_epi32(n),idx);
            auto x=_mm256_or_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a)),
                                    _mm256_andnot_si256(ok,one));
            auto y=_mm256_shuffle_epi32(x,0xb1);
            x=_mm256_blend_epi32(_mm256_min_epu32(x,y),_mm256_max_epu32(x,y),0x66);
            y=_mm256_shuffle_epi32(x,0x4e);
            x=_mm256_blend_epi32(_mm256_min_epu32(x,y),_mm256_max_epu32(x,y),0x3c);
            y=_mm256_shuffle_epi32(x,0xb1);
            x=_mm256_blend_epi32(_mm256_min_epu32(x,y),_mm256_max_epu32(x,y),0x5a);
            y=_mm256_permute2x128_si256(x,x,0x01);
            x=_mm256_blend_epi32(_mm256_min_epu32(x,y),_mm256_max_epu32(x,y),0xf0);
            y=_mm256_shuffle_epi32(x,0x4e);
            x=_mm256_blend_epi32(_mm256_min_epu32(x,y),_mm256_max_epu32(x,y),0xcc);
            y=_mm256_shuffle_epi32(x,0xb1);
            x=_mm256_blend_epi32(_mm256_min_epu32(x,y),_mm256_max_epu32(x,y),0xaa);
            _mm256_maskstore_epi32(reinterpret_cast<int*>(a),ok,x);
        } else if(n>8)longSort(a,n);
        l=e;
    }
}
#endif
inline void record(I t,I x) {
    names[groupEnd[x>>LOW]++]=(x<<19)|t;
}
I qend[SETS],qbucket[Q],ep[2*M];
inline bool seenLabel(I x) {
    I g=x>>LOW;
    int a=g?qend[g-1]:0,b=qend[g];
    I lo=x&((1<<LOW)-1);
    if(b-a<=8) {
        for(int j=a;j<b;++j)if((qbucket[j]>>19)==lo)return true;
        return false;
    }
    auto p=lower_bound(qbucket+a,qbucket+b,lo<<19);
    return p!=qbucket+b && (*p>>19)==lo;
}
int prepSparse() {
    for(int i=0;i<q;++i)++qend[raw[i]>>LOW];
    for(int i=0,s=0;i<SETS;++i){I z=qend[i];qend[i]=s;s+=z;}
    for(int i=0;i<q;++i)qbucket[qend[raw[i]>>LOW]++]=(raw[i]<<19)|i;
    for(int g=0,l=0;g<SETS;++g) {
        int e=qend[g];
        if(e-l>8)longSort(qbucket+l,e-l);
        l=e;
    }
    for(int i=0;i<m;++i)if(seenLabel(ax[i]) && seenLabel(ay[i])) {
        I a=ax[i],b=ay[i];
        ax[pairs]=a;ay[pairs++]=b;
        ++groupEnd[a>>LOW];++groupEnd[b>>LOW];
    }
    if(!pairs)return 0;
    if(pairs==1){singleA=ax[0];singleB=ay[0];return 1;}

    for(int i=0,s=0;i<SETS;++i){I z=groupEnd[i];groupEnd[i]=s;s+=z;}
    for(int i=0;i<pairs;++i)record(2*i,ax[i]),record(2*i+1,ay[i]);
#if defined(__x86_64__) && !defined(NO_AVX)
    if(__builtin_cpu_supports("avx2"))avxGroups();
    else
#endif
    for(int g=0,l=0;g<SETS;++g) {
        int e=groupEnd[g],n=e-l;
        if(n>8)longSort(names+l,n);else smallSort(names+l,n);
        l=e;
    }
    int eh=0,qh=0,distinct=0;
    for(int g=0;g<SETS;++g) {
        int start=distinct;
        for(I old=8192;eh<int(groupEnd[g]);++eh) {
            I x=names[eh],d=x>>19,which=x&Mask;
            if(d!=old)old=d,ep[distinct++]=d;
            if(which&1)ay[which>>1]=2*distinct;
            else ax[which>>1]=2*distinct;
        }
        int end=distinct;
        for(;qh<int(qend[g]);++qh) {
            I a=qbucket[qh],d=a>>19,t=a&Mask;
            int idx=start;
            if(end-start<=8)while(idx<end && ep[idx]<d)++idx;
            else idx=lower_bound(ep+start,ep+end,d)-ep;
            if(idx<end && ep[idx]==d)ops[t]|=(2*(idx+1))<<2;
            else ops[t]|=((2*idx+1)<<2)|2;
        }
    }
    k=2*distinct+1;
    return 2;
}

U nearBits[N];
I offset[N+1],adjFar[M],at[N],bigBase[N];
vector<U> heavy;
int heavyWords;
void adjacency() {
    for(int i=0;i<pairs;++i) {
        I x=ax[i],y=ay[i];
        if(y-x<=64)nearBits[x]|=1ULL<<(y-x-1);
        else ++degree[x];
    }
    heavyWords=(k+65)>>6;
    int h=0;
    for(int i=0;i<=k+1;++i) {
        if(degree[i]>=512)bigBase[i]=1+h++*heavyWords;
        at[i]=offset[i];
        offset[i+1]=offset[i]+(bigBase[i]?0:degree[i]);
    }
    heavy.resize(h*heavyWords);
    for(int i=0;i<pairs;++i) {
        I x=ax[i],y=ay[i];
        if(y-x<=64)continue;
        if(bigBase[x])heavy[bigBase[x]-1+(y>>6)]|=1ULL<<(y&63);
        else adjFar[at[x]++]=y;
    }
    for(int i=0;i<=k+1;++i)
        if(!bigBase[i] && degree[i]>8)sort(adjFar+offset[i],adjFar+offset[i+1]);
}
inline int hates(I x,I y) {
    I d=y-x;
    if(d<=64)return (nearBits[x]>>(d-1))&1;
    unsigned deg=degree[x];
    if(!deg)return 0;
    if(deg>=512)return (heavy[bigBase[x]-1+(y>>6)]>>(y&63))&1;
    const I *b=adjFar+offset[x];
    if(deg>8)return binary_search(b,b+deg,y);
    for(I i=0;i<deg;++i)if(b[i]==y)return 1;
    return 0;
}

constexpr int Leaf=(N+63)/64,Middle=(Leaf+63)/64,Top=(Middle+63)/64;
U w0[Leaf],w1[Middle],w2[Top],w3;
inline int hi(U x){return 63-__builtin_clzll(x);}
inline void put(int i,bool a) {
    int j=i>>6,h=j>>6,g=h>>6;
    U bit=1ULL<<(i&63),v=w0[j],w=a?v|bit:v&~bit;
    w0[j]=w;
    if(bool(v)==bool(w))return;
    bit=1ULL<<(j&63);v=w1[h];w=a?v|bit:v&~bit;w1[h]=w;
    if(bool(v)==bool(w))return;
    bit=1ULL<<(h&63);v=w2[g];w=a?v|bit:v&~bit;w2[g]=w;
    if(bool(v)==bool(w))return;
    if(a)w3|=1ULL<<g;else w3&=~(1ULL<<g);
}
inline U upto(int i){return ~0ULL>>(63-(i&63));}
inline int predecessor(int i) {
    int j=i>>6;
    U v=w0[j]&upto(i);
    if(v)return 64*j+hi(v);
    --j;int h=j>>6;
    v=w1[h]&upto(j);
    if(!v) {
        --h;int g=h>>6;
        v=w2[g]&upto(h);
        if(!v)g=hi(w3&((1ULL<<g)-1)),v=w2[g];
        h=64*g+hi(v);v=w1[h];
    }
    j=64*h+hi(v);return 64*j+hi(w0[j]);
}
U linkAt[N];
inline I leftLink(U x){return I(x);}
inline I rightLink(U x){return x>>32;}
inline void setLeft(I a,I b,int f,U old) {
    linkAt[a]=(old&0xffffffff00000000ULL)|((b<<1)|f);
}
inline void setRight(I a,I b,int f,U old) {
    linkAt[a]=(old&0xffffffffULL)|(U((b<<1)|f)<<32);
}
inline int delta(int p,int s,int old,int a,int b) {
    return 349*(a+b-old)+2881*(p*(a-old)+s*(b-old)+a*b);
}
inline void removeLink(I x,int &ans) {
    U u=linkAt[x];
    I t=leftLink(u),v=rightLink(u),a=t>>1,b=v>>1;
    U la=linkAt[a],lb=linkAt[b];
    int e=hates(a,b);
    ans-=delta(la&1,rightLink(lb)&1,e,t&1,v&1);
    setRight(a,b,e,la);setLeft(b,a,e,lb);
}
inline void apply(I op,int &ans) {
    I x=op>>2;
    if(op&1) {
        ans-=3;
        if(!(op&2) || --counts[x]==0) {
            removeLink(x,ans);
            put(x,false);
        }
    } else {
        ans+=3;
        if(!(op&2) || counts[x]++==0) {
            I a=predecessor(x-1);
            U la=linkAt[a];
            I t=rightLink(la),b=t>>1;
            U lb=linkAt[b];
            int f=hates(a,x),g=hates(x,b);
            ans+=delta(la&1,rightLink(lb)&1,t&1,f,g);
            setRight(a,x,f,la);setLeft(b,x,g,lb);
            linkAt[x]=U((b<<1)|g)<<32|((a<<1)|f);
            put(x,true);
        }
    }
}
void solveForward() {
    int ans=0;
    put(0,true);
    setRight(0,k+1,0,0);
    for(int i=0;i<q;) {
        I op=ops[i++];
        apply(op,ans);
        answers[i-1]=ans;
        if((op&2) && i<q && ops[i]==(op^1)) {
            int afterFirst=ans;
            apply(op^1,ans);
            answers[i++]=ans;
            while(i+1<q && ops[i]==op && ops[i+1]==(op^1)) {
                answers[i++]=afterFirst;answers[i++]=ans;
            }
        }
    }
}

void solveReverse() {
    int ans=3*q,prev=0;
    for(int i=0;i<=k;++i) {
        int f=nearBits[i]&1;
        setRight(i,i+1,f,linkAt[i]);setLeft(i+1,i,f,0);
        ans+=349*f+2881*(prev&f);prev=f;
    }
    for(int i=0;i<q;++i)if(ops[i]&2)++counts[ops[i]>>2];
    for(int i=q-1;i>=0;--i) {
        answers[i]=ans;
        ans-=3;I x=ops[i]>>2;
        if((ops[i]&2) && --counts[x])continue;
        removeLink(x,ans);
    }
}

I firstAt[N];
constexpr int BS=6, MB=(N>>BS)+2;
int stableAt[N], mins[14][MB];
int eventHead[Q],eventNext[2*M];
I eventLeft[2*M],eventRight[2*M];
signed char eventSign[2*M];
int leftCount[N],rightCount[N],nEvents;
inline void wireEvent(int t,I a,I b,int sign) {
    eventLeft[nEvents]=a;eventRight[nEvents]=b;eventSign[nEvents]=sign;
    eventNext[nEvents]=eventHead[t];eventHead[t]=nEvents++;
}
void solveInsertOnly() {
    // At initialization, one slot may represent several permanently inert
    // cats, so the slot becomes occupied at the first one's arrival.
    fill_n(firstAt,k+2,q);
    for(int t=0;t<q;++t) {
        I x=ops[t]>>2;
        if(firstAt[x]==I(q))firstAt[x]=t;
    }
    int rows=(k>>BS)+1;
    fill_n(mins[0],rows,q);
    for(int x=1;x<=k;++x)mins[0][x>>BS]=min(mins[0][x>>BS],int(firstAt[x]));
    for(int p=1;(1<<p)<=rows;++p)
        for(int i=0;i+(1<<p)<=rows;++i)mins[p][i]=min(mins[p-1][i],mins[p-1][i+(1<<(p-1))]);
    fill_n(eventHead,q,-1);
    for(int i=0;i<pairs;++i) {
        I a=ax[i],b=ay[i];
        int start=max(firstAt[a],firstAt[b]),stop=q;
        int left=a+1,right=b,l=(left+((1<<BS)-1))>>BS,r=right>>BS;
        if(l<r) {
            int p=31-__builtin_clz(unsigned(r-l));
            stop=min(mins[p][l],mins[p][r-(1<<p)]);
            if(stop<=start)continue;
            for(int j=left,end=l<<BS;j<end && stop>start;++j)stop=min(stop,int(firstAt[j]));
            left=r<<BS;
        }
        for(int j=left;j<right && stop>start;++j)stop=min(stop,int(firstAt[j]));
        if(stop<=start)continue;
        wireEvent(start,a,b,1);
        if(stop<q)wireEvent(stop,a,b,-1);
    }
    int score=0;
    for(int t=0;t<q;++t) {
        for(int e=eventHead[t];e>=0;e=eventNext[e]) {
            int d=eventSign[e];
            I a=eventLeft[e],b=eventRight[e];
            score+=d*(349+2881*(leftCount[a]+rightCount[b]));
            rightCount[a]+=d;leftCount[b]+=d;
        }
        answers[t]=score+3*(t+1);
    }
}

I lowLabel=1000000001,highLabel=0,hasRemoval=0;
inline void addQuery(int i,I x,I d) {
    raw[i]=x;ops[i]=d;
    lowLabel=min(lowLabel,x);highLabel=max(highLabel,x);
    hasRemoval|=d;
}
#if defined(__x86_64__)
__attribute__((target("avx2")))
void readEdgesFast() {
    auto threshold=_mm256_set1_epi8('0');
    constexpr unsigned required=511|(511u<<10);
    for(int i=0;i<m;++i) {
        const unsigned char*p=in;
        if(endIn-p>=32 && p[9]==' ' && p[19]<=32) {
            auto b=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(p));
            unsigned m0=_mm256_movemask_epi8(_mm256_cmpgt_epi8(threshold,b));
            if(!(m0&required)) {
                ax[i]=100000000*I(p[0]-'0')+decimal(word(p+1));
                ay[i]=100000000*I(p[10]-'0')+decimal(word(p+11));
                in=p+20;continue;
            }
        }
        ax[i]=number();ay[i]=number();
    }
}
__attribute__((target("avx2")))
void readQueriesFast() {
    auto threshold=_mm256_set1_epi8('0');
    constexpr unsigned required=(511u<<2)|(511u<<14);
    for(int i=0;i<q;) {
        const unsigned char *p=in;
        if(i+1<q && endIn-p>=32 && p[1]==' ' && p[13]==' ' &&
           p[11]<=32 && p[23]<=32 && unsigned(p[0]-'1')<=1 && unsigned(p[12]-'1')<=1) {
            auto v=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(p));
            unsigned m0=_mm256_movemask_epi8(_mm256_cmpgt_epi8(threshold,v));
            if(!(m0&required)) {
                I x=100000000*I(p[2]-'0')+decimal(word(p+3));
                I y=100000000*I(p[14]-'0')+decimal(word(p+15));
                addQuery(i,x,p[0]-'1');addQuery(i+1,y,p[12]-'1');
                i+=2;in=p+24;continue;
            }
        }
        I d,x=query(d);addQuery(i++,x,d);
    }
}
#endif

void pruneLong() {
    int far=0,samples=min(256,pairs);
    for(int i=0;i<samples;++i)far+=ay[i]-ax[i]>=256;
    if(far*2<samples || pairs<2000)return;
    for(int t=0;t<q;++t) {
        I op=ops[t],x=op>>2;
        if(op&2)continue;
        if(!firstAt[x])firstAt[x]=t+1;
        stableAt[x]=(op&1)?0:t+1;
    }
    int z=(k>>BS)+1;
    fill_n(mins[0],z,q+1);
    for(int x=1;x<=k;++x)if(stableAt[x])mins[0][x>>BS]=min(mins[0][x>>BS],stableAt[x]);
    for(int p=1;(1<<p)<=z;++p)
        for(int i=0;i+(1<<p)<=z;++i)mins[p][i]=min(mins[p-1][i],mins[p-1][i+(1<<(p-1))]);
    int kept=0;
    for(int i=0;i<pairs;++i) {
        I x=ax[i],y=ay[i];
        int l=(x>>BS)+1,r=y>>BS;
        if(l<r) {
            int p=31-__builtin_clz(unsigned(r-l));
            int t=min(mins[p][l],mins[p][r-(1<<p)]);
            if(t<int(max(firstAt[x],firstAt[y])))continue;
        }
        ax[kept]=x;ay[kept++]=y;
    }
    if(kept*2<pairs) {
        int count=0;
        bool gap=false;
        for(int i=0;i<kept;++i)incident[ax[i]]=incident[ay[i]]=true;
        for(int i=1;i<=k;++i) {
            if(incident[i])++count,gap=false;
            else if(!gap)++count,gap=true;
            slot[i]=count;
            inert[count]=gap;
        }
        for(int t=0;t<q;++t) {
            I x=slot[ops[t]>>2];
            ops[t]=(x<<2)|(inert[x]<<1)|(ops[t]&1);
        }
        for(int i=0;i<kept;++i)ax[i]=slot[ax[i]],ay[i]=slot[ay[i]];
        k=count;
    }
    pairs=kept;
}

int main() {
    beginInput();number();m=number();
#if defined(__x86_64__) && !defined(NO_AVX)
    bool avx=__builtin_cpu_supports("avx2");
    if(avx)readEdgesFast();else
#endif
    for(int i=0;i<m;++i)ax[i]=number(),ay[i]=number();
    q=number();
#if defined(__x86_64__) && !defined(NO_AVX)
    if(avx)readQueriesFast();else
#endif
    for(int i=0;i<q;++i) {
        I d,p=query(d);addQuery(i,p,d);
    }
    bool dense=highLabel-lowLabel<C;
    if(dense)prepDense(lowLabel,highLabel-lowLabel+1);
    else {
        int cert=prepSparse();
        if(cert==0)return baseOnly();
        if(cert==1)return soleEdge();
    }
    if(!pairs)return baseOnly();
    if(!hasRemoval) {
        int near=0;
        if(dense)for(int i=0;i<pairs;++i)near+=(ay[i]-ax[i]<=2);
        if(near>=18000){adjacency();solveReverse();}
        else solveInsertOnly();
    } else {
        if(!dense)pruneLong();
        if(!pairs)return baseOnly();
        adjacency();
        solveForward();
    }
    display(q);
}
