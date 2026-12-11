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
static constexpr int N=500005;
static int ab[N],bb[N],row[N+1],pos[N+1],adj[N*2],dist[N],ds[N],que[N];
static double prob[N];
int main(){
    int n=num<int>(),e=num<int>();
    for(int i=0;i<e;++i){
        int a=num<int>()-1,b=num<int>()-1;
        ab[i]=a;bb[i]=b;++row[a+1];++row[b+1];
    }
    for(int i=1;i<=n;++i)row[i]+=row[i-1];
    memcpy(pos,row,n*sizeof(int));
    for(int i=0;i<e;++i){
        int a=ab[i],b=bb[i];
        adj[pos[a]++]=b;adj[pos[b]++]=a;
    }
    fill(dist,dist+n,-1);
    que[0]=n-1;dist[n-1]=0;
    for(int i=0,j=1;i<j;++i){
        int v=que[i],d=dist[v]+1;
        for(int k=row[v];k<row[v+1];++k){
            int u=adj[k];
            if(dist[u]==-1){dist[u]=d;que[j++]=u;}
        }
    }
    prob[n-1]=1;
    for(int i=0;i<n;++i){
        int v=que[i],d=dist[v]+1,c=0;
        if(prob[v]<1e-230)continue;
        for(int k=row[v];k<row[v+1];++k)c+=dist[adj[k]]==d;
        if(!c)continue;
        double p=prob[v]/c;
        for(int k=row[v];k<row[v+1];++k){
            int u=adj[k];if(dist[u]==d)prob[u]+=p;
        }
    }

    // Only vertices reached before the two fronts meet need expansion.
    double best=1;
    fill(ds,ds+n,-1);
    que[0]=0;ds[0]=0;
    for(int i=0,j=1;i<j;++i){
        int v=que[i],t=ds[v]+1;
        best=min(best,prob[v]); // Stay until the zombie can enter v.
        for(int k=row[v];k<row[v+1];++k){
            int u=adj[k],d=dist[u];
            if(d>t){
                if(ds[u]==-1){ds[u]=t;que[j++]=u;}
            }else{
                // First meeting: d=t (after zombie step) or d=t-1 (before).
                best=min(best,prob[u]);
            }
        }
    }
    printf("%.15e\n",best);
}
