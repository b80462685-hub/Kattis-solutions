// Exact Delivery Delays. The block-cut tree and certified BFS separators
// localize consecutive route distances; a monotone deque handles deadlines.
#include <bits/stdc++.h>
#if defined(__x86_64__) && !defined(DD_SCALAR)
#include <immintrin.h>
#endif
using namespace std;
using L=int64_t;
using U=uint64_t;
constexpr int N=1005,E=10010,T=2010,K=1005,SHIFT=10;
constexpr L INF=(1ll<<60);
static unsigned char ib[220000],*ip;
static int n,m,k,par[N],dsz[N],ren[N],loc[K],s[K],t[K];
static vector<array<int,3>> eg;
static int adjp[N+1],ev[E],ew[E],eid[E],A[E],B[E],W[E],eblock[E];
static int tb[T],stamp[N],bcnt,df[N],low[N],stk[E],sp,timer;
static vector<int> bt[T];
static int bp[12][T],blev[T],bq[T],bo;
static int tp[11][N],tlev[N];
static L td[N],pdist[65][N],landNear[N];
static L pref[K],offset[K],hs[11][K],returned[K],qcost[K];
static int qid[K],ql,qr;
static L extra[K],inter[K];
static int forwardTag[N],reverseTag[N],qstamp;
static L dfwd[N],drev[N];
static U heapA[E+32],heapB[E+32];
static int ha,hb,landCount;
static inline int rd(){
    while(*ip<=32)++ip;
    int x=*ip++-'0';
    while(*ip>32)x=10*x+*ip++-'0';
    return x;
}
static void initDsu(int n){
    for(int i=1;i<=n;++i)par[i]=i,dsz[i]=1;
}
static inline int find(int a){
    while(par[a]!=a){par[a]=par[par[a]];a=par[a];}
    return a;
}
static inline bool join(int a,int b){
    a=find(a);b=find(b);if(a==b)return false;
    if(dsz[a]<dsz[b])swap(a,b);
    dsz[a]+=dsz[b];par[b]=a;return true;
}
static inline void put(U* q,int& n,U v){
    int i=++n;
    while(i>1 && q[(i+2)/4]>v){q[i]=q[(i+2)/4];i=(i+2)/4;}
    q[i]=v;
}
static inline U pop(U* q,int& n){
    U r=q[1],v=q[n--];int i=1,j=2;
    while(j+3<=n){
        int k=q[j]<q[j+1]?j:j+1,l=q[j+2]<q[j+3]?j+2:j+3;
        j=q[k]<q[l]?k:l;
        if(q[j]>=v){q[i]=v;return r;}
        q[i]=q[j];i=j;j=i*4-2;
    }
    if(j<=n){
        int k=j;for(int u=j+1;u<=n;++u)if(q[u]<q[k])k=u;
        if(q[k]<v){q[i]=q[k];i=k;}
    }
    q[i]=v;return r;
}
static void build(const vector<array<int,3>>& edges){
    memset(adjp,0,sizeof adjp);
    for(const auto &[u,v,w]:edges){++adjp[u+1];++adjp[v+1];}
    for(int i=1;i<=n+1;++i)adjp[i]+=adjp[i-1];
    static int c[N+1];memcpy(c,adjp,sizeof c);
    int id=0;
    for(const auto &[u,v,w]:edges){
        A[id]=u;B[id]=v;W[id]=w;
        int a=c[u]++,b=c[v]++;
        ev[a]=v;ev[b]=u;ew[a]=ew[b]=w;eid[a]=eid[b]=id;
        ++id;
    }
}
static void compact(){
    int nn=0;
    for(int i=1;i<=n;++i){int u=find(i);if(!ren[u])ren[u]=++nn;}
    for(int i=1;i<=n;++i)ren[i]=ren[find(i)];
    n=nn;
    int out=0;
    for(auto &e:eg){
        int u=ren[e[0]],v=ren[e[1]];if(u==v)continue;
        if(u>v)swap(u,v);eg[out++]={u,v,e[2]};
    }
    eg.resize(out);
    sort(eg.begin(),eg.end());
    out=0;
    for(auto e:eg)
        if(!out || eg[out-1][0]!=e[0] || eg[out-1][1]!=e[1])eg[out++]=e;
    eg.resize(out);
}
static int treeLca(int u,int v){
    if(tlev[u]<tlev[v])swap(u,v);
    unsigned g=tlev[u]-tlev[v];
    while(g){int j=countr_zero(g);g&=g-1;u=tp[j][u];}
    if(u==v)return u;
    for(int j=10;j>=0;--j)if(tp[j][u]!=tp[j][v])u=tp[j][u],v=tp[j][v];
    return tp[0][u];
}
static L treeDist(int u,int v){return td[u]+td[v]-2*td[treeLca(u,v)];}
static bool reduceMst(int root){
    vector<array<int,3>> tr,oth;
    initDsu(n);tr.reserve(n);oth.reserve(eg.size());
    sort(eg.begin(),eg.end(),[](auto a,auto b){return a[2]<b[2];});
    for(auto e:eg)(join(e[0],e[1])?tr:oth).push_back(e);
    build(tr);
    int r=1;bq[0]=root;
    for(int i=0;i<r;++i){
        int u=bq[i];
        for(int p=adjp[u];p<adjp[u+1];++p){
            int v=ev[p];if(v==tp[0][u])continue;
            tp[0][v]=u;tlev[v]=tlev[u]+1;td[v]=td[u]+ew[p];bq[r++]=v;
        }
    }
    for(int j=1;j<=10;++j)for(int i=1;i<=n;++i)tp[j][i]=tp[j-1][tp[j-1][i]];
    for(auto e:oth)if(treeDist(e[0],e[1])>e[2])tr.push_back(e);
    bool tree=tr.size()==size_t(n-1);
    if(!tree){eg.swap(tr);sort(eg.begin(),eg.end(),[](auto u,auto v){return u[2]<v[2];});build(eg);}
    return tree;
}
static void tarjan(int u,int from){
    df[u]=low[u]=++timer;
    for(int e=adjp[u];e<adjp[u+1];++e){
        int id=eid[e],v=ev[e];if(id==from)continue;
        if(!df[v]){
            stk[sp++]=id;tarjan(v,id);low[u]=min(low[u],low[v]);
            if(low[v]>=df[u]){
                int b=++bcnt,z;
                do{
                    z=stk[--sp];eblock[z]=b;
                    int x=A[z],y=B[z];
                    if(stamp[x]!=b){stamp[x]=b;bt[x].push_back(b);bt[b].push_back(x);}
                    if(stamp[y]!=b){stamp[y]=b;bt[y].push_back(b);bt[b].push_back(y);}
                }while(z!=id);
            }
        }else if(df[v]<df[u]){
            stk[sp++]=id;low[u]=min(low[u],df[v]);
        }
    }
}
static int climb(int u,unsigned len){
    while(len){int j=countr_zero(len);len&=len-1;u=bp[j][u];}
    return u;
}
static int blockLca(int u,int v){
    if(blev[u]<blev[v])swap(u,v);
    u=climb(u,blev[u]-blev[v]);
    if(u==v)return u;
    for(int j=11;j>=0;--j)if(bp[j][u]!=bp[j][v])u=bp[j][u],v=bp[j][v];
    return bp[0][u];
}
static void layoutBlock(int root){
    bcnt=n;tarjan(root,-1);
    bo=1;bq[0]=root;
    for(int j=0;j<bo;++j){
        int u=bq[j];for(int v:bt[u])if(v!=bp[0][u])bp[0][v]=u,blev[v]=blev[u]+1,bq[bo++]=v;
    }
    for(int j=1;j<12;++j)for(int i=1;i<=bcnt;++i)bp[j][i]=bp[j-1][bp[j-1][i]];
}
static void dijkstra(int s,L* d){
    fill(d+1,d+n+1,INF);
    ha=0;d[s]=0;put(heapA,ha,s);
    while(ha){
        U z=pop(heapA,ha);int u=z&1023;L dist=z>>SHIFT;
        if(d[u]!=dist)continue;
        for(int i=adjp[u];i<adjp[u+1];++i){
            int v=ev[i];L x=dist+ew[i];if(x<d[v])d[v]=x,put(heapA,ha,(U(x)<<SHIFT)|v);
        }
    }
}
static inline L query(int s,int t,int block){
    if(s==t)return 0;
    if(bt[block].size()==2){
        for(int i=adjp[s];i<adjp[s+1];++i)if(ev[i]==t)return ew[i];
    }
    L best=treeDist(s,t),lower=0;int b=0,bs=0,bt=0;
    for(int j=0;j<landCount;++j){
        L a=pdist[j][s],c=pdist[j][t],l=abs(a-c);
        best=min(best,a+c);
        if(a<pdist[bs][s])bs=j;
        if(c<pdist[bt][t])bt=j;
        if(l>lower)lower=l,b=j;
    }
    if(lower==best)return best;
    const L* H=pdist[b];
    L source=H[s],target=H[t];
    int dir=source<target?-1:1;
    L goal=best-lower;
    int tag=++qstamp;
    forwardTag[s]=reverseTag[t]=tag;dfwd[s]=drev[t]=0;
    ha=hb=0;put(heapA,ha,s);put(heapB,hb,t);
    int turns=0;
    while(ha && hb){
        auto lo=heapA[1]>>SHIFT,hi=heapB[1]>>SHIFT;
        if(L(lo+hi)>=goal)break;
        bool f=ha<hb || (ha==hb && !(turns++&1));
        U* h=f?heapA:heapB;int &hn=f?ha:hb;
        L* d=f?dfwd:drev,*d2=f?drev:dfwd;
        int* seen=f?forwardTag:reverseTag,*seen2=f?reverseTag:forwardTag;
        U z=pop(h,hn);int u=z&1023;L w=z>>SHIFT;
        L off=f?dir*(H[u]-source):dir*(target-H[u]);
        L raw=w-off;
        if(d[u]!=raw)continue;
        const L* H2=pdist[f?bt:bs];const L* H3=pdist[f?bs:bt];
        L to2=H2[f?t:s],to3=H3[f?t:s];
        if(raw+max(abs(H2[u]-to2),abs(H3[u]-to3))>=best)continue;
        for(int i=adjp[u];i<adjp[u+1];++i){
            L x=raw+ew[i];if(x>=best)break;
            if(eblock[eid[i]]!=block)continue;
            int v=ev[i];
            if(seen[v]==tag && d[v]<=x)continue;
            if(seen2[v]==tag && x+d2[v]<best){best=x+d2[v];goal=best-lower;}
            L key=x+(f?dir*(H[v]-source):dir*(target-H[v]));
            if(key<goal && x+abs(H[v]-(f?target:source))<best){
                if(x+max(abs(H2[v]-to2),abs(H3[v]-to3))>=best)continue;
                seen[v]=tag;d[v]=x;
                put(h,hn,(U(key)<<SHIFT)|v);
            }
        }
    }
    return best;
}
alignas(64) static U nearBit[N][16],maskBit[T][16];
static int sameWeight=0;
static bool vectorOk=false;
static void buildBits(){
    for(const auto &[u,v,w]:eg){nearBit[u][v>>6]|=1ull<<(v&63);nearBit[v][u>>6]|=1ull<<(u&63);}
    for(int b=n+1;b<=bcnt;++b)for(int v:bt[b])maskBit[b][v>>6]|=1ull<<(v&63);
}
static int hopsScalar(int a,int b,int block){
    U F[2][16]{},S[2][16]{};
    F[0][a>>6]=S[0][a>>6]=1ull<<(a&63);
    F[1][b>>6]=S[1][b>>6]=1ull<<(b&63);
    int size[2]={1,1};
    for(int depth=1;;++depth){
        int i=size[0]<=size[1]?0:1;
        U nxt[16]{};
        for(int p=0;p<16;++p){
            U m=F[i][p];
            while(m){
                int v=p*64+countr_zero(m);m&=m-1;
                for(int q=0;q<16;++q)nxt[q]|=nearBit[v][q];
            }
        }
        size[i]=0;
        for(int q=0;q<16;++q){
            U u=nxt[q]&maskBit[block][q]&~S[i][q];
            if(u&S[i^1][q])return depth;
            F[i][q]=u;S[i][q]|=u;size[i]+=popcount(u);
        }
    }
}
#if defined(__x86_64__) && !defined(DD_SCALAR)
__attribute__((target("avx512f,popcnt")))
static int hopsWide(int a,int b,int block){
    alignas(64) U F[2][16]{};
    F[0][a>>6]=1ull<<(a&63); F[1][b>>6]=1ull<<(b&63);
    __m512i s00=_mm512_load_si512(F[0]),s01=_mm512_load_si512(F[0]+8);
    __m512i s10=_mm512_load_si512(F[1]),s11=_mm512_load_si512(F[1]+8);
    auto m0=_mm512_load_si512(maskBit[block]),m1=_mm512_load_si512(maskBit[block]+8);
    int sz0=1,sz1=1;
    for(int depth=1;;++depth){
        int i=sz0<=sz1?0:1;
        auto x=_mm512_setzero_si512(),y=x;
        for(int p=0;p<16;++p){
            U m=F[i][p];
            while(m){
                int v=p*64+countr_zero(m);m&=m-1;
                x=_mm512_or_si512(x,_mm512_load_si512(nearBit[v]));
                y=_mm512_or_si512(y,_mm512_load_si512(nearBit[v]+8));
            }
        }
        x=_mm512_and_si512(x,m0);y=_mm512_and_si512(y,m1);
        auto &a0=i?s10:s00,&a1=i?s11:s01;
        x=_mm512_andnot_si512(a0,x);y=_mm512_andnot_si512(a1,y);
        if(_mm512_test_epi64_mask(x,i?s00:s10)||_mm512_test_epi64_mask(y,i?s01:s11))return depth;
        a0=_mm512_or_si512(a0,x);a1=_mm512_or_si512(a1,y);
        _mm512_store_si512(F[i],x);_mm512_store_si512(F[i]+8,y);
        int sz=0;for(int j=0;j<16;++j)sz+=popcount(F[i][j]);
        (i?sz1:sz0)=sz;
    }
}
#endif
static L metricQuery(int u,int v,int b){
    if(!sameWeight || u==v || bt[b].size()==2)return query(u,v,b);
#if defined(__x86_64__) && !defined(DD_SCALAR)
    if(vectorOk)return L(hopsWide(u,v,b))*sameWeight;
#endif
    return L(hopsScalar(u,v,b))*sameWeight;
}
// A settled BFS layer is a separator: any path between endpoints
// on opposite sides of its depth must visit that layer.
static int layer[2][N],layerCount[2][N],which[N];
static bool covered[K];
static int layerFill(int root,int q){
    int* d=layer[q];fill(d+1,d+n+1,-1);
    int end=1;static int wave[N];wave[0]=root;d[root]=0;
    for(int i=0;i<end;++i){
        int u=wave[i];++layerCount[q][d[u]];
        for(int p=adjp[u];p<adjp[u+1];++p){
            int v=ev[p];if(d[v]<0)d[v]=d[u]+1,wave[end++]=v;
        }
    }
    return wave[end-1];
}
static inline bool crosses(int q,int level,int u,int v){
    int x=layer[q][u],y=layer[q][v];
    return min(x,y)<=level && level<=max(x,y);
}
static void separators(int root,const array<int,4>* req,int qn){
    int x=layerFill(root,0);
    if(layer[0][x]<12)return;
    layerFill(x,1);
    int budget=min(40,qn/8);
    which[root]=1;
    while(budget>0){
        int bq=-1,bh=-1,winner=0,count=1;
        for(int r=0;r<2;++r){
            int diff[N+1]{},sum=0;
            for(int j=0;j<qn;++j)if(!covered[j]){
                int a=layer[r][req[j][0]],b=layer[r][req[j][1]];
                if(a>b)swap(a,b);
                ++diff[a];--diff[b+1];
            }
            for(int j=0;j<n;++j){
                sum+=diff[j];int cost=layerCount[r][j];
                if(cost>0&&cost<=budget&&sum>=cost*5&&sum*count>winner*cost){
                    bq=r;bh=j;winner=sum;count=cost;
                }
            }
        }
        if(bq<0)break;
        for(int j=0;j<qn;++j)if(crosses(bq,bh,req[j][0],req[j][1]))covered[j]=true;
        for(int v=1;v<=n;++v)if(layer[bq][v]==bh && !which[v]){
            dijkstra(v,pdist[landCount++]);which[v]=1;--budget;
        }
    }
}
static vector<pair<int,L>> cycleCoord[T];
static L perimeter[T];
static void findCycles(){
    int c[T]={};
    for(size_t i=0;i<eg.size();++i)++c[eblock[i]];
    for(int b=n+1;b<=bcnt;++b)if(c[b]>=4 && c[b]==int(bt[b].size())){
        int u=bt[b][0],pr=0;L d=0;
        auto& cyc=cycleCoord[b];cyc.reserve(c[b]);
        for(int j=0;j<c[b];++j){
            cyc.emplace_back(u,d);
            for(int i=adjp[u];i<adjp[u+1];++i)if(eblock[eid[i]]==b && ev[i]!=pr){
                d+=ew[i];pr=u;u=ev[i];break;
            }
        }
        perimeter[b]=d;
        sort(cyc.begin(),cyc.end());
    }
}
static L onCycle(int b,int u,int v){
    const auto& t=cycleCoord[b];
    L x=lower_bound(t.begin(),t.end(),pair<int,L>{u,0})->second;
    L y=lower_bound(t.begin(),t.end(),pair<int,L>{v,0})->second;
    L d=abs(x-y);
    return min(d,perimeter[b]-d);
}
static void distances(int root){
    bool tree=reduceMst(root);
    for(int i=1;i<=k;++i)loc[i]=ren[loc[i]];
    if(tree){
        for(int i=1;i<=k;++i)offset[i]=td[loc[i]];
        for(int i=2;i<=k;++i)inter[i]=treeDist(loc[i-1],loc[i]);
        return;
    }
    dijkstra(root,pdist[0]);landCount=1;
    for(int i=1;i<=k;++i)offset[i]=pdist[0][loc[i]];
    layoutBlock(root);findCycles();
    sameWeight=eg[0][2];
    for(auto e:eg)if(e[2]!=sameWeight){sameWeight=0;break;}
    if(sameWeight)buildBits();
#if defined(__x86_64__) && !defined(DD_SCALAR)
    vectorOk=__builtin_cpu_supports("avx512f")&&__builtin_cpu_supports("popcnt");
#endif
    static array<int,4> req[K];
    int qn=0;
    for(int i=2;i<=k;++i){
        int a=loc[i-1],b=loc[i];
        if(a==b){inter[i]=0;continue;}
        int c=blockLca(a,b);
        if(c<=n){
            inter[i]=pdist[0][a]+pdist[0][b]-2*pdist[0][c];
        }else{
            int x=climb(a,blev[a]-blev[c]-1),y=climb(b,blev[b]-blev[c]-1);
            extra[i]=pdist[0][a]+pdist[0][b]-pdist[0][x]-pdist[0][y];
            if(perimeter[c]){
                inter[i]=extra[i]+onCycle(c,x,y);
            }else{
                if(x>y)swap(x,y);
                req[qn++]={x,y,c,i};
            }
        }
    }
    if(qn>12 && !sameWeight){
        separators(root,req,qn);
        memcpy(landNear,pdist[0],sizeof(L)*(n+1));
        for(int j=1;j<landCount;++j)for(int vid=1;vid<=n;++vid)landNear[vid]=min(landNear[vid],pdist[j][vid]);
        int want=max(landCount,eg.size()<size_t(n)*4?16:9);
        while(landCount<want && landCount<n){
            int v=1;
            for(int i=2;i<=n;++i)if(landNear[i]>landNear[v])v=i;
            if(!landNear[v])break;
            dijkstra(v,pdist[landCount]);
            for(int i=1;i<=n;++i)landNear[i]=min(landNear[i],pdist[landCount][i]);
            ++landCount;
        }
    }
    for(int i=0;i<qn;++i)if(covered[i])req[i][2]=0;
    sort(req,req+qn);
    L ans=0;
    for(int i=0;i<qn;++i){
        auto [u,v,b,j]=req[i];
        if(i==0 || u!=req[i-1][0] || v!=req[i-1][1]){
            if(!b){ans=INF;for(int e=0;e<landCount;++e)ans=min(ans,pdist[e][u]+pdist[e][v]);}
            else ans=metricQuery(u,v,b);
        }
        inter[j]=extra[j]+ans;
    }
}
static inline L highest(int l,int r){
    int j=31-__builtin_clz(unsigned(r-l+1)),k=1<<j;
    return max(hs[j][l],hs[j][r-k+1]);
}
static bool possible(L D){
    ql=qr=0;int idle=0;
    for(int i=1;i<=k;++i){
        while(idle<i && returned[idle]<=t[i])++idle;
        while(ql<qr && qid[ql]<=idle)++ql;
        if(idle<i){
            L z=returned[i-1]+offset[i]-pref[i];
            while(ql<qr && qcost[qr-1]>=z)--qr;
            qid[qr]=i;qcost[qr++]=z;
        }
        L v=INF;
        if(idle){
            L z=L(t[i])+offset[idle]-pref[idle];
            if(z+highest(idle,i)<=D)v=z;
        }
        while(ql<qr && qcost[ql]+highest(qid[ql],i)>D)++ql;
        if(ql<qr)v=min(v,qcost[ql]);
        if(v==INF)return false;
        returned[i]=v+pref[i]+offset[i];
    }
    return true;
}
int main(){
    constexpr size_t cap=sizeof(ib)-64;
    size_t read=fread(ib,1,cap,stdin);ip=ib;
    vector<unsigned char> more;
    if(read==cap){
        more.resize(2*cap+64);memcpy(more.data(),ib,read);
        for(;;){
            size_t room=more.size()-64-read;
            size_t got=fread(more.data()+read,1,room,stdin);read+=got;
            if(got<room)break;
            more.resize(2*(more.size()-64)+64);
        }
        ip=more.data();
    }
    n=rd();m=rd();initDsu(n);eg.reserve(m);
    for(int i=0;i<m;++i){
        int a=rd(),b=rd(),w=rd();if(!w)join(a,b);else eg.push_back({a,b,w});
    }
    k=rd();
    for(int i=1;i<=k;++i){s[i]=rd();loc[i]=rd();t[i]=rd();}
    compact();distances(ren[1]);
    L lo=0,arrive=0;
    for(int i=1;i<=k;++i){
        pref[i]=pref[i-1]+inter[i];hs[0][i]=pref[i]-s[i];
        arrive=max(arrive+inter[i],t[i]+offset[i]);lo=max(lo,arrive-s[i]);
    }
    for(int i=1,j=2;j<=k;++i,j*=2)
        for(int v=1;v+j-1<=k;++v)
            hs[i][v]=max(hs[i-1][v],hs[i-1][v+j/2]);
    L hi=L(t[k])+offset[1]+highest(1,k);
    while(lo<hi){
        L mid=(lo+hi)>>1;
        if(possible(mid))hi=mid;else lo=mid+1;
    }
    printf("%lld\n",(long long)lo);
}
