#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;
using ll=long long;
using P=pair<int,int>;
using A=array<ll,5>;
constexpr ll INF=1ll<<55;
static unsigned char buf[(1<<16)+64];
static int ip,il;
int rd() {
    if(ip+16>=il) {
        int t=il-ip;memmove(buf,buf+ip,t);
        il=t+fread(buf+t,1,(1<<16)-t,stdin);ip=0;
        memset(buf+il,0,16);
    }
    while(buf[ip]<=32)++ip;
    int x=0;while(buf[ip]>32)x=x*10+buf[ip++]-'0';++ip;
    return x;
}
__attribute__((target("avx2"))) void combine(ll *v,const ll *a,const ll *b,int n) {
    for(int x=0;x<n;++x)v[x]=min(v[x],a[x]+b[x]);
}
__attribute__((target("avx2"))) void addmin(ll *v,const ll *a,ll b,int n) {
    for(int x=0;x<n;++x)v[x]=min(v[x],a[x]+b);
}
using RHeap=array<vector<pair<ll,int>>,56>;
int bucket(ll p,ll q){
    auto x=(unsigned long long)(p^q);
    return x?64-__builtin_clzll(x):0;
}
void closure(ll *d,int n,const vector<P> &adj,const vector<int> &off,
             const vector<array<int,3>> &edges,RHeap &H,vector<int>&active,int single){
    ll last=0;
    unsigned long long nonzero=0;
    auto push=[&](ll p,int i) {
        int b=bucket(p,last);
        H[b].push_back({p,i});
        nonzero|=1ull<<b;
    };
    if(single>=0)push(0,single);
    else {
        auto sweep=[&](int e) {
            auto [x,y,w]=edges[e];
            ll a=d[x],b=d[y];
            d[x]=min(a,b+w);
            d[y]=min(b,a+w);
        };
        for(int e=0;e<(int)edges.size();++e)sweep(e);
        for(int e=(int)edges.size()-1;e>=0;--e)sweep(e);
        fill(active.begin(),active.end(),0);
        for(auto [x,y,w]:edges) {
            ll a=d[x],b=d[y];
            if(a>b+w){d[x]=b+w;active[x]=1;}
            if(b>a+w){d[y]=a+w;active[y]=1;}
        }
        for(int i=0;i<n;++i)if(active[i])push(d[i],i);
    }
    while(nonzero){
        if(!(nonzero&1)){
            int b=__builtin_ctzll(nonzero);
            nonzero^=1ull<<b;
            last=INF;
            for(auto p:H[b])last=min(last,p.first);
            for(auto [p,i]:H[b])if(d[i]==p)push(p,i);
            H[b].clear();
            if(!(nonzero&1))continue;
        }
        auto [w,i]=H[0].back();H[0].pop_back();
        if(H[0].empty())nonzero^=1;
        if(d[i]!=w)continue;
        for(int e=off[i];e<off[i+1];++e){
            auto [j,k]=adj[e];
            if(w+k<d[j]){d[j]=w+k;push(w+k,j);}
        }
    }
}
A solve(int n,vector<int> t,const vector<array<int,3>> &edges,bool both,vector<ll> *memo=nullptr){
    int k=t.size(),mask=(1<<k)-1;
    if(n==1)return {};
    int right=n-1;
    auto tt=find(t.begin(),t.end(),right);
    int bit;
    if(tt==t.end()){bit=both?(1<<k):0;if(both)t.push_back(right);}
    else bit=1<<(tt-t.begin());
    int K=1<<t.size();
    vector<int> off(n+1),deg(n);
    vector<P> adj(2*edges.size());
    bool dense = n<=40;
    vector<ll> ds;
    if(dense) {
        ds.assign(n*n,INF);
        for(int i=0;i<n;++i)ds[i*n+i]=0;
        for(auto [a,b,w]:edges) ds[a*n+b]=ds[b*n+a]=w;
        for(int i=0;i<n;++i)
            for(int j=0;j<n;++j)
                addmin(ds.data()+n*j,ds.data()+n*i,ds[n*j+i],n);
    } else {
        for(auto [a,b,w]:edges){++off[a+1];++off[b+1];}
        for(int i=0;i<n;++i)off[i+1]+=off[i];
        copy(off.begin(),off.begin()+n,deg.begin());
        for(auto [a,b,w]:edges){adj[deg[a]++]={b,w};adj[deg[b]++]={a,w};}
    }
    int start=1;
    vector<ll> dp,tmp(n);
    if(memo&&!memo->empty()){dp.swap(*memo);start=(int)dp.size()/n;}
    dp.resize(K*n);
    RHeap H; vector<int> active(n);
    for(int q=start;q<K;++q) {
        ll *d=dp.data()+q*n; int single=-1;
        if(!(q&(q-1))) {
            int v=t[__builtin_ctz(q)];
            if(dense) {copy_n(ds.data()+v*n,n,d);continue;}
            fill_n(d,n,INF);d[v]=0;single=v;
        } else {
            fill_n(d,n,INF);
            int z=q&(q-1);
            for(int a=z;a;a=(a-1)&q) {
                if(a<(q^a))break;
                combine(d,dp.data()+a*n,dp.data()+(q^a)*n,n);
            }
            if(dense){
                fill(tmp.begin(),tmp.end(),INF);
                for(int i=0;i<n;++i)addmin(tmp.data(),ds.data()+i*n,d[i],n);
                copy(tmp.begin(),tmp.end(),d);continue;
            }
        }
        closure(d,n,adj,off,edges,H,active,single);
    }
    ll split=INF;
    for(int a=mask;;a=(a-1)&mask){
        split=min(split,dp[a*n]+dp[(mask^a)*n+right]);if(!a)break;
    }
    A out={dp[(mask|bit)*n],dp[mask*n],dp[mask*n+right],split,k?dp[mask*n+t[0]]:0};
    if(!both)out[0]=max(out[1],out[2]);
    if(memo&&!both)memo->swap(dp);
    return out;
}
int main(){
    int n=rd(),m=rd(),v=rd(),k=rd();
    vector<int> u(v),offset(v),where(n),req;
    vector<vector<array<int,3>>> edges(v);
    vector<vector<int>> t(v);
    for(int i=0,s=0;i<v;++i){
        u[i]=rd();offset[i]=s;fill_n(where.data()+s,u[i],i);s+=u[i];
    }
    vector<int> bridge(v);
    for(int i=0;i<m;++i) {
        int a=rd()-1,b=rd()-1,w=rd(),g=where[a],h=where[b];
        if(g==h)edges[g].push_back({a-offset[g],b-offset[g],w});
        else {
            if((g+1)%v!=h)swap(g,h);
            bridge[g]=w;
        }
    }
    for(int i=0;i<k;++i){int x=rd()-1,g=where[x];t[g].push_back(x-offset[g]);}
    vector<A> dp(v);
    vector<ll> s(v+1);
    vector<vector<ll>> memo(v);
    int lazy=0;
    for(int i=0;i<v;++i)if(!t[i].empty())req.push_back(i);
    for(int i=0;i<v;++i) {
        if(u[i]>40){
            for(auto &a:edges[i])if(a[0]>a[1])swap(a[0],a[1]);
            sort(edges[i].begin(),edges[i].end());
        }
        bool defer=req.size()>1&&u[i]>=900&&t[i].size()>=6&&
            find(t[i].begin(),t[i].end(),u[i]-1)==t[i].end();
        dp[i]=solve(u[i],t[i],edges[i],!defer&&(req.size()!=1||t[i].empty()),defer?&memo[i]:nullptr);
        lazy+=defer;
    }
    ll ans=INF;
    for(;;) {
        for(int i=0;i<v;++i)s[i+1]=s[i]+bridge[i]+dp[i][0];
        if(req.size()==1){
            int j=req[0];ans=min(dp[j][4],s[v]-dp[j][0]+dp[j][3]);
            break;
        }
        ans=INF;
        int a0=-1,b0=-1,bestUnknown=INT_MAX;
        auto candidate=[&](ll cost,int a,int b) {
            int k=lazy-(a>=0&&!memo[a].empty())-(b>=0&&!memo[b].empty());
            if(cost<ans || (cost==ans&&k<bestUnknown)){
                ans=cost;a0=a;b0=b;bestUnknown=k;
            }
        };
        for(int j:req)candidate(s[v]-dp[j][0]+dp[j][3],j,-1);
        for(size_t i=0;i<req.size();++i){
            int a=req[i],b=req[(i+1)%req.size()];
            ll omit=s[b]-s[a]+(a>b?s[v]:0);
            candidate(s[v]-omit + dp[a][1] + dp[b][2]-dp[b][0],a,b);
        }
        if(!bestUnknown)break;
        for(int i:req)if(i!=a0&&i!=b0&&!memo[i].empty()){
            dp[i]=solve(u[i],t[i],edges[i],true,&memo[i]);
            --lazy;
            break;
        }
    }
    printf("%lld\n",ans);
}
