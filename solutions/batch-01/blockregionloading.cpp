#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <immintrin.h>
#include <vector>
using namespace std;

static unsigned char ib[1<<16];
static unsigned ip,ie;
static inline int gc(){
    if(ip==ie){ie=fread(ib,1,sizeof ib,stdin);ip=0;if(!ie)return 0;}
    return ib[ip++];
}
static inline int read(){
    int c=gc();while(c<=32)c=gc();
    int sign=1;if(c=='-'){sign=-1;c=gc();}
    int x=c-'0';while((c=gc())>32)x=x*10+c-'0';
    return sign*x;
}
static char out[1<<16];
static unsigned op;
static inline void print(unsigned x){
    if(op+12>=sizeof out){fwrite(out,1,op,stdout);op=0;}
    char a[12];int m=0;
    do{a[m++]=char('0'+x%10);x/=10;}while(x);
    while(m)out[op++]=a[--m];
    out[op++]='\n';
}


constexpr int MAX=200000,D=16384;
#ifndef CUBE
#define CUBE 192
#endif
static int xyz[3][MAX],coord[3][MAX],ranks[3][MAX];
static int order[MAX],order2[MAX],rankx[3][MAX+16],ranky[3][MAX+16];
static unsigned cmap[3][D+1],org[3],sh[3],endbin[3];
static vector<int> p;
static int n,W,B,b2;
static bool avx512,avx2;

static void index_points(){
    for(int d=0;d<3;++d){
        int *z=coord[d],*src=xyz[d];
        if(n<4096){
            for(int i=0;i<n;++i)order[i]=i;
            sort(order,order+n,[&](int i,int j){return src[i]<src[j];});
        }else{
            static unsigned low[65536],high[65536];
            fill(low,low+65536,0);fill(high,high+65536,0);
            for(int i=0;i<n;++i){
                unsigned x=unsigned(src[i])^0x80000000u;
                ++low[x&65535];++high[x>>16];
            }
            unsigned l=0,h=0;
            for(int i=0;i<65536;++i){
                unsigned x=low[i],y=high[i];low[i]=l;high[i]=h;l+=x;h+=y;
            }
            for(int i=0;i<n;++i)order2[low[unsigned(src[i])&65535]++]=i;
            for(int k=0;k<n;++k){int i=order2[k];order[high[(unsigned(src[i])^0x80000000u)>>16]++]=i;}
        }
        for(int j=0;j<n;++j){int i=order[j];ranks[d][i]=j;z[j]=src[i];}
        org[d]=z[0];
        unsigned hi=unsigned(z[n-1])-org[d];int shf=0;
        while((hi>>shf)>=D)++shf;
        sh[d]=shf;endbin[d]=hi>>shf;
        int k=0;
        for(unsigned j=0;j<=endbin[d];++j){
            while(k<n && ((unsigned(z[k])-org[d])>>shf)<j)++k;
            cmap[d][j]=k;
        }
        cmap[d][endbin[d]+1]=n;
    }
    for(int i=0;i<n;++i)for(int d=0;d<3;++d){
        rankx[d][ranks[d][i]]=ranks[(d+1)%3][i];
        ranky[d][ranks[d][i]]=ranks[(d+2)%3][i];
    }
}
static inline int rankof(int d,int q){
    const int *z=coord[d];
    if(q<=z[0])return 0;
    if(q>z[n-1])return n;
    unsigned b=(unsigned(q)-org[d])>>sh[d];
    int l=cmap[d][b],r=cmap[d][b+1];
    while(l<r){
        int m=(l+r)/2;
        if(z[m]<q)l=m+1;else r=m;
    }
    return l;
}

static void build_prefix(){
    int cb=min(CUBE,(n+31)/32+1);
    W=(n+cb-1)/cb;
    B=(n+W-1)/W+1;
    b2=B*B;
    p.resize(b2*B);
    for(int i=0;i<n;++i){
        int a=ranks[0][i]/W+1,b=ranks[1][i]/W+1,c=ranks[2][i]/W+1;
        ++p[a*b2+b*B+c];
    }
    for(int x=1;x<B;++x){
        int row[CUBE+2]={};
        for(int y=1;y<B;++y){
            int *a=p.data()+x*b2+y*B;
            int local=0;
            for(int z=1;z<B;++z){
                local+=a[z];row[z]+=local;
                a[z]=row[z]+(a-b2)[z];
            }
        }
    }
}

static int scalar(const int *x,const int *y,int len,int lx,int rx,int ly,int ry){
    int ans=0;
    unsigned dx=rx-lx,dy=ry-ly;
    for(int j=0;j<len;++j)ans+=(unsigned(x[j]-lx)<dx)&(unsigned(y[j]-ly)<dy);
    return ans;
}
__attribute__((target("avx512f,popcnt")))
static int vector512(const int *x,const int *y,int len,int lx,int rx,int ly,int ry){
    if(len<=0)return 0;
    __m512i ax=_mm512_set1_epi32(lx),bx=_mm512_set1_epi32(rx-lx);
    __m512i ay=_mm512_set1_epi32(ly),by=_mm512_set1_epi32(ry-ly);
    int ans=0,j=0;
    for(;j+16<=len;j+=16){
        __m512i vx=_mm512_loadu_si512(x+j),vy=_mm512_loadu_si512(y+j);
        unsigned a=_mm512_cmplt_epu32_mask(_mm512_sub_epi32(vx,ax),bx);
        unsigned b=_mm512_cmplt_epu32_mask(_mm512_sub_epi32(vy,ay),by);
        ans+=__builtin_popcount(a&b);
    }
    if(j<len){
        __m512i vx=_mm512_loadu_si512(x+j),vy=_mm512_loadu_si512(y+j);
        unsigned a=_mm512_cmplt_epu32_mask(_mm512_sub_epi32(vx,ax),bx);
        unsigned b=_mm512_cmplt_epu32_mask(_mm512_sub_epi32(vy,ay),by);
        ans+=__builtin_popcount(a&b&((1u<<(len-j))-1));
    }
    return ans;
}
__attribute__((target("avx2,popcnt")))
static int vector256(const int *x,const int *y,int len,int lx,int rx,int ly,int ry){
    if(len<=0)return 0;
    __m256i ax=_mm256_set1_epi32(lx-1),bx=_mm256_set1_epi32(rx);
    __m256i ay=_mm256_set1_epi32(ly-1),by=_mm256_set1_epi32(ry);
    int ans=0,j=0;
    for(;j+8<=len;j+=8){
        __m256i vx=_mm256_loadu_si256((const __m256i*)(x+j)),vy=_mm256_loadu_si256((const __m256i*)(y+j));
        auto a=_mm256_and_si256(_mm256_cmpgt_epi32(vx,ax),_mm256_cmpgt_epi32(bx,vx));
        auto b=_mm256_and_si256(_mm256_cmpgt_epi32(vy,ay),_mm256_cmpgt_epi32(by,vy));
        ans+=__builtin_popcount(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_and_si256(a,b))));
    }
    return ans+scalar(x+j,y+j,len-j,lx,rx,ly,ry);
}

static inline int scan(int d,int l,int r,int lx,int rx,int ly,int ry){
    if(l>=r)return 0;
    const int *x=rankx[d]+l,*y=ranky[d]+l;int len=r-l;
    if(avx512)return vector512(x,y,len,lx,rx,ly,ry);
    if(avx2)return vector256(x,y,len,lx,rx,ly,ry);
    return scalar(x,y,len,lx,rx,ly,ry);
}
static int count(int *l,int *r){
    int w0=r[0]-l[0],w1=r[1]-l[1],w2=r[2]-l[2];
    if(!w0 || !w1 || !w2)return 0;
    int x0=w0==n,x1=w1==n,x2=w2==n;
    if(x0+x1+x2>=2)return min(w0,min(w1,w2));
    int best=(w0<=w1?(w0<=w2?0:2):(w1<=w2?1:2));
    if(p.empty() || r[best]-l[best]<W*3){
        int b=(best+1)%3,c=(best+2)%3;
        return scan(best,l[best],r[best],l[b],r[b],l[c],r[c]);
    }
    int a[3],b[3],la[3],rb[3];
    for(int d=0;d<3;++d){
        a[d]=(l[d]+W-1)/W;b[d]=r[d]/W;
        if(r[d]==n)b[d]=B-1;
        la[d]=a[d]*W;rb[d]=min(n,b[d]*W);
    }
    auto row=[&](int i,int j){return p.data()+i*b2+j*B;};
    auto diff=[&](const int *row){return row[b[2]]-row[a[2]];};
    int ans=diff(row(b[0],b[1]))-diff(row(b[0],a[1]))-diff(row(a[0],b[1]))+diff(row(a[0],a[1]));
    for(int d=0;d<3;++d){
        int x=(d+1)%3,y=(d+2)%3;
        ans+=scan(d,l[d],la[d],l[x],r[x],l[y],r[y]);
        ans+=scan(d,rb[d],r[d],l[x],r[x],l[y],r[y]);
        l[d]=la[d];r[d]=rb[d];
    }
    return ans;
}

int main(){
    n=read();int q=read(),R=read();
    for(int i=0;i<n;++i)for(int d=0;d<3;++d)xyz[d][i]=read();
    __builtin_cpu_init();
    avx512=__builtin_cpu_supports("avx512f")&&__builtin_cpu_supports("popcnt");
    avx2=__builtin_cpu_supports("avx2")&&__builtin_cpu_supports("popcnt");
    index_points();if(q>30)build_prefix();
    for(int i=0;i<q;++i){
        int l[3],r[3];
        for(int d=0;d<3;++d)l[d]=rankof(d,read()-R);
        for(int d=0;d<3;++d)r[d]=rankof(d,read()+R+1);
        print(count(l,r));
    }
    fwrite(out,1,op,stdout);
}
