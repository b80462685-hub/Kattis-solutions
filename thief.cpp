// Exact all-capacity knapsack. A fractional upper envelope bounds omitted
// tail items; concave max-plus convolutions resolve all surviving groups.
#include <bits/stdc++.h>
#ifdef __x86_64__
#include <immintrin.h>
#endif
using namespace std;
using L=int64_t;
constexpr int K=100005;
constexpr int CH=1<<19;
alignas(64) static unsigned char ib[CH+64];
static const unsigned char *ip,*iend;
static char ob[1700020],*op=ob;
static vector<int> item[301];
alignas(64) static L d0[K+32],d1[K+32],ff[K+32],pre[2*K+20];
static L anchor[301];
static int order[301],pick[K],columns[K],scratch[2*K+32],qidx[K];
static L* F,*P;
static int n,k;
static int simd;
static inline int rd(const unsigned char*& a){
    while(*a<=32)++a;
    int x=*a++-'0';
    while(*a>32)x=10*x+*a++-'0';
    return x;
}
static inline void add(int u,int v){if(u<=k)item[u].push_back(v);}
#ifdef __x86_64__
alignas(16) static unsigned char shuf[64][16];
static void initDecode(){
    for(int a=1;a<=3;++a)for(int b=1;b<=10;++b){
        auto z=shuf[a*16+b];
        for(int i=0;i<4;++i)z[i]=i<4-a?128:i+a-4;
        for(int i=0;i<12;++i)z[i+4]=i<12-b?128:a+1+i+b-12;
    }
}
constexpr auto makeMask(){
    array<uint16_t,65536> out{};
    for(unsigned m=1;m<65536;++m){
        int l=countr_zero(m),r=countr_zero(m&(m-1)),d=r-l-1;
        if(unsigned(l-1)<=2 && unsigned(d-1)<=9)out[m]=256*(r+1)+16*l+d;
    }
    return out;
}
static constexpr auto masks=makeMask();
__attribute__((target("avx512f,avx512bw,avx512dq")))
static void decode(){
    const unsigned char* a[5];a[0]=ip;a[4]=iend;
    while(a[0]<iend && *a[0]<=32)++a[0];
    for(int i=1;i<4;++i){
        auto x=a[0]+(iend-a[0])*i/4;
        while(x<iend && (x==a[0] || x[-1]!='\n'))++x;
        a[i]=x;
    }
    const unsigned char* maxp[4]={a[1],a[2],a[3],a[4]};
    auto low=_mm512_set1_epi8('0'),m10=_mm512_set1_epi16(266),m100=_mm512_set1_epi32(65636);
    while(maxp[0]-a[0]>=16 && maxp[1]-a[1]>=16 && maxp[2]-a[2]>=16 && maxp[3]-a[3]>=16){
        auto x=_mm512_castsi128_si512(_mm_loadu_si128((const __m128i*)a[0]));
        x=_mm512_inserti32x4(x,_mm_loadu_si128((const __m128i*)a[1]),1);
        x=_mm512_inserti32x4(x,_mm_loadu_si128((const __m128i*)a[2]),2);
        x=_mm512_inserti32x4(x,_mm_loadu_si128((const __m128i*)a[3]),3);
        uint64_t mm=_mm512_cmplt_epi8_mask(x,low);
        unsigned p0=masks[mm&65535],p1=masks[(mm>>16)&65535],p2=masks[(mm>>32)&65535],p3=masks[mm>>48];
        if(!(p0&&p1&&p2&&p3))break;
        auto y=_mm512_castsi128_si512(_mm_load_si128((const __m128i*)shuf[p0&255]));
        y=_mm512_inserti32x4(y,_mm_load_si128((const __m128i*)shuf[p1&255]),1);
        y=_mm512_inserti32x4(y,_mm_load_si128((const __m128i*)shuf[p2&255]),2);
        y=_mm512_inserti32x4(y,_mm_load_si128((const __m128i*)shuf[p3&255]),3);
        y=_mm512_shuffle_epi8(_mm512_sub_epi8(x,low),y);
        y=_mm512_madd_epi16(_mm512_maddubs_epi16(y,m10),m100);
        auto u0=_mm512_castsi512_si128(y),u1=_mm512_extracti32x4_epi32(y,1),u2=_mm512_extracti32x4_epi32(y,2),u3=_mm512_extracti32x4_epi32(y,3);
        add(_mm_cvtsi128_si32(u0),100000000*_mm_extract_epi32(u0,1)+10000*_mm_extract_epi32(u0,2)+_mm_extract_epi32(u0,3));
        add(_mm_cvtsi128_si32(u1),100000000*_mm_extract_epi32(u1,1)+10000*_mm_extract_epi32(u1,2)+_mm_extract_epi32(u1,3));
        add(_mm_cvtsi128_si32(u2),100000000*_mm_extract_epi32(u2,1)+10000*_mm_extract_epi32(u2,2)+_mm_extract_epi32(u2,3));
        add(_mm_cvtsi128_si32(u3),100000000*_mm_extract_epi32(u3,1)+10000*_mm_extract_epi32(u3,2)+_mm_extract_epi32(u3,3));
        a[0]+=p0>>8;a[1]+=p1>>8;a[2]+=p2>>8;a[3]+=p3>>8;
    }
    for(int j=0;j<4;++j)
        while(a[j]<maxp[j]){
            while(a[j]<maxp[j] && *a[j]<=32)++a[j];
            if(a[j]<maxp[j]){int u=rd(a[j]),v=rd(a[j]);add(u,v);}
        }
}
#endif
// Portable wordwise continuation for the uncommon oversized input line.
static void finishUnaligned(size_t read){
    int u=0,v=0;bool right=false,word=false;
    const unsigned char* a=ip;
    auto put=[&]{
        if(right)add(u,v);else u=v;
        right=!right;v=0;word=false;
    };
    for(;;){
        const unsigned char* e=ib+read;
        for(;a<e;++a){
            if(*a>32){word=true;v=10*v+(*a-'0');}
            else if(word)put();
        }
        if(read<CH)break;
        read=fread(ib,1,CH,stdin);a=ib;
    }
    if(word)put();
}
static void input(){
    size_t read=fread(ib,1,CH,stdin);ip=ib;
    auto header=[&]{
        int u=0;bool word=false;
        for(;;){
            if(ip==ib+read){
                read=fread(ib,1,CH,stdin);ip=ib;
                if(!read)return u;
            }
            if(*ip>32){u=10*u+(*ip++-'0');word=true;}
            else if(word)return u;
            else ++ip;
        }
    };
    n=header();k=header();
    memset(ib+read,0,64);
    int m=min(k,300),expect=n/300+1;
    for(int i=1;i<=m;++i)item[i].reserve(expect);
    bool vec=false;
#if defined(__x86_64__) && !defined(TH_SCALAR)
    vec=n>=1024 && __builtin_cpu_supports("avx512f")&&__builtin_cpu_supports("avx512dq")&&__builtin_cpu_supports("avx512bw");
    if(vec)initDecode();
#endif
    for(;;){
        iend=ib+read;
        if(read==CH)while(iend>ip && iend[-1]!='\n')--iend;
        if(read==CH && iend==ip){finishUnaligned(read);break;}
#ifdef __x86_64__
        if(vec)decode();else
#endif
        {
            auto a=ip;
            while(a<iend){
                while(a<iend && *a<=32)++a;
                if(a<iend){int u=rd(a),v=rd(a);add(u,v);}
            }
        }
        if(read<CH)break;
        size_t count=ib+read-iend;
        memmove(ib,iend,count);read=count+fread(ib+count,1,CH-count,stdin);
        memset(ib+read,0,64);ip=ib;
    }
}
static int work[K],freq[1024];
static void sortValues(vector<int>& v){
    int n=v.size();
    if(n<768){sort(v.begin(),v.end(),greater<int>());return;}
    auto [lo,hi]=minmax_element(v.begin(),v.end());
    unsigned different=*lo^*hi;
    for(unsigned shift=0;shift<30;shift+=10){
        if(!(different>>shift))break;
        memset(freq,0,sizeof freq);
        for(unsigned x:v)++freq[(x>>shift)&1023];
        int u=0;
        for(int i=1023;i>=0;--i){int r=freq[i];freq[i]=u;u+=r;}
        for(unsigned x:v)work[freq[(x>>shift)&1023]++]=x;
        memcpy(v.data(),work,n*sizeof(int));
    }
}
static int denseCount[4097],secondCount[4097];
static bool prepare(vector<int>& v,int cap){
    // Use exact counting for one/two small verified value intervals.
    if(v.size()>=256){
        int lo=v[0],hi=v[0];
        for(int i=1;i<48;++i){lo=min(lo,v[i]);hi=max(hi,v[i]);}
        if(hi-lo<=4096){
            for(int x:v){lo=min(lo,x);hi=max(hi,x);if(hi-lo>4096)break;}
            if(hi-lo<=4096){
                if(hi==lo){if((int)v.size()>cap)v.resize(cap);return true;}
                memset(denseCount,0,(hi-lo+1)*sizeof(int));
                for(int x:v)++denseCount[x-lo];
                int m=min<int>(cap,v.size());v.resize(m);
                int i=0;
                for(int x=hi;x>=lo && i<m;--x){
                    int q=min(denseCount[x-lo],m-i);
                    fill(v.begin()+i,v.begin()+i+q,x);i+=q;
                }
                return true;
            }
        }else if(hi-lo>8192){
            bool two=true;
            for(int i=0;i<48;++i)if(v[i]>lo+4096 && v[i]<hi-4096){two=false;break;}
            if(two){
                for(int x:v){lo=min(lo,x);hi=max(hi,x);}
                memset(denseCount,0,sizeof denseCount);memset(secondCount,0,sizeof secondCount);
                for(int x:v){
                    if(x<=lo+4096)++denseCount[x-lo];
                    else if(x>=hi-4096)++secondCount[hi-x];
                    else {two=false;break;}
                }
                if(two){
                    int m=min<int>(cap,v.size());v.resize(m);
                    int i=0;
                    for(int j=0;j<=4096 && i<m;++j){
                        int q=min(secondCount[j],m-i);fill(v.begin()+i,v.begin()+i+q,hi-j);i+=q;
                    }
                    for(int j=4096;j>=0 && i<m;--j){
                        int q=min(denseCount[j],m-i);fill(v.begin()+i,v.begin()+i+q,lo+j);i+=q;
                    }
                    return true;
                }
            }
        }
    }
    if((int)v.size()>cap){nth_element(v.begin(),v.begin()+cap,v.end(),greater<int>());v.resize(cap);}
    return false;
}
static inline L cmpVal(int i,int j){return F[j]+P[i-j];}
static void smawk(int row,int jump,int nr,const int* col,int nc,int* wrk){
    if(nr==1){
        int p=col[0];L z=cmpVal(row,p);
        for(int j=1;j<nc;++j){int q=col[j];L u=cmpVal(row,q);if(u>=z)z=u,p=q;}
        pick[row]=p;return;
    }
    int ns=0,at=row;
    for(int j=0;j<nc;++j){
        int c=col[j];
        while(ns && cmpVal(at-jump,c)>=cmpVal(at-jump,wrk[ns-1])){--ns;at-=jump;}
        if(ns<nr){wrk[ns++]=c;at+=jump;}
    }
    int mid=nr/2;
    smawk(row+jump,jump*2,mid,wrk,ns,wrk+ns);
    int l=0;
    for(int t=0;t<mid;++t,row+=jump*2){
        int end=pick[row+jump],best=wrk[l];L value=cmpVal(row,best);
        while(wrk[l]<end){
            int c=wrk[++l];L z=cmpVal(row,c);if(z>=value)value=z,best=c;
        }
        pick[row]=best;
    }
    if(nr&1){
        int best=wrk[l];L value=cmpVal(row,best);
        while(++l<ns){
            int c=wrk[l];L z=cmpVal(row,c);if(z>=value)value=z,best=c;
        }
        pick[row]=best;
    }
}
static L reverseP[2*K+20],dpResult[K],*Q;
static int kernelCount;
#ifdef __x86_64__
__attribute__((target("avx512f,avx512dq")))
static int vectorArg(int row,int a,int b,L& value){
    auto z=_mm512_set1_epi64(INT64_MIN);
    auto j0=_mm512_setr_epi64(a,a+1,a+2,a+3,a+4,a+5,a+6,a+7),ids=j0,step=_mm512_set1_epi64(8);
    int j=a;
    for(;j+7<=b;j+=8,j0=_mm512_add_epi64(j0,step)){
        auto v=_mm512_add_epi64(_mm512_loadu_si512(F+j),_mm512_loadu_si512(Q+j-row));
        unsigned m=_mm512_cmpge_epi64_mask(v,z);
        ids=_mm512_mask_mov_epi64(ids,m,j0);z=_mm512_max_epi64(z,v);
    }
    value=_mm512_reduce_max_epi64(z);
    int p=_mm512_mask_reduce_max_epi64(_mm512_cmpeq_epi64_mask(z,_mm512_set1_epi64(value)),ids);
    for(;j<=b;++j){L v=cmpVal(row,j);if(v>=value)value=v,p=j;}
    return p;
}
#endif
static void solveDnc(int l,int r,int a,int b){
    if(l>r)return;
    if(a==b){for(int i=l;i<=r;++i)dpResult[i]=cmpVal(i,a);return;}
    if(b-a<=3){
        for(int i=l;i<=r;++i){
            L z=cmpVal(i,a);for(int j=a+1;j<=b;++j)z=max(z,cmpVal(i,j));
            dpResult[i]=z;
        }
        return;
    }
    int t=(l+r)/2,lo=max(a,t-kernelCount),hi=min(b,t),p=lo;L v;
#ifdef __x86_64__
    if(simd && hi-lo>=15)p=vectorArg(t,lo,hi,v);
    else
#endif
    {
        v=cmpVal(t,lo);
        for(int j=lo+1;j<=hi;++j){L z=cmpVal(t,j);if(z>=v)v=z,p=j;}
    }
    dpResult[t]=v;
    solveDnc(l,t-1,a,p);solveDnc(t+1,r,p,b);
}
static inline bool plainGuard(const L* d,int w){
    L v=item[w][0];
    for(int i=w;i<=k;++i)if(d[i-w]+v>d[i])return false;
    return true;
}
#ifdef __x86_64__
__attribute__((target("avx512f,avx512dq")))
static bool wideGuard(const L* d,int w){
    L v=item[w][0];auto z=_mm512_set1_epi64(v);
    int i=w;
    for(;i+8<=k+1;i+=8)
        if(_mm512_cmpgt_epi64_mask(_mm512_add_epi64(z,_mm512_loadu_si512(d+i-w)),_mm512_loadu_si512(d+i)))return false;
    for(;i<=k;++i)if(d[i-w]+v>d[i])return false;
    return true;
}
__attribute__((target("avx512f,avx512dq")))
static void wideOne(L* d,int w,L v){
    if(w<8){for(int i=k;i>=w;--i)d[i]=max(d[i],d[i-w]+v);return;}
    auto z=_mm512_set1_epi64(v);int i=k+1;
    for(;i-8>=w;i-=8){
        auto a=_mm512_loadu_si512(d+i-8),b=_mm512_loadu_si512(d+i-8-w);
        _mm512_storeu_si512(d+i-8,_mm512_max_epi64(a,_mm512_add_epi64(z,b)));
    }
    while(--i>=w)d[i]=max(d[i],d[i-w]+v);
}
__attribute__((target("avx512f,avx512dq")))
static void wideFlat(L* d,int w,L v){
    if(w<8){for(int i=w;i<=k;++i)d[i]=max(d[i],d[i-w]+v);return;}
    auto z=_mm512_set1_epi64(v);int i=w;
    for(;i+8<=k+1;i+=8){
        auto a=_mm512_loadu_si512(d+i),b=_mm512_loadu_si512(d+i-w);
        _mm512_storeu_si512(d+i,_mm512_max_epi64(a,_mm512_add_epi64(z,b)));
    }
    for(;i<=k;++i)d[i]=max(d[i],d[i-w]+v);
}
#endif
static void one(L* d,int w,L v){
#ifdef __x86_64__
    if(simd){wideOne(d,w,v);return;}
#endif
    for(int i=k;i>=w;--i)d[i]=max(d[i],d[i-w]+v);
}
static void flat(L*& d,L*& out,int w,int m,L v){
    if(m>=k/w){
#ifdef __x86_64__
        if(simd){wideFlat(d,w,v);return;}
#endif
        for(int i=w;i<=k;++i)d[i]=max(d[i],d[i-w]+v);
        return;
    }
    for(int r=0;r<w && r<=k;++r){
        int top=0,bot=0;L off=0;
        for(int i=r;i<=k;i+=w,off+=v){
            while(top>bot && qidx[bot]<i-m*w)++bot;
            L cur=d[i]-off;
            while(top>bot && ff[top-1]<=cur)--top;
            ff[top]=cur;qidx[top++]=i;
            out[i]=ff[bot]+off;
        }
    }
    swap(d,out);
}
#ifndef VEC_DIRECT
#define VEC_DIRECT 24
#endif
#ifdef __x86_64__
__attribute__((target("avx512f,avx512dq")))
static void directWide(const L* d,L* out,int w,int m,const vector<int>& v){
    alignas(64) __m512i pref[VEC_DIRECT+1];
    L p[VEC_DIRECT+1]={0};
    for(int q=1;q<=m;++q){p[q]=p[q-1]+v[q-1];pref[q]=_mm512_set1_epi64(p[q]);}
    memcpy(out,d,w*sizeof(L));
    int begin=w;
    for(int q=1;q<=m;++q){
        int end=q<m?min(k+1,begin+w):k+1;
        int i=begin;
        for(;i+8<=end;i+=8){
            auto z=_mm512_loadu_si512(d+i);
            int off=i-w;
            for(int j=1;j<=q;++j,off-=w)
                z=_mm512_max_epi64(z,_mm512_add_epi64(pref[j],_mm512_loadu_si512(d+off)));
            _mm512_storeu_si512(out+i,z);
        }
        for(;i<end;++i){
            L z=d[i];for(int j=1,off=i-w;j<=q;++j,off-=w)z=max(z,p[j]+d[off]);out[i]=z;
        }
        begin=end;
    }
}
#endif
static void grouped(L*& d,L*& out,int w,int m){
    const auto &vec=item[w];int size=k/w;
#ifdef __x86_64__
    if(simd && w>=8 && m>=3 && m<=VEC_DIRECT){
        if(wideGuard(d,w))return;
        if(vec.front()==vec.back())flat(d,out,w,m,vec.front());
        else {directWide(d,out,w,m,vec);swap(d,out);}
        return;
    }
#endif
    if(m<=8){for(int x:vec)one(d,w,x);return;}
    if(vec.front()==vec.back()){flat(d,out,w,m,vec.front());return;}
#ifdef __x86_64__
    if(simd?wideGuard(d,w):plainGuard(d,w))return;
#else
    if(plainGuard(d,w))return;
#endif
    P=pre+size;
    L C=L(w+1)*1000000000+1;
    for(int j=1;j<=size;++j)P[-j]=-C*j;
    P[0]=0;
    for(int j=1;j<=m;++j)P[j]=P[j-1]+vec[j-1];
    for(int j=m+1;j<=size;++j)P[j]=P[j-1]-C;
    bool useDnc=m<=96;
    kernelCount=m;
    if(useDnc){Q=reverseP+size;for(int j=-size;j<=size;++j)Q[j]=P[-j];}
    memcpy(out,d,(k+1)*sizeof(L));
    F=ff;
    for(int r=0;r<w && r<=k;++r){
        int end=(k-r)/w;
        L adv=d[r];int i=1;
        while(i<=end){
            int a=i-1;
            L x=d[r+w*i],U=adv+vec[0];
            if(x>=U){adv=x;++i;continue;}
            ff[0]=adv;ff[1]=x;adv=U;int len=2;
            ++i;
            while(i<=end){
                x=d[r+w*i];U=adv+vec[0];if(x>=U)break;
                ff[len++]=x;adv=U;++i;
            }
            if(len<=7){
                for(int s=1;s<len;++s){
                    L z=ff[s];for(int c=0;c<s;++c)z=max(z,cmpVal(s,c));
                    out[r+w*(a+s)]=z;
                }
            }else if(useDnc){
                solveDnc(1,len-1,0,len-1);
                for(int s=1;s<len;++s)out[r+w*(a+s)]=dpResult[s];
            }else{
                smawk(0,1,len,columns,len,scratch);
                for(int s=1;s<len;++s)out[r+w*(a+s)]=cmpVal(s,pick[s]);
            }
            if(i<=end){adv=d[r+w*i];++i;}
        }
    }
    swap(d,out);
}
alignas(64) static L linearUpper[K],gap[K];
static vector<int> tail[301];
static int stopAt[301];
static int basePriceW,basePriceV;
static bool makePrefix(int* order,int groups){
    L total=0;
    for(int z=0;z<groups;++z)total+=L(order[z])*item[order[z]].size();
    if(groups<=3 || total<=L(k)+1500)return false;
    auto lessRatio=[](int a,int b){
        L left=L(item[a][stopAt[a]])*b,right=L(item[b][stopAt[b]])*a;
        return left==right?a>b:left<right;
    };
    int q[301],sz=groups;
    for(int i=0;i<groups;++i)q[i]=order[i];
    make_heap(q,q+sz,lessRatio);
    int w0=0,capacity=1,target=k+1500;L val=0;
    while(w0<target && sz){
        int w=q[0],v=item[w][stopAt[w]],right=w0+w;
        while(capacity<=k && capacity<=right){
            linearUpper[capacity]=val+L(capacity-w0)*v/w;
            if(capacity==k){basePriceW=w;basePriceV=v;}
            ++capacity;
        }
        w0=right;val+=v;
        pop_heap(q,q+sz,lessRatio);
        if(++stopAt[w]<(int)item[w].size())push_heap(q,q+sz,lessRatio);
        else --sz;
    }
    if(w0<k)return false;
    for(int z=0;z<groups;++z){
        int w=order[z],m=stopAt[w];
        tail[w].assign(item[w].begin()+m,item[w].end());
        item[w].resize(m);
    }
    return true;
}
#ifdef __x86_64__
__attribute__((target("avx512f,avx512dq")))
static L minDeficitWide(const L* d,int w,L bound){
    auto z=_mm512_set1_epi64(INT64_MAX);int i=w;int lim=k+1;
    for(;i+8<=lim;i+=8){
        auto a=_mm512_loadu_si512(d+i),b=_mm512_loadu_si512(d+i-w);
        z=_mm512_min_epi64(z,_mm512_sub_epi64(a,b));
    }
    L best=_mm512_reduce_min_epi64(z);
    for(;i<lim;++i)best=min(best,d[i]-d[i-w]);
    return max(bound,best);
}
#endif
static L minDeficit(const L* d,int w,L bound){
#ifdef __x86_64__
    if(simd)return minDeficitWide(d,w,bound);
#endif
    L v=INT64_MAX;
    for(int i=w;i<=k;++i)v=min(v,d[i]-d[i-w]);
    return max(v,bound);
}
#ifdef __x86_64__
__attribute__((target("avx512f,avx512dq")))
static int supportWide(const L* d,int w,L value){
    auto z=_mm512_set1_epi64(value);
    int end=k+1;
    for(;end-8>=w;end-=8){
        unsigned ok=_mm512_cmpgt_epi64_mask(_mm512_add_epi64(z,_mm512_loadu_si512(linearUpper+end-8-w)),_mm512_loadu_si512(d+end-8));
        if(ok)return end-8+31-__builtin_clz(ok);
    }
    for(int j=end-1;j>=w;--j)if(value+linearUpper[j-w]>d[j])return j;
    return 0;
}
#endif
static int support(const L* d,int w,L value){
#ifdef __x86_64__
    if(simd)return supportWide(d,w,value);
#endif
    for(int i=k;i>=w;--i)if(value+linearUpper[i-w]>d[i])return i;
    return 0;
}
static void staged(L*& d,L*& out,int* xs,int groups){
    int fullK=k,reach=0;
    // The true prefix is incomplete initially. The DP is constant past its
    // total processed weight, so never evaluate the inert plateau.
    sort(xs,xs+groups,[](int a,int b){
        return a<b;
    });
    for(int i=0;i<groups;++i){
        int w=xs[i],m=item[w].size();if(!m)continue;
        int now=min(fullK,reach+w*m);
        if(now>reach)fill(d+reach+1,d+now+1,d[reach]);
        k=now;
        grouped(d,out,w,m);
        reach=now;
    }
    k=fullK;
    if(reach<k)fill(d+reach+1,d+k+1,d[reach]);
}
static inline void wr(L x,char term){
    char y[20],*b=y+20;do{*--b='0'+x%10;x/=10;}while(x);
    int s=y+20-b;memcpy(op,b,s);op+=s;*op++=term;
}
int main(){
    input();
#ifdef __x86_64__
#ifndef TH_SCALAR
    simd=__builtin_cpu_supports("avx512f")&&__builtin_cpu_supports("avx512dq");
#endif
#endif
    int t=0,lim=min(k,300);
    for(int w=1;w<=lim;++w){
        auto &v=item[w];if(v.empty())continue;
        int m=k/w;
        bool sorted=prepare(v,m);
        int cutoff=(int)v.size()==m?(sorted?v.back():*min_element(v.begin(),v.end())):0;
        if((int)v.size()==m && cutoff>anchor[w]){
            L value=cutoff;
            for(int i=w;i<=lim;++i)anchor[i]=max(anchor[i],anchor[i-w]+value);
        }else{
            L bound=anchor[w];
            v.erase(remove_if(v.begin(),v.end(),[&](int a){return a<=bound;}),v.end());
        }
        if(!v.empty()){if(!sorted)sortValues(v);order[t++]=w;}
    }
    sort(order,order+t,[](int a,int b){
        L x=L(item[a][0])*b,y=L(item[b][0])*a;
        return x==y?a<b:x>y;
    });
    for(int i=0;i<=k;++i)columns[i]=i;
    L*d=d0,*out=d1;
    if(makePrefix(order,t)){
        staged(d,out,order,t);
        for(int i=k;i>=0;--i)gap[i]=max(gap[i+1],linearUpper[i]-d[i]);
        int c=0,rem[301],cap[301];
        for(int j=0;j<t;++j){
            int w=order[j];auto& v=tail[w];if(v.empty())continue;
            L bound=L(basePriceV)*w/basePriceW-gap[w];
            if(v.front()<=bound)continue;
            if(v.back()<=bound || v.size()>8)bound=minDeficit(d,w,bound);
            if(v.front()<=bound)continue;
            if(v.back()<=bound)
                v.erase(lower_bound(v.begin(),v.end(),bound,greater<L>()),v.end());
            // Equality can be dropped, or retained harmlessly at the cut.
            if(!v.empty()){
                int b=support(d,w,v[0]);
                if(!b)continue;
                v.resize(min<int>(v.size(),b/w));
                if(v.empty())continue;
                cap[w]=b;item[w].swap(v);rem[c++]=w;
            }
        }
        sort(rem,rem+c,[](int a,int b){
            L x=L(item[a][0])*b,y=L(item[b][0])*a;return x==y?a<b:x>y;
        });
        int fullK=k;
        for(int j=0;j<c;++j){
            int w=rem[j];k=cap[w];L* orig=d;
            grouped(d,out,w,item[w].size());
            if(d!=orig && k<fullK){memcpy(orig,d,(k+1)*sizeof(L));swap(d,out);}
        }
        k=fullK;
    }else{
        for(int j=0;j<t;++j){int w=order[j];grouped(d,out,w,item[w].size());}
    }
    for(int i=1;i<=k;++i)wr(d[i],i==k?'\n':' ');
    fwrite(ob,1,op-ob,stdout);
}
