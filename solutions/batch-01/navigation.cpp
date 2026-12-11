#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdint>
#include <utility>
#include <vector>
using namespace std;
using ll=long long;
constexpr int N=500005;
unsigned char buf[1<<16];
int at=0,lim=0;
int next_byte(){
    if(at==lim){lim=fread(buf,1,sizeof buf,stdin);at=0;if(!lim)return 0;}
    return buf[at++];
}
int read(){
    int c=next_byte(),x=0;
    while(c<=32 && c)c=next_byte();
    while(c>32){x=x*10+c-'0';c=next_byte();}
    return x;
}
int u[N],v[N],w[N],state[N],key[N],order[N],tmp[N],off[N];
int cnt[1<<10],remain[N],from[N];
ll worst[N], dist[N];
constexpr ll INF=1LL<<60;
array<vector<pair<ll,int>>,60> pq;
ll floor_key=0;
int sz=0;
int bucket(ll d){return d==floor_key ? 0 : 64-__builtin_clzll(d^floor_key);}
void push(ll d,int u){pq[bucket(d)].emplace_back(d,u);++sz;}
pair<ll,int> pop(){
    if(pq[0].empty()){
        int b=1;
        while(pq[b].empty())++b;
        floor_key=INF;
        for(auto q:pq[b]) floor_key=min(floor_key,q.first);
        for(auto q:pq[b]) pq[bucket(q.first)].push_back(q);
        pq[b].clear();
    }
    auto q=pq[0].back();
    pq[0].pop_back();--sz;return q;
}
int main(){
    int n=read(),m=read(); read();
    if(n==1){puts("0");return 0;}
    int l=0;
    for(int i=0;i<m;++i){
        int a=read()-1,b=read()-1,t=read(),d=read();
        for(int j=0;j<d;++j){
            int c=read()-1;
            if(a==n-1)continue;
            u[l]=a;v[l]=b;w[l]=t;key[l]=(a<<10)+c;order[l]=l;
            ++off[b+1];++l;
        }
    }
    // Radix-sort colour groups, then pack the incoming arcs by destination.
    int *src=order,*dst=tmp;
    for(int sh=0;sh<30;sh+=10){
        fill(cnt,cnt+1024,0);
        for(int i=0;i<l;++i)++cnt[(key[i]>>sh)&1023];
        int sum=0;
        for(int &c:cnt){int z=c;c=sum;sum+=z;}
        for(int i=0;i<l;++i){int e=src[i];dst[cnt[(key[e]>>sh)&1023]++]=e;}
        swap(src,dst);
    }
    int g=-1,last=-1;
    for(int i=0;i<l;++i){
        int e=src[i],x=key[e];
        if(last!=x){last=x;from[++g]=u[e];}
        state[e]=g;++remain[g];
    }
    for(int i=1;i<=n;++i)off[i]+=off[i-1];
    // Reuse u[] and key[] as packed incoming group indices and weights.
    for(int i=0;i<l;++i){int j=off[v[i]]++;u[j]=state[i];key[j]=w[i];}
    copy_backward(off,off+n,off+n+1);
    off[0]=0;
    fill(dist,dist+n,INF);
    dist[n-1]=0;push(0,n-1);
    while(sz){
        auto [d,b]=pop();
        if(d!=dist[b])continue;
        if(!b){printf("%lld\n",d);return 0;}
        for(int j=off[b];j<off[b+1];++j){
            int h=u[j];
            worst[h]=max(worst[h],d+key[j]);
            if(--remain[h])continue;
            int a=from[h];
            if(worst[h]<dist[a]){
                dist[a]=worst[h];
                push(dist[a],a);
            }
        }
    }
    puts("impossible");
}
