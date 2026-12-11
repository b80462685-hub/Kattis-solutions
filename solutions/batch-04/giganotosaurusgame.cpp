#include <cstdio>
#include <cstdint>
#include <algorithm>
using namespace std;
using V = int __attribute__((vector_size(16)));
using U = unsigned __attribute__((vector_size(16)));
constexpr int N=100000,P=1000000007,W=24;
static char s[N+16];
static uint32_t bits[(N+12288)/32];
static int edge[2][N+64];
static V tail[12288][W/4];
int tri(int j){return j*(j+1)/2;}
uint32_t get(int i){
    const int k=i>>5,r=i&31;
    return r ? (bits[k]<<r | bits[k+1]>>(32-r)) : bits[k];
}
int main(){
    int n;if(scanf("%d%100000s",&n,s)!=2) return 0;
    for(int i=0;i<n;++i) bits[i>>5]|=uint32_t(s[i]=='.')<<(31-(i&31));
    int *in=edge[0],*out=edge[1];
    in[0]=1;
    for(int t=1;t<n;t++) in[t]=in[t-1]&(s[t]=='.');
    long long ans=in[n-1]*2+(n>1?in[n-2]:0);
    int last=0;while(tri(last+1)+last+1<n) ++last;
    for(int j=1;j<=last;j+=W){
        int shift[W]; for(int u=0;u<W;u++) shift[u]=tri(j+u);
        int end=n-shift[0], cut=max(1,(n-shift[W-1]-(j+W+1))&~31);
        V a[W/4]{};
        out[0]=0;
        for(int p=1;p<end;p+=32){
            V m[W/4];
            for(int u=0;u<W;u++) m[u/4][u%4]=(int)get(p+shift[u]);
            const int z=min(end,p+32);
            for(int t=p;t<z;t++){
                V b={0,0,0,in[t-1]};
                #pragma GCC unroll 8
                for(int g=0;g<W/4;g++){
                    V old=a[g];
                    V x=old+__builtin_shufflevector(b,old,3,4,5,6);
                    a[g]=(x-((x>=P)&P))&(m[g]>>31);
                    m[g]=(V)((U)m[g]<<1);
                    b=old;
                }
                out[t]=a[W/4-1][3];
                if(t>=cut) for(int g=0;g<W/4;g++) tail[t-cut][g]=a[g];
            }
        }
        for(int u=0;j+u<=last&&u<W;u++){
            int t=n-1-shift[u];
            ans+=tail[t-cut][u/4][u%4];
            for(int k=max(cut,t-(j+u+1));k<=t;k++) ans+=tail[k-cut][u/4][u%4];
        }
        swap(in,out);
    }
    printf("%lld\n",ans%P);
}
