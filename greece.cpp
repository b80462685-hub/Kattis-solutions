#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
#include <climits>
using namespace std;
constexpr int N=20000,M=100000,K=16,I=10000000;
unsigned char buf[(1<<17)+32]; int at,sz;
inline void refill(){int left=sz-at;memmove(buf,buf+at,left);sz=left+fread(buf+left,1,(1<<17)-left,stdin);at=0;buf[sz]=0;}
inline int num(){if(at+16>=sz)refill();while(buf[at]<=32){if(at==sz)refill();else at++;}if(at+8>=sz)refill();int v=0;while(buf[at]>32)v=v*10+buf[at++]-'0';return v;}
int src[K],n,k,m,budget,taxi,deg[N+1],pos[N+1],edges[M*2],a[M],b[M],wt[M];
int cost[K][K],dist[N][K]; unsigned short touched[N];
vector<int> bucket[512];
int base[N],par[N],ord[N],owners[N],pend[K];
bool seed(){
    fill(base,base+n,I);
    for(int i=0;i<k;i++){fill(cost[i],cost[i]+K,I);cost[i][i]=0;owners[src[i]]=1<<i;}
    base[0]=0;bucket[0].push_back(0);int live=1,used=0,remain=k;
    for(int d=0;live && remain && d<=budget;d++){
        auto&q=bucket[d&511];
        for(int u:q){
            --live;if(base[u]!=d)continue;ord[used++]=u;
            if(owners[u] && !--remain)break;
            for(int j=deg[u];j<deg[u+1];j++){int e=edges[j],v=e>>9,nd=d+(e&511);if(nd<base[v]){base[v]=nd;par[v]=u;bucket[nd&511].push_back(v);live++;}}
        }
        q.clear();
    }
    for(auto&q:bucket)q.clear();
    if(remain)return false;
    for(int j=used-1;j>0;j--){
        int u=ord[j],v=par[u],mask=owners[u];if(!mask)continue;
        for(int p=mask;p;p&=p-1){int i=__builtin_ctz(p);for(int z=owners[v];z;z&=z-1){int t=__builtin_ctz(z);cost[i][t]=cost[t][i]=base[src[i]]+base[src[t]]-2*base[v];}}
        owners[v]|=mask;
    }
    return true;
}
void distances(){
    for(int u=0;u<n;u++)fill(dist[u],dist[u]+K,I);
    int live=k;
    for(int i=0;i<k;i++){dist[src[i]][i]=0;bucket[0].push_back(src[i]*16+i);touched[src[i]]|=1u<<i;}
    int nextcheck=0;
    for(int d=0;live && d<=budget;d++){
        if(d==nextcheck){
            int any=0, mx=0;
            for(int s=0;s<k;s++){unsigned z=0;for(int t=0;t<k;t++){
             if(cost[s][t]>2*d-1 && cost[s][t]>abs(base[src[s]]-base[src[t]])){z|=1u<<t;mx=max(mx,cost[s][t]);}}
             pend[s]=z;any|=z;
            }
            if(!any)return;
            nextcheck=max(d+1,min({d+max(1,min(16,d/4)),(mx+2)/2,10000000}));
        }
        auto &q=bucket[d&511];
        for(int x:q){
            --live; int u=x>>4,s=x&15;
            if(dist[u][s]!=d || !pend[s])continue;
            for(unsigned mask=touched[u]&pend[s];mask;mask&=mask-1){int t=__builtin_ctz(mask);int nd=d+dist[u][t]; if(nd<cost[s][t])cost[s][t]=cost[t][s]=nd;}
            for(int j=deg[u];j<deg[u+1];j++){int e=edges[j],v=e>>9,nd=d+(e&511); if(nd<dist[v][s]){dist[v][s]=nd;touched[v]|=1u<<s;bucket[nd&511].push_back(v*16+s);live++;}}
        }
        q.clear();
    }
}
alignas(64) int dp[1<<15][K],best[1<<15];
int decide(bool full){
    if(k==1)return 2;
    int mask=(1<<(k-1))-1;
    // A disconnected component cannot be entered and left with just one taxi.
    for(int i=1;i<k;i++)if(base[src[i]]>budget)return 0;
    int far=0;
    for(int s=0;s<k;s++)for(int t=0;t<s;t++)far=max(far,full?cost[s][t]:abs(base[src[s]]-base[src[t]]));
    // Cheapest nearest-neighbour tour from every origin; cut any one leg for a taxi.
    bool with=false;
    for(int s=0;s<k;s++){
        unsigned rem=((1u<<k)-1)^(1u<<s);int now=s,sum=0,worst=0;
        while(rem){int t=__builtin_ctz(rem);for(unsigned z=rem&(rem-1);z;z&=z-1){int i=__builtin_ctz(z);if(cost[now][i]<cost[now][t])t=i;}
            int d=cost[now][t]; sum+=d;worst=max(worst,d);now=t;rem^=1u<<t;
        }
        int d=cost[now][s];sum+=d;worst=max(worst,d);
        if(sum<=budget)return 2;
        if(sum-worst+taxi<=budget)with=true;
    }
    // A metric cycle has length at least twice its diameter; a path at least its diameter.
    if(2*far>budget && (with||far+taxi>budget))return with;
    if(!full)return -1;
    copy(cost[0],cost[0]+K,dp[0]);
    for(int S=1;S<=mask;S++){
        int i=__builtin_ctz(S)+1; int x=dp[S&(S-1)][i],mn=x;
        for(int j=0;j<K;j++)dp[S][j]=x+cost[i][j];
        for(unsigned z=S&(S-1);z;z&=z-1){
            int bit=z&-z,t=__builtin_ctz(bit)+1,y=dp[S^bit][t];
            mn=min(mn,y);
            for(int j=0;j<K;j++)dp[S][j]=min(dp[S][j],y+cost[t][j]);
        }
        best[S]=mn;
    }
    if(dp[mask][0]<=budget)return 2;
    if(with)return 1;
    for(int s=0;s<=mask/2;s++)if(best[s]+best[mask^s]+taxi<=budget)return 1;
    return 0;
}
int main(){
    n=num();int p=num();m=num();budget=num();taxi=num();k=1;
    for(int i=0;i<p;i++){int v=num();budget-=num();if(v)src[k++]=v;}
    if(budget<0){puts("impossible");return 0;}
    for(int j=0;j<m;j++){a[j]=num();b[j]=num();wt[j]=num();deg[a[j]+1]++;deg[b[j]+1]++;}
    for(int u=0;u<n;u++)deg[u+1]+=deg[u];
    memcpy(pos,deg,n*sizeof(int));
    for(int j=0;j<m;j++){edges[pos[a[j]]++]=b[j]*512+wt[j];edges[pos[b[j]]++]=a[j]*512+wt[j];}
    int ans=0;if(seed()){ans=decide(false);if(ans<0){distances();ans=decide(true);}}puts((const char*[]){"impossible","possible with taxi","possible without taxi"}[ans]);
}
