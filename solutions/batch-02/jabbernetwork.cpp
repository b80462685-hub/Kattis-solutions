#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int N=2008,M=20008;
static int n,aa[N],bb[N],pa[N],mark[N],at[N],deg[N];
static uint16_t chd[N][4],ord[N+4],sa[N+4],sb[N+4],aw[N],bw[N];
static int tag[N],topo[N],steps;
static uint64_t legal[(N+63)/64];
static uint64_t tr[M],table[160][8][256];
static ll w[N],raw[N],load[N],downs[N],ups[N];
static int up[11][N],depth[N],pe[N],anc[N],block[160],nb,bitLen;
static uint64_t memory[N][160],*bits[N];
static vector<int> incidence[N];
static int gi[20],gj[20],gw[20],ng,activeTransfers;
static uint64_t gs[20],ge[20];
static bool shortMode,bitMode,tableMode;
static char ib[1<<16],ob[N*12];
static unsigned ip,ie,op;
static inline unsigned gc(){
    if(ip==ie){ie=fread(ib,1,sizeof ib,stdin);ip=0;}
    return ip==ie?0:(unsigned char)ib[ip++];
}
static inline int rd(){
    unsigned c=gc(),x=0;
    while(c<=32 && c)c=gc();
    for(;c>32;c=gc())x=10*x+c-'0';
    return x;
}
static inline void pr(int x,char c){
    char s[8];int j=0;
    do{s[j++]=char('0'+x%10);x/=10;}while(x);
    while(j)ob[op++]=s[--j];
    ob[op++]=c;
}
static inline void erase(int u,int v){
    auto p=chd[u];int k=--p[3];
    for(int i=0;i<k;++i)if(p[i]==v){p[i]=p[k];return;}
}
static inline void add(int u,int v){
    auto p=chd[u];p[p[3]++]=v;pa[v]=u;
}
static inline void advance(uint16_t* a,int &i,int &r){
    int u=a[i++];auto p=chd[u];
    memcpy(a+r,p,8);r+=p[3];
}
static inline void update_legal(int u){
    uint64_t b=1ULL<<(u&63);
    if(deg[u]<3)legal[u/64]|=b;
    else legal[u/64]&=~b;
}
static int ans;
static ll low;
static void optimal(int u,int from,ll cost,ll total){
    if(cost>low)return;
    if(deg[u]<3 && (cost<low || u<ans))low=cost,ans=u;
    int p=pa[u];
    if(p && p!=from)optimal(p,u,cost+2*w[u]-total,total);
    auto c=chd[u];
    for(int i=0;i<c[3];++i){
        int v=c[i];if(v!=from)optimal(v,u,cost+total-2*w[v],total);
    }
}
static inline int finish(int a,ll total){
    if(deg[a]<3 && (total&1))return a;
    ans=N;low=LLONG_MAX;
    optimal(a,0,0,total);
    return ans;
}
static int closest(int u){
    if(deg[u]<3)return u;
    ord[0]=u;topo[0]=0;
    int a=N,i=0,r=1;
    while(a==N){
        int e=r;
        for(;i<e;++i){
            u=ord[i];
            if(deg[u]<3)a=min(a,u);
            else{
                int p=pa[u];
                if(p && p!=topo[i])topo[r]=u,ord[r++]=p;
                auto c=chd[u];
                for(int j=0;j<c[3];++j){
                    int v=c[j];if(v!=topo[i])topo[r]=u,ord[r++]=v;
                }
            }
        }
    }
    return a;
}
static inline int best(int root,const uint16_t* pt,int np,ll total){
    if(np==1)return closest(pt[0]);
    int r=0;
    int s=++steps;
    tag[root]=s;
    for(int i=0;i<np;++i){
        int u=pt[i];
        if(tag[u]==s)continue;
        int l=r;
        do{
            topo[r++]=u;tag[u]=s;u=pa[u];
        }while(tag[u]!=s);
        reverse(topo+l,topo+r);
    }
    ll h=total/2;
    int a=0;
    for(int i=r-1;i>=0;--i){
        int u=topo[i];ll x=w[u];w[pa[u]]+=x;
        if(!a && x>h)a=u;
    }
    if(!a)a=root;
    if(deg[a]<3 && (total&1))return a;
    ans=N;low=LLONG_MAX;
    optimal(a,0,0,total);
    return ans;
}
// Sparse engine: discover only the smaller side of a cut, then accumulate
// subtree masses on the ancestor union of the positive-weight vertices.
static void diffuse(int rt){
    for(int i=1;i<=n;++i)update_legal(i);
    for(int i=1;i<n;++i){
        int u=aa[i],v=bb[i];
        if(pa[u]==v)swap(u,v);
        erase(u,v);pa[v]=0;--deg[u];--deg[v];
        update_legal(u);update_legal(v);
        int j=0,k=0,r=1,t=1;
        sa[0]=v;sb[0]=rt;
        while(j<r && k<t){
            advance(sa,j,r);advance(sb,k,t);
        }
        auto ord=j==r?sa:sb;
        int sz=j==r?r:t;
        int xroot=j==r?v:rt,yroot=j==r?rt:v;
        int x=N;
        for(int p=0;p<sz;++p){
            int z=ord[p];mark[z]=i;
            if(deg[z]<3)x=min(x,z);
        }
        int nx=0,ny=0;
        ll total=0;
        memset(w,0,(n+1)*sizeof(ll));
        for(int j=0;j<sz;++j){
            int x=ord[j];ll s=0;
            for(int k=at[x];k<at[x+1];++k){
                auto z=tr[k];unsigned y=z;
                if(mark[y]!=i && z>>32){
                    ll a=z>>32;
                    if(!w[y])bw[ny++]=y;
                    s+=a;w[y]+=a;
                }
            }
            if(s)w[x]=s,aw[nx++]=x,total+=s;
        }
        int y=N;
        if(total){
            x=best(xroot,aw,nx,total);y=best(yroot,bw,ny,total);
        }else{
            for(int b=0;b<=(n/64) && y==N;++b){
                for(auto z=legal[b];z;z&=z-1){
                    int p=64*b+countr_zero(z);
                    if(mark[p]!=i){y=p;break;}
                }
            }
        }
        if(xroot==v)v=x,u=y;
        else u=x,v=y;
        int p=pa[v],child=v;
        while(p){
            int next=pa[p];erase(p,child);add(child,p);child=p;p=next;
        }
        add(u,v);++deg[u];++deg[v];update_legal(u);update_legal(v);
        if(u>v)swap(u,v);
        pr(u,' ');pr(v,'\n');
    }
    fwrite(ob,1,op,stdout);
}

static inline int common(int a,int b,int stamp){
    int sa=stamp*2,sb=sa+1;
    while(true){
        if(a){
            if(anc[a]==sb)return a;
            anc[a]=sa;a=pa[a];
        }
        if(b){
            if(anc[b]==sa)return b;
            anc[b]=sb;b=pa[b];
        }
    }
}
// A cross-demand toggles usage of each edge on a moved attachment path.
static inline void transfer(int f,int e){
    if(!bitMode || !f)return;
    if(f<=e){
        if(!shortMode)return;
        if(++activeTransfers>16000){shortMode=false;return;}
    }
    auto x=bits[f],y=bits[e];
    if(2*nb>bitLen){
        for(int j=0;j<bitLen;++j)x[j]^=y[j];
    }else{
        for(int t=0;t<nb;++t){
            int j=block[t];x[j]^=y[j];
        }
    }
}
static inline int outgoing(int u,int v,ll cut,ll &mass){
    // After cutting uv, the flow toward any other branch equals the turn
    // flow between that branch and uv in the current degree-three tree.
    ll f[3];int loc[3],k=0;
    int p=pa[u];
    if(p && p!=v)f[k]=load[u]-ups[u],loc[k++]=p;
    auto c=chd[u];
    for(int i=0;i<c[3];++i){
        int x=c[i];if(x!=v)f[k]=load[x]-downs[x],loc[k++]=x;
    }
    if(!k)return u;
    ll fe=cut-(p==v?ups[u]:downs[v]);
    ll twice=k==1?2*fe:fe+abs(f[0]-f[1]);
    if(twice<cut)return u;
    if(twice==cut)return 0;
    mass=twice/2;
    return loc[k==1 || f[0]>f[1]?0:1];
}
#ifdef __x86_64__
__attribute__((target("popcnt")))
#endif
static ll intersectionFast(int a,int b){
    auto x=bits[a],y=bits[b];
    ll sum=0;
    for(int t=0;t<ng;++t){
        int l=gi[t],r=gj[t];
        uint64_t z=(x[l]&y[l])&gs[t];
        int c=0;
        if(l==r)c=__builtin_popcountll(z&ge[t]);
        else{
            c=__builtin_popcountll(z)+__builtin_popcountll((x[r]&y[r])&ge[t]);
            for(int j=l+1;j<r;++j)c+=__builtin_popcountll(x[j]&y[j]);
        }
        sum+=ll(c)*gw[t];
    }
    return sum;
}
static bool useFast;
static ll intersection(int a,int b){
    if(tableMode){
        auto x=bits[a],y=bits[b];ll total=0;
        for(int j=0;j<bitLen;++j){
            uint64_t m=x[j]&y[j];
            if(!m)continue;
            auto p=table[j];
            total+=p[0][m&255]+p[1][m>>8&255]+p[2][m>>16&255]+p[3][m>>24&255]
                 +p[4][m>>32&255]+p[5][m>>40&255]+p[6][m>>48&255]+p[7][m>>56];
        }
        return total;
    }
    if(useFast)return intersectionFast(a,b);
    auto x=bits[a],y=bits[b];
    ll sum=0;
    for(int t=0;t<ng;++t){
        int l=gi[t],r=gj[t],c=0;
        for(int j=l;j<=r;++j){
            uint64_t z=x[j]&y[j];
            if(j==l)z&=gs[t];
            if(j==r)z&=ge[t];
            c+=popcount(z);
        }
        sum+=ll(c)*gw[t];
    }
    return sum;
}
static int toward[N];
static ll flow[N];
template<class F> static inline void adjacent(int u,F f){
    if(pa[u])f(pa[u]);
    auto c=chd[u];
    for(int j=0;j<c[3];++j)f(c[j]);
}
static inline ll across(int e,int u,int v){
    return intersection(e,pe[pa[u]==v?u:v]);
}
// An exact bounded probe. Walk to a median, then expand in order of cost
// until the smallest legal optimum (including ties) is certified. Zero
// means use the full weighted reroot fallback; no speculative link is made.
static int local(int u,int banned,int first,int e,ll total,ll firstMass){
    toward[u]=0;
    if(first==u)return u;
    int x=u,steps=0;
    if(first)toward[first]=u,flow[first]=firstMass,x=first;
    while(true){
        int next=0;
        if(x!=u){
            adjacent(x,[&](int y){
                if(y==toward[x])return;
                ll w=across(e,x,y);
                if(2*w>total)next=y,toward[y]=x,flow[y]=w;
            });
        }
        if(!next)break;
        if(++steps==5)return 0;
        x=next;
    }
    int pu[40],pr[40],len=1,best=N;
    ll dist[40],bestCost=LLONG_MAX;
    pu[0]=x;pr[0]=0;dist[0]=0;
    for(int iteration=0;iteration<10;++iteration){
        if(!len)return best==N?0:best;
        int k=0;
        for(int j=1;j<len;++j)
            if(dist[j]<dist[k] || (dist[j]==dist[k] && pu[j]<pu[k]))k=j;
        int now=pu[k],prev=pr[k];ll cost=dist[k];
        if(cost>bestCost)return best;
        pu[k]=pu[--len];pr[k]=pr[len];dist[k]=dist[len];
        if(deg[now]-(now==u)<3 && (cost<bestCost || now<best))best=now,bestCost=cost;
        adjacent(now,[&](int y){
            if(y==prev || (now==u && y==banned))return;
            ll w;
            if(y==toward[now])w=total-flow[now];
            else w=across(e,now,y),toward[y]=now,flow[y]=w;
            ll nc=cost+total-2*w;
            if(nc<=bestCost)pu[len]=y,pr[len]=now,dist[len++]=nc;
        });
    }
    return 0;
}
static inline int lift(int u,int d){
    for(int j=0;d;++j,d>>=1)if(d&1)u=up[j][u];
    return u;
}
int main(){
    n=rd();int rt=1;
    for(int i=1;i<n;++i){
        int u=aa[i]=rd(),v=bb[i]=rd();
        chd[u][chd[u][3]++]=v;chd[v][chd[v][3]++]=u;
        ++deg[u];++deg[v];
    }
    int d=0;
    static int aa2[M/2],bb2[M/2],ww[M/2],perm[M/2];
    int original=rd();
    for(int i=0;i<original;++i){
        int a=rd(),b=rd(),z=rd();
        if(a!=b && z)aa2[d]=a,bb2[d]=b,ww[d++]=z,++at[a+1],++at[b+1];
    }
    if(d){
        iota(perm,perm+d,0);
        sort(perm,perm+d,[&](int a,int b){return ww[a]<ww[b];});
        int t=0;
        while(t<d && ng<17){
            int s=t,g=ww[perm[t]];
            while(t<d && ww[perm[t]]==g)++t;
            gi[ng]=s>>6;gj[ng]=(t-1)>>6;gw[ng]=g;
            gs[ng]=~uint64_t(0)<<(s&63);
            ge[ng]=~uint64_t(0)>>(63-((t-1)&63));
            ++ng;
        }
        shortMode=ng<=16;
        if(!shortMode)iota(perm,perm+d,0);
    }
    bitLen=(d+63)/64;
    static int ptr[N];
    for(int u=1;u<=n;++u)at[u+1]+=at[u],ptr[u]=at[u];
    for(int j=0;j<d;++j){
        int a=aa2[j],b=bb2[j];auto z=uint64_t(ww[j])<<32;
        tr[ptr[a]++]=z|b;tr[ptr[b]++]=z|a;
    }
    auto ownRaw=[&](int x,int i){
        ll z=0;auto m=bits[i];
        for(int b:incidence[x])if(m[b>>6]>>(b&63)&1)z+=ww[perm[b]];
        return z;
    };
    int t=0;ord[t++]=rt;
    for(int i=0;i<t;++i){
        int u=ord[i];if(pa[u])erase(u,pa[u]);
        auto p=chd[u];
        for(int j=0;j<p[3];++j)pa[ord[t++]=p[j]]=u;
    }
    for(int j=1;j<n;++j){
        int u=aa[j],v=bb[j];if(pa[u]==v)swap(u,v);pe[v]=j;
    }
    for(int i=1;i<t;++i){int u=ord[i];depth[u]=depth[pa[u]]+1;up[0][u]=pa[u];}
    for(int j=1;j<11;++j)for(int u=1;u<=n;++u)up[j][u]=up[j-1][up[j-1][u]];
    ll localWeight=0,allWeight=0;int localCount=0;
    for(int i=0;i<d;++i){
        int u=aa2[i],v=bb2[i],weight=ww[i];
        if(u==v)continue;
        load[u]+=weight;load[v]+=weight;
        int a=u,b=v;
        if(depth[a]<depth[b])swap(a,b);
        a=lift(a,depth[a]-depth[b]);
        if(a!=b){
            for(int j=10;j>=0;--j)if(up[j][a]!=up[j][b])a=up[j][a],b=up[j][b];
            a=pa[a];
        }
        load[a]-=2LL*weight;
        allWeight+=weight;
        if(depth[u]+depth[v]-2*depth[a]<=8)localWeight+=weight,++localCount;
        if(a==u)downs[lift(v,depth[v]-depth[u]-1)]+=weight;
        else ups[u]+=weight;
        if(a==v)downs[lift(u,depth[u]-depth[v]-1)]+=weight;
        else ups[v]+=weight;
    }
    int height=*max_element(depth+1,depth+n+1);
    bitMode=d && (localWeight*5>allWeight*4 ||
                   (height>=64 && (localCount*8>d || localWeight*4>allWeight)));
    if(!bitMode){diffuse(rt);return 0;}
    tableMode=!shortMode;
    shortMode=bitMode && (shortMode || tableMode);
    if(bitMode){
        if(shortMode){
#ifdef __x86_64__
            useFast=__builtin_cpu_supports("popcnt");
#endif
            for(int j=0;j<d;++j){
                incidence[aa2[perm[j]]].push_back(j);
                incidence[bb2[perm[j]]].push_back(j);
            }
        }
        for(int j=0;j<d;++j){
            auto mask=1ULL<<(j&63);
            memory[aa2[perm[j]]][j>>6]^=mask;
            memory[bb2[perm[j]]][j>>6]^=mask;
        }
        if(tableMode){
            for(int j=0;j<bitLen*8;++j){
                auto p=table[j/8][j%8];
                for(int m=1;m<256;++m){
                    int id=j*8+countr_zero(unsigned(m));
                    p[m]=p[m&(m-1)]+(id<d?ww[perm[id]]:0);
                }
            }
        }
        for(int i=t-1;i>0;--i){
            int x=ord[i];auto y=memory[pa[x]];
            for(int j=0;j<bitLen;++j)y[j]^=memory[x][j];
        }
        for(int x=1;x<=n;++x)if(pe[x])bits[pe[x]]=memory[x];
    }
    for(int i=t-1;i>0;--i){int u=ord[i];load[pa[u]]+=load[u];}
    for(int i=1;i<=n;++i)update_legal(i);
    for(int i=1;i<n;++i){
        int u=aa[i],v=bb[i];
        if(pa[u]==v)swap(u,v);
        ll cut=load[v];
        ll massU=0,massV=0;
        int nextU=cut?outgoing(u,v,cut,massU):0,nextV=cut?outgoing(v,u,cut,massV):0;
        bool stayU=nextU==u,stayV=nextV==v;
        if(stayU && stayV){
            int a=aa[i],b=bb[i];if(a>b)swap(a,b);pr(a,' ');pr(b,'\n');
            continue;
        }
        int fastU=0,fastV=0;
        if(cut && shortMode){
            fastU=local(u,v,nextU,i,cut,massU);
            if(fastU)fastV=local(v,u,nextV,i,cut,massV);
        }
        bool fast=fastV!=0;
        int oldU=u,oldV=v;
        erase(u,v);pa[v]=0;--deg[u];--deg[v];
        update_legal(u);update_legal(v);
        nb=0;
        if(!cut){
            int j=0,k=0,r=1,t=1;
            sa[0]=v;sb[0]=rt;
            while(j<r && k<t){
                advance(sa,j,r);advance(sb,k,t);
            }
            auto seq=j==r?sa:sb;
            int sz=j==r?r:t;
            int x=N,y=N;
            for(int p=0;p<sz;++p){
                int z=seq[p];mark[z]=i;
                if(deg[z]<3)x=min(x,z);
            }
            for(int b=0;b<=(n/64) && y==N;++b){
                for(auto z=legal[b];z;z&=z-1){
                    int p=64*b+countr_zero(z);
                    if(mark[p]!=i){y=p;break;}
                }
            }
            if(j==r)u=y,v=x;else u=x,v=y;
        }else if(fast){
            u=fastU;v=fastV;
            raw[u]=ownRaw(u,i);raw[v]=ownRaw(v,i);
            for(int j=0;j<bitLen;++j)if(bits[i][j])block[nb++]=j;
            for(int x=u;x!=oldU;){
                int y=toward[x];raw[y]=ownRaw(y,i);
                int p=pa[x]==y?x:y;
                transfer(pe[p],i);
                load[p]+=cut-2*flow[x];
                if(p==x){downs[p]+=raw[y];ups[p]-=raw[x];}
                else{downs[p]-=raw[x];ups[p]+=raw[y];}
                x=y;
            }
            for(int x=v;x!=oldV;x=toward[x]){
                w[x]=flow[x];raw[toward[x]]=ownRaw(toward[x],i);
            }
        }else{
            memset(w,0,(n+1)*sizeof(ll));memset(raw,0,(n+1)*sizeof(ll));
            int np=0;
            ll check=0;
            for(int j=0;j<bitLen;++j){
                auto z=bits[i][j];if(!z)continue;
                block[nb++]=j;
                for(;z;z&=z-1){
                    int id=perm[64*j+countr_zero(z)];
                    int a=aa2[id],b=bb2[id],weight=ww[id];
                    if(!w[a])aw[np++]=a;
                    if(!w[b])aw[np++]=b;
                    w[a]+=weight;w[b]+=weight;check+=weight;
                }
            }
            if(check!=cut)abort();
            memcpy(raw,w,(n+1)*sizeof(ll));
            int r=0,stamp=2*i;
            tag[v]=stamp;tag[rt]=stamp+1;
            for(int j=0;j<np;++j){
                int x=aw[j],s=r;
                while((tag[x]>>1)!=i){topo[r++]=x;x=pa[x];}
                int t=tag[x];
                for(int l=s;l<r;++l)tag[topo[l]]=t;
                reverse(topo+s,topo+r);
            }
            int rootV=v,rootU=rt;
            bool needV=!stayV,needU=!stayU;
            ll half=cut/2;
            for(int j=r-1;j>=0;--j){
                int x=topo[j];ll z=w[x];w[pa[x]]+=z;
                if(z>half){
                    if(tag[x]&1){if(needU)rootU=x,needU=false;}
                    else if(needV)rootV=x,needV=false;
                }
            }
            if(!stayV)v=finish(rootV,cut);
            if(!stayU)u=finish(rootU,cut);
            if(u!=oldU){
                int mid=common(u,oldU,i);
                for(int p=oldU;p!=mid;p=pa[p]){
                    transfer(pe[p],i);
                    load[p]-=cut-2*w[p];downs[p]-=raw[pa[p]];ups[p]+=raw[p];
                }
                for(int p=u;p!=mid;p=pa[p]){
                    transfer(pe[p],i);
                    load[p]+=cut-2*w[p];downs[p]+=raw[pa[p]];ups[p]-=raw[p];
                }
            }
        }
        int p=pa[v],child=v;
        ll prev=load[v],prevDown=downs[v],prevUp=ups[v];int prevId=pe[v];
        while(p){
            int next=pa[p],nextId=pe[p];ll nextLoad=load[p],nextDown=downs[p],nextUp=ups[p];
            if(cut)transfer(prevId,i);
            pe[p]=prevId;prevId=nextId;
            load[p]=prev+(cut?cut-2*w[child]:0);
            downs[p]=prevUp-(cut?raw[child]:0);
            ups[p]=prevDown+(cut?raw[p]:0);
            prev=nextLoad;prevDown=nextDown;prevUp=nextUp;
            erase(p,child);add(child,p);child=p;p=next;
        }
        pe[v]=i;load[v]=cut;downs[v]=cut?raw[u]:0;ups[v]=cut?raw[v]:0;
        add(u,v);++deg[u];++deg[v];update_legal(u);update_legal(v);
        if(u>v)swap(u,v);
        pr(u,' ');pr(v,'\n');
    }
    fwrite(ob,1,op,stdout);
}
