#include <bits/stdc++.h>
#include <unistd.h>
#include <sys/mman.h>
#if defined(__x86_64__)
#include <immintrin.h>
#endif
using namespace std;
using U=uint64_t;
using I=uint32_t;
constexpr int N=200005,W=(N+63)/64;
const unsigned char *in,*endIn;
unsigned char *memoryInput;
alignas(64) char text[N][48];
alignas(64) char output[1<<20];
uint32_t table4[10000],lead4[10000];
unsigned char leadLen[10000];
I seq[N],scratch[N],rankp[N],at[N],activate[N],swapPrefix[N],swapVertex[N];
int hist[N];
I materialized[N],rowMax[N],digits[3][4096];
U fatigue[N],sortedQ[N],shiftQ[N];
U answers[N],leaves[W+8];
int n,q;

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
    size_t off=0,cap=1<<24;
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
inline U decimal(U x) {
    x&=0x0f0f0f0f0f0f0f0fULL;
    x=(10*x+(x>>8))&0x00ff00ff00ff00ffULL;
    x=(100*x+(x>>16))&0x0000ffff0000ffffULL;
    return uint32_t(10000*x+(x>>32));
}
inline U little(const void *p) {
    U x;memcpy(&x,p,8);
    if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);
    return x;
}
inline U bigword(const void *p) {
    U x;memcpy(&x,p,8);
    if constexpr(endian::native==endian::little)x=__builtin_bswap64(x);
    return x;
}
inline U number() {
    const unsigned char*p=in;
    while(p<endIn && *p<=32)++p;
#if defined(__x86_64__)
    if(endIn-p>=16) {
        auto z=_mm_loadu_si128(reinterpret_cast<const __m128i*>(p));
        unsigned m=_mm_movemask_epi8(_mm_cmplt_epi8(z,_mm_set1_epi8('0')));
        if(m) {
            int k=__builtin_ctz(m);
            if(k>=1 && k<=13) {
                in=p+k+1;
                if(k<=8)return decimal(little(p)<<((8-k)*8));
                U a=0;
                for(int i=0;i<k-8;++i)a=10*a+p[i]-'0';
                return 100000000*a+decimal(little(p+k-8));
            }
        }
    }
#endif
    U x=0;
    while(p<endIn && *p>32)x=10*x+*p++-'0';
    in=p+(p<endIn);
    return x;
}
void flush(char *e) {
    for(char *p=output;p<e;) {
        ssize_t z=write(1,p,e-p);
        if(z<0 && errno==EINTR)continue;
        if(z<=0)break;
        p+=z;
    }
}
void display() {
    for(int i=0;i<10000;++i) {
        char d[4]={char('0'+i/1000),char('0'+i/100%10),char('0'+i/10%10),char('0'+i%10)};
        memcpy(table4+i,d,4);
        int k=i>=1000?0:i>=100?1:i>=10?2:3;
        memcpy(lead4+i,d+k,4-k);leadLen[i]=4-k;
    }
    char *p=output;
    for(int i=0;i<q;++i) {
        if(p-output>int(sizeof output)-16)flush(p),p=output;
        U x=answers[i],a=x/10000;
        if(!x) {memcpy(p,"IMPOSSIBLE\n",11);p+=11;continue;}
        if(a>=10000) {
            I b=x/100000000,w[2]={table4[a-10000*b],table4[x-10000*a]};
            memcpy(p,lead4+b,4);p+=leadLen[b];
            memcpy(p,w,8);p+=8;
        } else if(a) {
            memcpy(p,lead4+a,4);p+=leadLen[a];
            memcpy(p,table4+(x-10000*a),4);p+=4;
        } else {
            memcpy(p,lead4+x,4);p+=leadLen[x];
        }
        *p++='\n';
    }
    flush(p);
}

const unsigned char *view[N];
unsigned char lens[N];
bool ready=false;
void saveView(int i) {
    const unsigned char*p=in,*e=p;
    while(e<endIn && *e!='\n')++e;
    lens[i]=e-p-(e>p && e[-1]=='\r');
    view[i]=p;in=e+(e<endIn);
}
#if defined(__x86_64__)
__attribute__((target("avx2")))
void readViews() {
    auto lf=_mm256_set1_epi8('\n');
    for(int i=0;i<n;++i) {
        const unsigned char*p=in;
        if(endIn-p<36){saveView(i);continue;}
        auto t=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(p));
        unsigned m=_mm256_movemask_epi8(_mm256_cmpeq_epi8(t,lf));
        int k;
        if(m)k=__builtin_ctz(m);
        else{for(k=32;p[k]!='\n';++k){}}
        lens[i]=k-(p[k-1]=='\r');
        view[i]=p;in=p+k+1;
    }
}
__attribute__((target("avx2")))
void normalizeAll() {
    auto lower=_mm256_set1_epi8(32);
    for(int i=0;i<n;++i) {
        const unsigned char*p=view[i];
        int len=lens[i];
        if(endIn-p>=32) {
            auto t=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(p));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(text[i]),_mm256_or_si256(t,lower));
            for(int j=32;j<len;++j)text[i][j]=p[j]|32;
        } else for(int j=0;j<len;++j)text[i][j]=p[j]|32;
        text[i][len]=0;
    }
    ready=true;
}
#endif
inline U rawHead(const unsigned char *p,int len) {
    U x=0;
    if(len>=8)x=little(p);
    else if(len>0)memcpy(&x,p,len);
    x|=0x2020202020202020ULL;
    if(len<8) {
        if(!len)return 0;
        x&=(1ULL<<(8*len))-1;
    }
    return __builtin_bswap64(x);
}
inline bool rawSmaller(I x,I y,int d) {
    int a=lens[x],b=lens[y],len=min(a,b);
    for(int i=d;i<len;i+=8) {
        U p=rawHead(view[x]+i,a-i),q0=rawHead(view[y]+i,b-i);
        if(p!=q0)return p<q0;
    }
    return a<b;
}
inline bool smaller(I x,I y,int d) {
    if(!ready)return rawSmaller(x,y,d);
    U a=bigword(text[x]+d),b=bigword(text[y]+d);
    return a!=b?a<b:strcmp(text[x]+d,text[y]+d)<0;
}
int viewLCP(I x,I y,int maxLen) {
    int len=min({maxLen,int(lens[x]),int(lens[y])}),d=0;
    for(;d+8<=len;d+=8) {
        U diff=(little(view[x]+d)^little(view[y]+d))&0xdfdfdfdfdfdfdfdfULL;
        if(diff)return d+(__builtin_ctzll(diff)>>3);
    }
    while(d<len && (view[x][d]|32)==(view[y][d]|32))++d;
    return d;
}
inline int code(unsigned char x){return x?(x&31)+1:0;}

constexpr int PIVOT=36*28, BIGBUCKET=2*PIVOT+1;
uint16_t keyScratch[N];
unsigned char bitReverse[256];
void rankLists(I *s,I *t,int len,int d);


#if defined(__x86_64__)
__attribute__((target("popcnt")))
void blockRanks(I *s,I *t,int len,int distinct,const int compact[],int offsets[]) {
    int cursor[64],population[64]={};
    for(int i=0;i<distinct;++i)cursor[i]=offsets[i];
    for(int l=0;l<len;l+=64) {
        U bucket[64]={};
        int end=min(len,l+64);
        for(int j=l;j<end;++j)bucket[compact[keyScratch[s[j]]]]|=1ULL<<(j-l);
        U earlier=0;
        int prefix=0;
        for(int c=0;c<distinct;++c) {
            U bits=bucket[c];
            while(bits) {
                int i=__builtin_ctzll(bits);
                I v=s[l+i];
                rankp[v]+=prefix+__builtin_popcountll(earlier&((1ULL<<i)-1));
                t[cursor[c]++]=v;bits&=bits-1;
            }
            earlier|=bucket[c];
            prefix+=population[c];
            population[c]+=__builtin_popcountll(bucket[c]);
        }
    }
    for(int i=0;i<distinct;++i)offsets[i]=cursor[i];
}
bool pcRank;
bool tryChunk(I *s,I *t,int len,int distinct,int bound,const int counts[],
              const int compact[],int off[]) {
    if(!pcRank || distinct<5 || distinct>64 || len<256)return false;
    int positions[64];
    for(int j=0;j<bound;++j)if(counts[j])positions[compact[j]]=off[j];
    blockRanks(s,t,len,distinct,compact,positions);
    for(int j=0;j<bound;++j)if(counts[j])off[j]=positions[compact[j]];
    return true;
}
#else
bool tryChunk(I*,I*,int,int,int,const int*,const int*,int*) {return false;}
#endif
void rankedPartition(I *s,I *t,int len,int bound,int depth,int mode) {
    int count[BIGBUCKET]={},off[BIGBUCKET],compact[BIGBUCKET],fen[4096]={};
    for(int j=0;j<len;++j)++count[keyScratch[s[j]]];
    int distinct=0,total=0;
    for(int j=0;j<bound;++j) {
        off[j]=total;total+=count[j];
        if(count[j])compact[j]=distinct++;
    }
    int size=1;
    while(size<=distinct)size*=2;
    for(int j=0;j<len;++j) {
        I v=s[j];int key=keyScratch[v],k=compact[key],z=0;
        for(int p=k;p;p&=p-1)z+=fen[p];
        for(int p=k+1;p<size;p+=p&-p)++fen[p];
        rankp[v]+=z;t[off[key]++]=v;
    }
    for(int j=0;j<bound;++j)if(count[j]>1) {
        int d=depth,p=off[j]-count[j];
        if(mode==1)d=j<PIVOT?j/28+1:36-(j-PIVOT-1)/28;
        rankLists(t+p,s+p,count[j],d);
    }
}
int commonFrom(I x,I y,int d) {
    for(int i=d&-8;i<=32;i+=8) {
        U v=little(text[x]+i)^little(text[y]+i);
        if(v)return i+(__builtin_ctzll(v)>>3);
    }
    return 40;
}
void pivotRank(I *s,I *t,int len,int d) {
    int pivot=s[0],best=-1,cap=min(len,15);
    for(int i=0;i<cap;++i) {
        int quality=0;
        for(int j=0;j<cap;++j)if(i!=j)quality+=commonFrom(s[i],s[j],d);
        if(quality>best)best=quality,pivot=s[i];
    }
    for(int j=0;j<len;++j) {
        I v=s[j];
        if(v==I(pivot)){keyScratch[v]=PIVOT;continue;}
        int lcp=commonFrom(v,pivot,d),c=code(text[v][lcp]),c0=code(text[pivot][lcp]);
        keyScratch[v]=c<c0 ? lcp*28+c : PIVOT+1+(35-lcp)*28+c;
    }
    rankedPartition(s,t,len,BIGBUCKET,0,1);
}
#if defined(__x86_64__)
__attribute__((target("sse2")))
bool binaryJump(I *s,I *t,int len,int d,int lo,int hi) {
    int width=min(8,35-d);
    auto a0=_mm_set1_epi8(lo==1?' ':lo+'a'-2),a1=_mm_set1_epi8(hi==1?' ':hi+'a'-2);
    // lo==0 corresponds to the unique proper-prefix title. Do not jump then.
    if(lo==0)return false;
    for(int i=0;i<len;++i) {
        I v=s[i];
        auto x=_mm_loadu_si128(reinterpret_cast<const __m128i*>(text[v]+d));
        auto h=_mm_cmpeq_epi8(x,a1);
        unsigned ok=_mm_movemask_epi8(_mm_or_si128(h,_mm_cmpeq_epi8(x,a0)));
        unsigned fail=(~ok)&((1U<<width)-1);
        if(fail) {
            width=__builtin_ctz(fail);
            if(width<3)return false;
        }
        keyScratch[v]=bitReverse[_mm_movemask_epi8(h)&255];
    }
    for(int i=0;i<len;++i)keyScratch[s[i]]>>=8-width;
    rankedPartition(s,t,len,1<<width,d+width,0);
    return true;
}
#endif

#if defined(__x86_64__)
bool packFast,rawWide;
U radixKeys[N], radixTemp[N];
__attribute__((target("bmi2"),always_inline))
inline I firstSix(I i,int d) {
    int len=lens[i]-d;
    U orig=0;
    if(len>=8 || endIn-view[i]-d>=8)orig=little(view[i]+d);
    else if(len>0)memcpy(&orig,view[i]+d,len);
    U t=(orig&0x1f1f1f1f1f1f1f1fULL)+0x0101010101010101ULL;
    I v=_pext_u64(__builtin_bswap64(t),0x1f1f1f1f1f1f0000ULL);
    if(len<6)v &= (~0U<<(5*(6-len)));
    return v;
}
__attribute__((target("bmi2,popcnt")))
void packedFinish(const I *s,int len,int d) {
    I subHist[4][1024]={};
    U first=radixKeys[0],vary=0;
    for(int i=0;i<len;++i) {
        U x=radixKeys[i]>>18;
        vary|=radixKeys[i]^first;
        ++subHist[0][x&1023];++subHist[1][x>>10&1023];
        ++subHist[2][x>>20&1023];++subHist[3][x>>30];
    }
    U *keys=radixKeys,*tmp=radixTemp;
    for(int pass=0;pass<4;++pass) {
        int shift=18+10*pass;
        if(!((vary>>shift)&1023))continue;
        auto off=subHist[pass];
        for(I i=0,sum=0;i<1024;++i){I w=off[i];off[i]=sum;sum+=w;}
        for(int i=0;i<len;++i) {
            U x=keys[i];
            tmp[off[(x>>shift)&1023]++]=x;
        }
        swap(keys,tmp);
    }
    const int mask=(1<<18)-1;
    for(int l=0,r;l<len;l=r) {
        r=l+1;
        while(r<len && keys[l]>>18==keys[r]>>18)++r;
        if(r>l+1)sort(keys+l,keys+r,[s,d](U x,U y){
            return smaller(s[x&((1<<18)-1)],s[y&((1<<18)-1)],d);
        });
    }
    U seen[W]={};
    int bit[W+1]={};
    int words=(len+63)>>6;
    for(int i=0;i<len;++i) {
        int x=keys[i]&mask,j=x>>6;
        U one=1ULL<<(x&63);
        int less=__builtin_popcountll(seen[j]&(one-1));
        seen[j]|=one;
        for(int w=j;w;w&=w-1)less+=bit[w];
        for(int w=j+1;w<=words;w+=w&-w)++bit[w];
        rankp[s[x]]+=less;
    }
}
__attribute__((target("bmi2,popcnt")))
bool packedRank(const I *s,int len,int d) {
    if(d>34)return false;
    I sample[128];
    for(int i=0;i<128;++i)sample[i]=firstSix(s[i],d);
    sort(sample,sample+128);
    if(unique(sample,sample+128)-sample<124)return false;
    for(int i=0;i<len;++i)radixKeys[i]=(U(firstSix(s[i],d))<<18)|i;
    packedFinish(s,len,d);
    return true;
}
__attribute__((target("bmi2,popcnt,sse2")))
bool binaryPack(const I *s,int len,int d,int lo,int hi) {
    if(!rawWide || lo==0 || d>22)return false;
    auto c=[&](int v){return _mm_set1_epi8(v==1?' ':v+'a'-2);};
    auto a0=c(lo),a1=c(hi);
    int width=d<=16?min(24,35-d):min(16,35-d);
    for(int i=0;i<len;++i) {
        const unsigned char*p=view[s[i]]+d;
        auto lower=_mm_set1_epi8(32);
        auto x=_mm_or_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p)),lower);
        auto h=_mm_cmpeq_epi8(x,a1);
        I ok=_mm_movemask_epi8(_mm_or_si128(h,_mm_cmpeq_epi8(x,a0)));
        I km=_mm_movemask_epi8(h);
        if(width>16) {
            auto y=_mm_or_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p+16)),lower);
            auto z=_mm_cmpeq_epi8(y,a1);
            ok|=I(_mm_movemask_epi8(_mm_or_si128(z,_mm_cmpeq_epi8(y,a0))))<<16;
            km|=I(_mm_movemask_epi8(z))<<16;
        }
        I fail=(~ok)&((1U<<width)-1);
        if(fail) {
            width=__builtin_ctz(fail);
            if(width<12)return false;
        }
        radixKeys[i]=(I(bitReverse[km&255])<<24)|(I(bitReverse[km>>8&255])<<16)|
                     (I(bitReverse[km>>16&255])<<8);
    }
    for(int i=0;i<len;++i)radixKeys[i]=((radixKeys[i]>>(32-width))<<18)|i;
    packedFinish(s,len,d+width);
    return true;
}
__attribute__((target("bmi2,popcnt,sse2")))
bool runPack(const I *s,int len,int d,int dominant) {
    if(!rawWide || dominant<=1 || d>22)return false;
    unsigned char c=dominant+'a'-2;
    int sample=0;
    for(int i=0;i<24;++i) {
        int j=d;
        while(j<lens[s[i]] && (view[s[i]][j]|32)==c)++j;
        sample+=j-d;
    }
    if(sample<24*5)return false;
    auto match=_mm_set1_epi8(c);
    for(int i=0;i<len;++i) {
        const unsigned char*p=view[s[i]];
        int j=d;
        if(j<=16) {
            auto word=_mm_or_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p+j)),_mm_set1_epi8(32));
            unsigned m=I(_mm_movemask_epi8(_mm_cmpeq_epi8(word,match)));
            if(m==65535)j+=16;
            else j+=__builtin_ctz(~m);
        }
        while(j<lens[s[i]] && (p[j]|32)==c)++j;
        int tier=(j==lens[s[i]] || (p[j]|32)<c)?j-d:36+35-j+d;
        U key=(U(tier)<<30)|firstSix(s[i],j);
        radixKeys[i]=(key<<18)|i;
    }
    packedFinish(s,len,d);
    return true;
}

#endif
void rankLists(I *s,I *t,int len,int d) {
    if(len<=1)return;
    if(len<=20) {
        I local[20];
        for(int i=0;i<len;++i) {
            I v=s[i];
            int l=0,h=i;
            while(l<h) {
                int m=(l+h)>>1;
                if(smaller(local[m],v,d))l=m+1;
                else h=m;
            }
            rankp[v]+=l;
            memmove(local+l+1,local+l,(i-l)*sizeof(I));
            local[l]=v;
        }
        return;
    }
    // Before the first distinguishing byte every pair stays in this bucket.
    while(d<=31) {
        U ref=little(text[s[0]]+d),z=little(text[s[1]]+d)^ref;
        if((z&255)==0)for(int i=2;i<len;++i) {
            z|=little(text[s[i]]+d)^ref;
            if(z&255)break;
        }
        if(z){d+=__builtin_ctzll(z)>>3;break;}
        d+=8;
    }
#if defined(__x86_64__)
    if(packFast && len>=2600 && packedRank(s,len,d))return;
#endif
    int counts[28]={},offset[28],prev[32]={},total=0;
    for(int i=0;i<len;++i) {
        I v=s[i];
        ++counts[keyScratch[v]=code(text[v][d])];
    }
    int distinct=0,compact[28]={},first=-1,last=-1,peak=0,dominant=0;
    for(int j=0;j<28;++j){
        offset[j]=total;total+=counts[j];
        if(counts[j]) {
            if(first<0)first=j;
            last=j;compact[j]=distinct++;
            if(counts[j]>peak)peak=counts[j],dominant=j;
        }
    }
    if(len>=1800 && 5*peak>=4*len && d<=29) {
#if defined(__x86_64__)
        if(packFast && len>=5000 && runPack(s,len,d,dominant))return;
#endif
        pivotRank(s,t,len,d);
        return;
    }
#if defined(__x86_64__)
    if(len>=700 && distinct==2 && d<=30) {
        if(packFast && len>=5000 && binaryPack(s,len,d,first,last))return;
        if(binaryJump(s,t,len,d,first,last))return;
    }
#endif
    if(len>=16000 && distinct>=8 && d<35) {
        for(int i=0;i<len;++i) {
            I v=s[i];
            int x=code(text[v][d]),y=x?code(text[v][d+1]):0;
            keyScratch[v]=28*x+y;
        }
        rankedPartition(s,t,len,28*28,d+2,0);
        return;
    }
    if(distinct==2) {
        I preceding=0;
        for(int i=0;i<len;++i) {
            I v=s[i];
            int c=keyScratch[v],big=compact[c];
            rankp[v]+=big*preceding;
            preceding+=1-big;
            t[offset[c]++]=v;
        }
    } else if(distinct<=4 && len<=65535) {
        U smallPrefix=0;
        for(int i=0;i<len;++i) {
            I v=s[i];
            int c=keyScratch[v],g=compact[c]*16;
            rankp[v]+=(smallPrefix>>g)&65535;
            smallPrefix+=(0x0001000100010000ULL<<g);
            t[offset[c]++]=v;
        }
    } else if(!tryChunk(s,t,len,distinct,28,counts,compact,offset))for(int i=0;i<len;++i) {
        I v=s[i];
        int c=keyScratch[v],prefix=0;
        for(int p=c;p;p&=p-1)prefix+=prev[p];
        for(int p=c+1;p<32;p+=p&-p)++prev[p];
        rankp[v]+=prefix;
        t[offset[c]++]=v;
    }
    for(int j=1;j<28;++j)if(counts[j]>1) {
        int p=offset[j]-counts[j];
        rankLists(t+p,s+p,counts[j],d+1);
    }
}

int words,fTop,fen[W+1];
void initWordTree(int relevant) {
    words=(relevant+63)>>6;
    fTop=1<<(31-__builtin_clz(words));
}

inline void addWord(int j) {
    for(++j;j<=words;j+=j&-j)++fen[j];
}
inline int selectWord(int &k) {
    int v=0;
    for(int b=fTop;b;b>>=1)if(v+b<=words && fen[v+b]<k) {
        v+=b;k-=fen[v];
    }
    return v;
}
inline int scalarSelect(U x,int k) {
    int offset=0;
    for(int s=32;s;s>>=1) {
        U m=x&((1ULL<<s)-1);
        int c=__builtin_popcountll(m);
        if(k<=c)x=m;
        else x>>=s,k-=c,offset+=s;
    }
    return offset;
}
void rebuildScalar() {
    for(int i=1;i<=words;++i)fen[i]=__builtin_popcountll(leaves[i-1]);
    for(int i=1;i<=words;++i) {
        int j=i+(i&-i);
        if(j<=words)fen[j]+=fen[i];
    }
}

void materialize(int row) {
    int k=swapPrefix[row],offset=k;
    int w=k>>6;
    if(w<words) {
        for(U bits=leaves[w]&(~0ULL<<(k&63));bits;bits&=bits-1)
            materialized[++offset]=swapVertex[64*w+__builtin_ctzll(bits)+1];
        for(++w;w<words;++w)for(U bits=leaves[w];bits;bits&=bits-1)
            materialized[++offset]=swapVertex[64*w+__builtin_ctzll(bits)+1];
    }
}
U *sortQueries(int m) {
    U *from=sortedQ,*to=shiftQ;
    for(int pass=0;pass<3;++pass) {
        int p=18+12*pass;
        auto pos=digits[pass];
        for(I i=0,x=0;i<4096;++i){I y=pos[i];pos[i]=x;x+=y;}
        for(int i=0;i<m;++i) {
            U x=from[i];to[pos[(x>>p)&4095]++]=x;
        }
        swap(from,to);
    }
    return from;
}
void scalarSolve(const U *query,int m) {
    int first=0,p=0;
    U before=0;
    for(int i=1;i<n && p<m;++i) {
        int last=at[i],skip=swapPrefix[i];
        U after=before+last-skip;
        if(query[p]>>18<=after) {
            bool bulk=last-first>=2800;
            for(int j=first;j<last;++j) {
                I z=activate[j]-1,w=z>>6;
                leaves[w]|=1ULL<<(z&63);
                if(!bulk)addWord(w);
            }
            if(bulk)rebuildScalar();
            first=last;
            int end=p+1;
            while(end<m && query[end]>>18<=after)++end;
            int local=last-skip;
            U origin=U(i-1)*(2*n-i)/2-i;
            if(local==1)
                for(;p<end;++p)answers[query[p]&((1<<18)-1)]=origin+rowMax[i];
            else if(16*(end-p)>=local+(words-(skip>>6))) {
                materialize(i);
                for(;p<end;++p)answers[query[p]&((1<<18)-1)]=origin+materialized[(query[p]>>18)-before+skip];
            } else {
                int w=0,beg=0,lim=0;
                for(;p<end;++p) {
                    int r=(query[p]>>18)-before+skip;
                    if(r>lim) {
                        int residual=r;
                        w=selectWord(residual);
                        beg=r-residual;lim=beg+__builtin_popcountll(leaves[w]);
                    }
                    int pos=scalarSelect(leaves[w],r-beg);
                    answers[query[p]&((1<<18)-1)]=origin+swapVertex[64*w+pos+1];
                }
            }
        }
        before=after;
    }
}
#if defined(__x86_64__)
constexpr int FINE=((W+15)&-16),MID=((FINE/16+15)&-16);
alignas(32) uint16_t fCount[FINE],midCount[MID],mask16[16][16];
alignas(32) int topCount[16],mask32[16][16];
void rebuild16() {
    int fineWords=(words+15)&-16,midWords=(fineWords/16+15)&-16;
    for(int j=0;j<fineWords;j+=16) {
        int z=0;
        for(int p=j;p<j+16;++p) {
            if(p<words)z+=__builtin_popcountll(leaves[p]);
            fCount[p]=z;
        }
    }
    for(int j=0;j<midWords;j+=16) {
        int z=0;
        for(int p=j;p<j+16;++p) {
            if(16*p+15<fineWords)z+=fCount[16*p+15];
            midCount[p]=z;
        }
    }
    int z=0;
    for(int p=0;p<16;++p) {
        if(16*p+15<midWords)z+=midCount[16*p+15];
        topCount[p]=z;
    }
}
__attribute__((target("avx2,bmi2,popcnt"),always_inline))
inline void update16(int w) {
    auto x=fCount+(w&-16),y=midCount+((w>>4)&-16);
    auto a0=_mm256_load_si256(reinterpret_cast<const __m256i*>(x));
    auto a1=_mm256_load_si256(reinterpret_cast<const __m256i*>(y));
    auto m0=_mm256_load_si256(reinterpret_cast<const __m256i*>(mask16[w&15]));
    auto m1=_mm256_load_si256(reinterpret_cast<const __m256i*>(mask16[(w>>4)&15]));
    _mm256_store_si256(reinterpret_cast<__m256i*>(x),_mm256_sub_epi16(a0,m0));
    _mm256_store_si256(reinterpret_cast<__m256i*>(y),_mm256_sub_epi16(a1,m1));
    int block=w>>8;
    if(block<8) {
        auto mx=_mm256_load_si256(reinterpret_cast<const __m256i*>(mask32[block]));
        auto r0=_mm256_load_si256(reinterpret_cast<const __m256i*>(topCount));
        _mm256_store_si256(reinterpret_cast<__m256i*>(topCount),_mm256_sub_epi32(r0,mx));
    }
    auto my=_mm256_load_si256(reinterpret_cast<const __m256i*>(mask32[block]+8));
    auto r1=_mm256_load_si256(reinterpret_cast<const __m256i*>(topCount+8));
    _mm256_store_si256(reinterpret_cast<__m256i*>(topCount+8),_mm256_sub_epi32(r1,my));
}
__attribute__((target("avx2,bmi2,popcnt"),always_inline))
inline int select16(int &rank) {
    auto k0=_mm256_set1_epi32(rank);
    auto l0=_mm256_load_si256(reinterpret_cast<const __m256i*>(topCount));
    auto r0=_mm256_load_si256(reinterpret_cast<const __m256i*>(topCount+8));
    unsigned lo=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(k0,l0)));
    unsigned hi=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(k0,r0)));
    int p=__builtin_ctz(~(lo|(hi<<8)));
    if(p)rank-=topCount[p-1];
    auto first=midCount+16*p;
    auto c0=_mm256_load_si256(reinterpret_cast<const __m256i*>(first));
    auto k1=_mm256_set1_epi16(rank);
    unsigned mask=_mm256_movemask_epi8(_mm256_cmpgt_epi16(k1,c0));
    int g=__builtin_ctz(~mask)>>1;
    if(g)rank-=first[g-1];
    int i=16*(16*p+g);
    auto second=fCount+i;
    auto c1=_mm256_load_si256(reinterpret_cast<const __m256i*>(second));
    auto k2=_mm256_set1_epi16(rank);
    unsigned s=_mm256_movemask_epi8(_mm256_cmpgt_epi16(k2,c1));
    int w=__builtin_ctz(~s)>>1;
    if(w)rank-=second[w-1];
    return i+w;
}
__attribute__((target("avx2,bmi2,popcnt")))
void vectorSolve(const U *query,int m) {
    for(int i=0;i<16;++i)for(int j=0;j<16;++j) {
        mask16[i][j]=(j>=i)?65535:0;
        mask32[i][j]=(j>=i)?-1:0;
    }
    int first=0,p=0;
    U before=0;
    for(int i=1;i<n && p<m;++i) {
        int last=at[i],skip=swapPrefix[i];
        U after=before+last-skip;
        if(query[p]>>18<=after) {
            bool bulk=last-first>=2800;
            for(int j=first;j<last;++j) {
                I z=activate[j]-1,w=z>>6;
                leaves[w]|=1ULL<<(z&63);
                if(!bulk)update16(w);
            }
            if(bulk)rebuild16();
            first=last;
            int end=p+1;
            while(end<m && query[end]>>18<=after)++end;
            int local=last-skip;
            U origin=U(i-1)*(2*n-i)/2-i;
            if(local==1)
                for(;p<end;++p)answers[query[p]&((1<<18)-1)]=origin+rowMax[i];
            else if(16*(end-p)>=local+(words-(skip>>6))) {
                materialize(i);
                for(;p<end;++p)answers[query[p]&((1<<18)-1)]=origin+materialized[(query[p]>>18)-before+skip];
            } else {
                int w=0,beg=0,lim=0;
                for(;p<end;++p) {
                    U x=query[p];
                    int r=(x>>18)-before+skip;
                    if(r>lim) {
                        int residual=r;
                        w=select16(residual);
                        beg=r-residual;lim=beg+__builtin_popcountll(leaves[w]);
                    }
                    int z=__builtin_ctzll(_pdep_u64(1ULL<<(r-beg-1),leaves[w]));
                    answers[x&((1<<18)-1)]=origin+swapVertex[64*w+z+1];
                }
            }
        }
        before=after;
    }
}

#endif

bool insertionRank() {
    int declines=0;
    for(int i=1;i<min(n,64);++i)declines+=smaller(i,i-1,0);
    if(declines>4)return false;
    int progress=0;
    for(int j=0;j<n;++j) {
        int i=j;
        while(i && smaller(j,seq[i-1],0)) {
            seq[i]=seq[i-1];--i;
            if(++progress>3*n){fill_n(rankp,n,0);return false;}
        }
        seq[i]=j;
        rankp[j]=i;
    }
    return true;
}
void fewSwaps(U total) {
    for(int i=1,s=0;i<=n;++i){at[i]=s;s+=hist[i];}
    vector<U> when(total);
    for(int j=1;j<=n;++j) {
        for(int i=rankp[j-1]+1;i<j;++i)
            when[at[i]++]=U(i-1)*(2*n-i)/2+j-i;
    }
    for(int i=0;i<q;++i)if(fatigue[i]<=total)answers[i]=when[fatigue[i]-1];
}

#if defined(__x86_64__)
__attribute__((target("avx2")))
int minPrefixAVX(int common) {
    auto root=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(view[0]));
    auto keep=_mm256_set1_epi8(char(0xdf)),zero=_mm256_setzero_si256();
    for(int i=1;i<n && common;++i) {
        common=min(common,int(lens[i]));
        auto v=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(view[i]));
        auto diff=_mm256_and_si256(_mm256_xor_si256(v,root),keep);
        unsigned mismatch=~unsigned(_mm256_movemask_epi8(_mm256_cmpeq_epi8(diff,zero)));
        if(mismatch)common=min(common,__builtin_ctz(mismatch));
        else if(common>32) {
            for(int j=32;j<common;++j)if((view[i][j]|32)!=(view[0][j]|32)){common=j;break;}
        }
    }
    return common;
}
bool fastRoot() {
    if(!packFast || n<2600)return false;
    int d=viewLCP(0,1,35);
    if(d<2)d=0;
    else if(d>=8 && rawWide && __builtin_cpu_supports("avx2"))d=minPrefixAVX(d);
    else for(int i=2;i<n && d;++i)d=viewLCP(0,i,d);
    if(d>34)return false;
    if(packedRank(seq,n,d))return true;
    if(!rawWide)return false;
    int freq[28]={};
    for(int i=0;i<256;++i)++freq[d<lens[i]?code(view[i][d]):0];
    int distinct=0,lo=-1,hi=0,strong=0;
    for(int c=0;c<28;++c)if(freq[c]) {
        ++distinct;
        if(lo<0)lo=c;
        hi=c;
        if(freq[c]>freq[strong])strong=c;
    }
    if(distinct==2 && binaryPack(seq,n,d,lo,hi))return true;
    return freq[strong]>=200 && runPack(seq,n,d,strong);
}
#endif

int main() {
    beginInput();n=number();
#if defined(__x86_64__) && !defined(NO_AVX)
    pcRank=__builtin_cpu_supports("popcnt");
    packFast=pcRank && __builtin_cpu_supports("bmi2");
#endif
    // Read the second header token without consuming its newline.
    while(in<endIn && *in<=32)++in;
    const unsigned char *p=in;
    while(p<endIn && *p>32)q=10*q+*p++-'0';
    while(p<endIn && *p!='\n')++p;
    in=p+(p<endIn);
#if defined(__x86_64__) && !defined(NO_AVX)
    bool useAvx=__builtin_cpu_supports("avx2");
    if(useAvx)readViews();else
#endif
    for(int i=0;i<n;++i)saveView(i);
    bool ascending=true,descending=true;
    for(int i=1;i<n && (ascending||descending);++i) {
        bool f=smaller(i-1,i,0);ascending&=f;descending&=!f;
    }
    if(ascending){display();return 0;}
    U maxInv=U(n)*(n-1)/2;
    if(descending) {
        for(int i=0;i<q;++i) {
            U x=number();if(x<=maxInv)answers[i]=x;
        }
        display();return 0;
    }
    U minFatigue=~0ULL;
    for(int i=0;i<q;++i){
        fatigue[i]=number();
        minFatigue=min(minFatigue,fatigue[i]);
    }
    if(minFatigue>maxInv){display();return 0;}
    if(!insertionRank()) {
        for(int i=1;i<256;++i)bitReverse[i]=(bitReverse[i>>1]>>1)|((i&1)<<7);
        iota(seq,seq+n,0);
        bool done=false;
#if defined(__x86_64__) && !defined(NO_AVX)
        rawWide=endIn-view[n-1]>=48;
        done=fastRoot();
#endif
        if(!done) {
#if defined(__x86_64__) && !defined(NO_AVX)
            if(useAvx)normalizeAll();
            else
#endif
            {
                for(int i=0;i<n;++i) {
                    for(int j=0;j<lens[i];++j)text[i][j]=view[i][j]|32;
                    text[i][lens[i]]=0;
                }
                ready=true;
            }
            rankLists(seq,scratch,n,0);
        }
    }
    U inverseTotal=0;
    for(int j=0;j<n;++j)inverseTotal+=j-rankp[j];
    if(minFatigue>inverseTotal){display();return 0;}
    if(inverseTotal<=3ULL*q+n) {
        for(int j=0;j<n;++j) {
            ++hist[rankp[j]+1];--hist[j+1];
        }
        int f=0;
        for(int i=1;i<=n;++i){f+=hist[i];hist[i]=f;}
        fewSwaps(inverseTotal);display();return 0;
    }
    int relevant=0;
    for(int j=0;j<n;++j) {
        if(rankp[j]<I(j)) {
            I r=rankp[j]+1;
            ++hist[r];
            rowMax[r]=j+1;
            swapVertex[++relevant]=j+1;
        }
        swapPrefix[j+1]=relevant;
    }
    for(int i=1;i<=n;++i)rowMax[i]=max(rowMax[i],rowMax[i-1]);
    for(int i=1,s=0;i<=n;++i){at[i]=s;s+=hist[i];}
    for(int j=0;j<n;++j)if(rankp[j]<I(j))activate[at[rankp[j]+1]++]=swapPrefix[j+1];
    int total=0;
    for(int i=0;i<q;++i) {
        U x=fatigue[i];
        if(x>inverseTotal)continue;
        sortedQ[total++]=(x<<18)|i;
        for(int b=0;b<3;++b)++digits[b][(x>>(12*b))&4095];
    }
    if(total) {
        U *ordered=sortQueries(total);
        initWordTree(relevant);
#if defined(__x86_64__) && !defined(NO_AVX)
        if(useAvx && __builtin_cpu_supports("bmi2") && __builtin_cpu_supports("popcnt"))vectorSolve(ordered,total);else
#endif
        scalarSolve(ordered,total);
    }
    display();
}
