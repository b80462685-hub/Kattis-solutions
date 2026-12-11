#include <cstdio>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <vector>
#include <array>
using namespace std;

static char in[1<<16],out[1<<16];
static unsigned ii,nn,oo;
static inline int gc(){
    if(ii==nn){
        nn=fread(in,1,sizeof in,stdin);
        ii=0;
        if(!nn)return -1;
    }
    return (unsigned char)in[ii++];
}
template<typename T> static inline T num(){
    int c=gc(); while(c<=32)c=gc();
    T n=0;
    do {n=n*10+c-'0'; c=gc();} while(c>32);
    return n;
}
static inline int tile(){
    int c=gc(); while(c<=32)c=gc();
    return c;
}
static inline void pc(char c){
    out[oo++]=c;
    if(oo==sizeof out){fwrite(out,1,oo,stdout);oo=0;}
}
template<typename T> static inline void wr(T x,char end){
    char p[24]; int len=0;
    if(x<0){pc('-');x=-x;}
    do {p[len++]=char('0'+x%10);x/=10;}while(x);
    while(len)pc(p[--len]);
    pc(end);
}
static inline void flush(){fwrite(out,1,oo,stdout);}
using I=long long;
static constexpr int N=200005,B=1<<18;
static int row[N+1],pos[N+1],ab[N],bb[N],adj[2*N],inord[N],endord[N],dep[N],pa[N],todo[N],stamp;
static I best[2*B],lazy[B];
static bool fillroom[N];
static inline void apply(int x,I d){
    best[x]+=d;
    if(x<B)lazy[x]+=d;
}
static inline void upd(int x){best[x]=min(best[2*x],best[2*x+1])+lazy[x];}
static void toggle(int l,int r,I d){
    l+=B;r+=B;
    int a=l,b=r;
    while(l<r){
        if(l&1)apply(l++,d);
        if(r&1)apply(--r,d);
        l>>=1;r>>=1;
    }
    for(int s=1;s<=18;++s){
        int x=a>>s,y=(b-1)>>s;
        if(a&((1<<s)-1))upd(x);
        if(b&((1<<s)-1))upd(y);
    }
}
static inline int solve(int l,int r){
    if(r-l<=1)return 0;
    int a=l+B,b=r-1+B;
    I x=best[a],y=best[b];
    while((a>>1)!=(b>>1)){
        if(!(a&1))x=min(x,best[a+1]);
        if(b&1)y=min(y,best[b-1]);
        a>>=1;b>>=1;
        x+=lazy[a];y+=lazy[b];
    }
    return (-min(x,y))&(B-1); // depth; ancestors of the LCA contribute only multiples of B
}
int main(){
    int n=num<int>(),q=num<int>();
    for(int i=1;i<n;++i){
        int a=num<int>()-1,b=num<int>()-1;
        ab[i]=a;bb[i]=b;++row[a+1];++row[b+1];
    }
    for(int i=1;i<=n;++i)row[i]+=row[i-1];
    memcpy(pos,row,n*sizeof(int));
    for(int i=1;i<n;++i){
        int a=ab[i],b=bb[i];
        adj[pos[a]++]=b;adj[pos[b]++]=a;
    }
    int t=1;todo[0]=0;pa[0]=-1;
    pos[0]=row[0];inord[0]=stamp;best[B+stamp++]=0;
    while(t){
        int v=todo[t-1];
        if(pos[v]==row[v+1]){
            endord[v]=stamp;--t;
        }else{
            int u=adj[pos[v]++];
            if(u==pa[v])continue;
            pa[u]=v;dep[u]=dep[v]+1;todo[t++]=u;
            pos[u]=row[u];inord[u]=stamp;best[B+stamp++]=-dep[u];
        }
    }
    for(int j=B-1;j;--j)upd(j);
    for(int i=0;i<q;++i){
        int k=num<int>(),v=num<int>()-1;
        if(k==1){
            fillroom[v]=!fillroom[v];
            toggle(inord[v],endord[v],fillroom[v]?B:-B);
        }else wr(endord[v]-inord[v]==1?0:solve(inord[v],endord[v])-dep[v],'\n');
    }
    flush();
}
