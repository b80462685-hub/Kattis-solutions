#include <bits/stdc++.h>
#if defined(__SSE2__) && !defined(SCALAR_ROWS)
#include <emmintrin.h>
#endif
#include <sys/mman.h>
#include <unistd.h>
using namespace std;
using U=uint64_t;
const int H=2500,W=40;
static U grid[H+2][W],fresh[H+1][W];
static int changes[H+1],cnt,w,h,words;
static uint8_t pre[256],suf[256],inner[256],good[H+65];
static char *p,*endp;
static void input(){
    auto n=lseek(0,0,SEEK_END);
    if(n>0 && lseek(0,0,SEEK_SET)>=0){
        auto a=mmap(nullptr,n,PROT_READ,MAP_PRIVATE,0,0);
        if(a!=MAP_FAILED){p=(char*)a;endp=p+n;return;}
    }
    size_t sz=0,cap=8u<<20;
    p=(char*)mmap(nullptr,cap,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    if(p==MAP_FAILED)abort();madvise(p,cap,MADV_HUGEPAGE);
    for(;;){
        if(cap==sz){auto a=mremap(p,cap,cap*2,MREMAP_MAYMOVE);if(a==MAP_FAILED)abort();p=(char*)a;cap*=2;}
        ssize_t z=read(0,p+sz,cap-sz);
        if(z<0 && errno==EINTR)continue;if(z<=0)break;sz+=z;
    }
    endp=p+sz;
}
static int num(){while(*p<=' ')++p;int v=0;while(*p>='0' && *p<='9')v=v*10+*p++-'0';return v;}
static void row(U* a){
    while(*p<=' ')++p;
    int j=0;
#if defined(__SSE2__) && !defined(SCALAR_ROWS)
    const auto hash=_mm_set1_epi8('#');
    for(;j+16<=w;j+=16){
        U b=_mm_movemask_epi8(_mm_cmpeq_epi8(hash,_mm_loadu_si128((__m128i*)(p+j))));
        a[j/64]|=b<<(j%64);
    }
#else
    for(;j+8<=w;j+=8){
        U z;memcpy(&z,p+j,8);
        if constexpr(endian::native==endian::big)z=__builtin_bswap64(z);
        // Of the two legal cells, only '#' has its low bit set.
        U b=((z&0x0101010101010101ull)*0x0102040810204080ull)>>56;
        a[j/64]|=b<<(j%64);
    }
#endif
    for(;j<w;j++)if(p[j]=='#')a[j/64]|=U(1)<<(j%64);
    p+=w;
}
// For an 8-bit fragment, all wholly internal runs can be replaced by
// their gcd. Prefix/suffix runs are joined to their adjacent fragments.
static void tables(){
    for(int q=0;q<255;q++){
        while(q>>pre[q]&1)++pre[q];
        while(q>>(7-suf[q])&1)++suf[q];
        int n=0;
        for(int j=pre[q];j<8-suf[q];j++)
            if(q>>j&1)++n;else{inner[q]=gcd<int>(inner[q],n);n=0;}
    }
}
template<typename F> static bool lengths(const U* a,F take){
    int carry=0;
    for(int j=0;j<words;j++){
        U z=a[j];
        if(!z){if(carry && !take(carry))return false;carry=0;continue;}
        if(z==~U(0)){carry+=64;continue;}
        for(int i=0;i<8;i++,z>>=8){
            U q=z&255;
            if(q==255){carry+=8;continue;}
            if(!take(carry+pre[q]) || !take(inner[q]))return false;
            carry=suf[q];
        }
    }
    return take(carry);
}
static void multiples(int k){memset(good,0,sizeof good);for(int i=0;i<=H;i+=k)good[i]=1;}
static bool possible(int k){
    multiples(k);memset(fresh,0,size_t(k)*sizeof(fresh[0]));
    for(int i=0;i<cnt;i++){
        int r=changes[i];U* u=fresh[r%k];
        for(int j=0;j<words;j++){
            U a=grid[r-1][j],b=grid[r][j];
            if((a&~b)&~u[j])return false;
            u[j]^=a^b;
        }
        if(!lengths(u,[](int n){return bool(good[n]);}))return false;
    }
    return true;
}
int main(){
    input();h=num();w=num();words=(w+63)/64;tables();good[0]=1;
    int g=0,area=0,lastpop=0;
    for(int r=1;r<=h;r++){
        row(grid[r]);
        if(memcmp(grid[r],grid[r-1],words*sizeof(U))){
            changes[cnt++]=r;lastpop=0;
            for(int j=0;j<words;j++)lastpop+=__builtin_popcountll(grid[r][j]);
            lengths(grid[r],[&](int n){
                if(!good[n]){g=gcd(g,n);multiples(g);}
                return g!=1;
            });
            if(g==1){puts("1");return 0;}
        }
        area+=lastpop;
    }
    if(lastpop)changes[cnt++]=h+1;
    for(int k=min(g,h);k>=2;k--)if(g%k==0 && area%(k*k)==0 && possible(k)){printf("%d\n",k);return 0;}
    puts("1");
}
