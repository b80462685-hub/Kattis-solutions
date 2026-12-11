// Exact Greatest Pair. Divisor classes are tree-metric diameters;
// the search uses lossless label diameter representatives and bounds.
#include <bits/stdc++.h>
using namespace std;
using L=int64_t;
constexpr int N=100005,V=500005;
static unsigned char ib[1<<23],*ip;
static int widest,heavyU,heavyV;static L weightSum;
static int n,label[N],u0[N],v0[N],w0[N],deg[N],endp[N+1],ec[N+1],adj[N*2],wt[N*2];
static int order[N],tin[N],path[N],stackv[N],stackp[N],stackw[N];
static L depth[N],toA[N],toB[N],projection[N];
alignas(64) static int pp[N],prefMin[N],suffMin[N];
constexpr int BB=4,NB=(N+BB-1)/BB;
alignas(64) static int bs[15][NB];
static int first[V],other[V],stamp[V],seen;
static L diamG[V];
static int lids[N],nlab,most;
static int mem[N],nd;
static int envHead[V/2+1],envNext[N];
static uint64_t groupMap[V];
static uint32_t factor[V];
static vector<pair<int,int>> grouped;
static vector<int> dlist;
static inline int rd(){
    while(*ip<=32)++ip;
    int x=*ip++-'0';
    while(*ip>32)x=10*x+*ip++-'0';
    return x;
}
static inline int lca(int u,int v){
    if(u>v)swap(u,v);if(u==v)return u;
    int l=u+1,r=v,a=l/BB,b=r/BB;
    if(a==b){
        int w=pp[l];while(++l<=r)w=min(w,pp[l]);return w;
    }
    int w=min(suffMin[l],prefMin[r]);
    ++a;
    if(a<b){
        int k=31-__builtin_clz(unsigned(b-a)),s=1<<k;
        w=min(w,min(bs[k][a],bs[k][b-s]));
    }
    return w;
}
static inline L dist(int u,int v){return depth[u]+depth[v]-2*depth[lca(u,v)];}
static L seedBest;
static int terminalA,terminalB;
static bool sameLabels;
static L layout(int s){
    int t=1,used=0,b=0;stackv[0]=s;stackp[0]=0;stackw[0]=0;
    while(t){
        --t;int u=stackv[t],p=stackp[t],i=++used;
        int a=p?tin[p]:0;
        order[i]=u;tin[u]=i;pp[i]=a;depth[i]=depth[a]+stackw[t];
        if(depth[i]>depth[b])b=i;
        for(int e=endp[u];e<endp[u+1];++e){
            int v=adj[e];if(v==p)continue;
            stackv[t]=v;stackp[t]=u;stackw[t++]=wt[e];
        }
    }
    int a=b;
    L radius=depth[a];
    for(int v=a;v;v=pp[v])path[v]=2*seen;
    b=0;
    for(int v=1;v<=n;++v){
        projection[v]=path[v]==2*seen?depth[v]:projection[pp[v]];
        toA[v]=radius+depth[v]-2*projection[v];
        if(toA[v]>toA[b])b=v;
    }
    L D=toA[b];
    terminalA=a;terminalB=b;seedBest=D*gcd(label[order[a]],label[order[b]]);
    if(sameLabels)return D;
    for(int v=b;v;v=pp[v])path[v]=2*seen+1;
    radius=depth[b];
    for(int v=1;v<=n;++v){
        projection[v]=path[v]==2*seen+1?depth[v]:projection[pp[v]];
        toB[v]=radius+depth[v]-2*projection[v];
    }
    constexpr int INF=N+5;
    int blocks=(n+BB)/BB;
    for(int v=n+1;v<blocks*BB;++v)pp[v]=INF;
    for(int b=0;b<blocks;++b){
        int x=b*BB,lo=INF,hi=INF;
        for(int j=0;j<BB;++j){
            lo=min(lo,pp[x+j]);prefMin[x+j]=lo;
            hi=min(hi,pp[x+BB-1-j]);suffMin[x+BB-1-j]=hi;
        }
        bs[0][b]=lo;
    }
    for(int k=1,step=2;step<=blocks;k++,step*=2)
        for(int j=0;j<=blocks-step;++j)
            bs[k][j]=min(bs[k-1][j],bs[k-1][j+step/2]);
    return D;
}
static L groupDia(int g,L D,L best){
    if(nd<2)return best;
    int a=mem[0],b=a;
    for(int i=1;i<nd;++i){
        int v=mem[i];if(toA[v]>toA[a])a=v;
        if(toB[v]>toB[b])b=v;
    }
    L bound=toA[a]+toB[b]-D;
    if(bound*g<=best)return best;
    L x=dist(a,b);best=max(best,x*g);
    if(x==bound)return best;
    int lo=a,hi=a;L far=depth[a];
    for(int i=0;i<nd;++i){lo=min(lo,mem[i]);hi=max(hi,mem[i]);far=max(far,depth[mem[i]]);}
    L base=2*depth[lca(lo,hi)];
    if((depth[a]+far-base)*g<=best)return best;
    for(int i=0;i<nd;++i){
        int v=mem[i];
        if((depth[a]+depth[v]-base)*g>best)best=max(best,dist(a,v)*g);
    }
    return best;
}
static inline void addLabel(int a){
    int v=first[a],w=other[a];mem[nd++]=v;if(v!=w)mem[nd++]=w;
}
static void sieve(){
    if(factor[4])return;
    for(int i=2;i*i<V;++i)
        if(!factor[i])for(int j=i*i,q=i;j<V;j+=i,++q)if(!factor[j])factor[j]=i|(q<<10);
}
static inline int divisors(int u,int* ds){
    int r=u,n=1;ds[0]=1;
    while(r>1){
        unsigned F=factor[r];
        int p=F?(F&1023):r,pow=p,k=n;
        r=F?F>>10:1;
        for(int i=0;i<k;++i)ds[n++]=ds[i]*pow;
        for(;r>1 && (r==p || (factor[r]&1023)==p);r=factor[r]?factor[r]>>10:1){
            pow*=p;
            for(int i=0;i<k;++i)ds[n++]=ds[i]*pow;
        }
    }
    return n;
}
alignas(64) static int smallD[128][128],smallV[128],smallLab[128],smallParent[128],smallW[128];
static uint64_t smallMap[V];
static uint64_t divBits[V];static int divTag[V];
static int dOff[V],dSize[V];
static uint8_t dUse[V];
static vector<int> dPool;
static void buildSmallMatrix(int& D,int& du,int& dv){
    int q=1;smallV[0]=1;smallParent[0]=-1;smallLab[0]=label[1];
    D=du=dv=0;
    for(int u=0;u<q;++u){
        int v=smallV[u],f=smallParent[u],p=f<0?0:smallV[f];
        for(int e=endp[v];e<endp[v+1];++e){
            int z=adj[e];if(z==p)continue;
            smallV[q]=z;smallParent[q]=u;smallW[q]=wt[e];smallLab[q++]=label[z];
        }
        smallD[u][u]=0;
        if(!u)continue;
        int w=smallW[u];
        for(int j=0;j<u;++j){
            int d=smallD[f][j]+w;
            smallD[u][j]=smallD[j][u]=d;
            if(d>D)D=d,du=u,dv=j;
        }
    }
}

static int hPower[2][V],hTag[2][V];
static int hDepth[2][V],hDepthTag[2][V];
constexpr int HS=768;
static array<int,8> hPrime[HS],hVal[HS];
static int hCount[HS],hVertex[HS],hParIndex[HS],hBack[HS],hWeight[HS],hDepth0[HS],hLab[HS];
static int hDist[HS][HS];
static int hLevel[HS],hUp[10][HS];
static inline int distanceInside(int u,int v,int lg){
    int d=hDepth0[u]+hDepth0[v];
    if(hLevel[u]<hLevel[v])swap(u,v);
    unsigned b=hLevel[u]-hLevel[v];
    while(b){
        int k=countr_zero(b);b&=b-1;u=hUp[k][u];
    }
    if(u!=v){
        for(int k=lg-1;k>=0;--k)if(hUp[k][u]!=hUp[k][v])u=hUp[k][u],v=hUp[k][v];
        u=hUp[0][u];
    }
    return d-2*hDepth0[u];
}
static L solveInside(int start,int end,int common,int diam,int stamp,L best){
    int lg=bit_width(unsigned(end-start)),ds[224];
    hUp[0][start]=start;hLevel[start]=0;
    for(int i=start+1;i<end;++i){hUp[0][i]=hParIndex[i];hLevel[i]=hLevel[hParIndex[i]]+1;}
    for(int k=1;k<lg;++k)for(int i=start;i<end;++i)hUp[k][i]=hUp[k-1][hUp[k-1][i]];
    grouped.clear();dlist.clear();
    L mul=L(common)*diam;
    int floor=best/mul;
    uint64_t tag=uint64_t(stamp)<<32;
    for(int i=start;i<end;++i){
        if(hLab[i]<=floor)continue;
        int cnt=divisors(hLab[i],ds);
        for(int j=1;j<cnt;++j){
            int d=ds[j];if(d<=floor)continue;
            uint64_t k=groupMap[d];
            if((k>>32)!=unsigned(stamp)){groupMap[d]=tag|uint32_t(~i);continue;}
            int h=int(uint32_t(k));
            if(h<0){
                int f=~h;
                if(d>=floor*2){
                    L z=L(distanceInside(i,f,lg))*d*common;
                    if(z>best)best=z,floor=best/mul;
                }
                grouped.push_back({f,-1});h=(int)grouped.size()-1;
                dlist.push_back(d);
            }
            grouped.push_back({i,h});groupMap[d]=tag|uint32_t(grouped.size()-1);
        }
    }
    sort(dlist.begin(),dlist.end(),greater<int>());
    for(int d:dlist){
        if(mul*d<=best)break;
        int j=int(uint32_t(groupMap[d])),v=grouped[j].first;
        for(int k=grouped[j].second;k>=0;k=grouped[k].second){
            int u=grouped[k].first;if(hDepth0[u]>hDepth0[v])v=u;
        }
        for(int k=j;k>=0;k=grouped[k].second)
            best=max(best,L(distanceInside(v,grouped[k].first,lg))*common*d);
    }
    return best;
}
static L solveHeavy(){
    // Lay out each side after deleting the heavy edge. Root distances
    // are sufficient for all cross pairs, so no cross matrix is needed.
    int n0=0;
    int pivot[2]={heavyU,heavyV},roots[2]{},ends[2]{},far[2]{},maxLabel[2]{},weight[2]{};
    for(int s=0;s<2;++s){
        int root=roots[s]=s?n0:0,finish=root+1;
        hVertex[root]=pivot[s];hBack[root]=pivot[s^1];hDepth0[root]=0;hParIndex[root]=-1;far[s]=root;
        for(int i=root;i<finish;++i){
            int u=hVertex[i],f=hBack[i],d=hDepth0[i];
            hLab[i]=label[u];maxLabel[s]=max(maxLabel[s],label[u]);
            if(d>hDepth0[far[s]])far[s]=i;
            for(int e=endp[u];e<endp[u+1];++e){
                int v=adj[e];if(v==f)continue;
                hVertex[finish]=v;hBack[finish]=u;hDepth0[finish]=d+wt[e];
                hParIndex[finish]=i;hWeight[finish]=wt[e];weight[s]+=wt[e];++finish;
            }
        }
        ends[s]=finish;if(s==0)n0=finish;
    }
    sieve();
    for(int i=0;i<n;++i){
        int s=i>=n0,x=hLab[i],q=0;
        while(x>1){
            int p=factor[x]?factor[x]&1023:x,f=1;
            do{f*=p;x=factor[x]?factor[x]>>10:1;}while(x==p || (x>1 && (factor[x]&1023)==p));
            hPrime[i][q]=p;hVal[i][q++]=f;
            if(hTag[s][p]!=seen){hTag[s][p]=seen;hPower[s][p]=f;}
            else hPower[s][p]=max(hPower[s][p],f);
        }
        hCount[i]=q;
    }
    int D=hDepth0[far[0]]+widest+hDepth0[far[1]];
    L best=L(D)*gcd(hLab[far[0]],hLab[far[1]]);
    int floor=best/D,ds[224];
    for(int i=0;i<n;++i){
        int s=i>=n0,o=s^1,a=1;
        for(int j=0;j<hCount[i];++j){
            int p=hPrime[i][j];
            if(hTag[o][p]==seen)a*=min(hPower[o][p],hVal[i][j]);
        }
        if(a<=floor)continue;
        int count=divisors(a,ds),d0=hDepth0[i];
        for(int j=0;j<count;++j){
            int d=ds[j];if(d<=floor)continue;
            if(hDepthTag[s][d]!=seen){
                hDepthTag[s][d]=seen;hDepth[s][d]=d0;
            }else if(d0<=hDepth[s][d])continue;
            else hDepth[s][d]=d0;
            if(hDepthTag[o][d]==seen){
                L hit=L(d0+widest+hDepth[o][d])*d;
                if(hit>best)best=hit,floor=best/D;
            }
        }
    }
    for(int s=0;s<2;++s){
        int start=roots[s],end=ends[s];
        L radius=min(weight[s],2*hDepth0[far[s]]);
        if(radius*maxLabel[s]<=best)continue;
        int u=hVertex[far[s]],p=0,t=0,diam=0;
        stackv[t]=u;stackp[t]=0;stackw[t++]=0;
        while(t){
            --t;int v=stackv[t],f=stackp[t],d=stackw[t];
            if(d>diam)diam=d,p=v;
            for(int e=endp[v];e<endp[v+1];++e){
                int z=adj[e];if(z==f || ((v==heavyU&&z==heavyV)||(v==heavyV&&z==heavyU)))continue;
                stackv[t]=z;stackp[t]=v;stackw[t++]=d+wt[e];
            }
        }
        best=max(best,L(diam)*gcd(label[u],label[p]));
        if(L(diam)*maxLabel[s]<=best)continue;
        // The already found cross value makes most internal pairs
        // irrelevant. Build only the needed side's matrix and test
        // common factors only when even the label bound permits it.
        int common=hLab[start];
        for(int i=start+1;i<end && common>1;++i)common=gcd(common,hLab[i]);
        if(common>1)for(int i=start;i<end;++i)hLab[i]/=common;
        best=max(best,L(diam)*common);
        if(end-start>=48){
            best=solveInside(start,end,common,diam,2*seen+s+100000,best);
            continue;
        }
        for(int i=start;i<end;++i){
            hDist[i][i]=0;
            if(i==start)continue;
            int q=hParIndex[i],w=hWeight[i],a=hLab[i];
            for(int j=start;j<i;++j){
                int d=hDist[q][j]+w;
                hDist[i][j]=hDist[j][i]=d;
                if(L(d)*min(a,hLab[j])*common>best)
                    best=max(best,L(d)*gcd(a,hLab[j])*common);
            }
        }
    }
    return best;
}
static L solveSmall(){
    int D,du,dv;
    buildSmallMatrix(D,du,dv);
    if(sameLabels)return L(D)*label[1];
    sieve();L best=L(D)*gcd(smallLab[du],smallLab[dv]);
    int bound=best/D;
    int take[64]{};
    // Rich divisor lists can establish a useful lower bound cheaply. This
    // phase only tests actual pairs; the full divisor phase still follows.
    if(n>=8 && n<=32 && (dSize[smallLab[0]]>=48 || dSize[smallLab[n/2]]>=48 || dSize[smallLab[n-1]]>=48)){
        const uint64_t stamp=uint64_t(seen)<<32;
        for(int v=0;v<n;++v){
            int lab=smallLab[v];if(lab<=bound || !dSize[lab])continue;
            const int* ptr=dPool.data()+dOff[lab];
            for(int j=1,e=min(dSize[lab],9);j<e && ptr[j]>bound;++j){
                int d=ptr[j];uint64_t z=smallMap[d];
                unsigned m=(z>>32)==(stamp>>32)?uint32_t(z):0;
                smallMap[d]=stamp|(m|(1u<<v));
                take[v]=j+1;
                int far=0;
                while(m){unsigned p=countr_zero(m);m&=m-1;far=max(far,smallD[v][p]);}
                L x=L(far)*d;if(x>best)best=x,bound=best/D;
            }
        }
    }
    int ds[224];
    for(int v=0;v<n;++v){
        if(smallLab[v]<=bound)continue;
        int lab=smallLab[v],c;const int* data;
        bool sorted=dSize[lab]>0;
        if(sorted){
            c=dSize[lab];data=dPool.data()+dOff[lab];
        }else{
            c=divisors(lab,ds);data=ds;
            if(c>=24 && ++dUse[lab]>=2){
                partial_sort(ds+1,ds+min(c,17),ds+c,greater<int>());
                dOff[lab]=dPool.size();dSize[lab]=c;dPool.insert(dPool.end(),ds,ds+c);
                sorted=true;
            }
        }
        uint64_t bit=1ull<<v;
        for(int j=max(1,take[v]);j<c;++j){
            int d=data[j];if(d<=bound){if(sorted && j<17)break;continue;}
            uint64_t m;
            if(n<=32){
                uint64_t old=smallMap[d],tag=uint64_t(seen)<<32;
                m=old>>32==unsigned(seen)?uint32_t(old):0;
                smallMap[d]=tag|m|bit;
            }else{
                m=divTag[d]==seen?divBits[d]:0;
                divTag[d]=seen;divBits[d]=m|bit;
            }
            if(m){
                int z=0;
                while(m){
                    unsigned p=countr_zero(m);m&=m-1;
                    z=max(z,smallD[v][p]);
                }
                L b=L(z)*d;if(b>best)best=b,bound=best/D;
            }
        }
    }
    return best;
}
static L solve(){
    L D=layout(1),best=seedBest;
    if(sameLabels)return best;
    most=nlab=0;
    for(int i=1;i<=n;++i){
        int a=label[order[i]];
        if(stamp[a]!=seen){stamp[a]=seen;first[a]=other[a]=i;diamG[a]=0;lids[nlab++]=a;most=max(most,a);}
        else if(toA[i]>toA[first[a]])first[a]=i;
    }
    for(int i=1;i<=n;++i){
        int a=label[order[i]],v=first[a];
        if(i==v)continue;
        L x=dist(v,i);
        if(x>diamG[a])diamG[a]=x,other[a]=i;
    }
    for(int i=0;i<nlab;++i){
        int a=lids[i];best=max(best,diamG[a]*a);
        if(!diamG[a])other[a]=first[a];
    }
    if(nlab==1)return best;
    if(D*(most/2)<=best)return best;
    if(nlab>=5500){
        L limit=D;
        int eraseA=0,eraseB=0;
        // Solve pairs incident to either terminal label separately when
        // their removal strongly lowers the geometric search envelope.
        if(best<D*4096){
            int a=label[order[terminalA]],b=label[order[terminalB]];
            L ra=0,rb=0;
            for(int j=0;j<nlab;++j){
                int z=lids[j];if(z==a || z==b)continue;
                int u=first[z],v=other[z];
                ra=max(ra,max(toA[u],toA[v]));rb=max(rb,max(toB[u],toB[v]));
            }
            L bound=max(L(0),min(limit,ra+rb-D));
            if(bound*3<D*2){
                sieve();eraseA=a;eraseB=b;limit=bound;
                int ls[2]={a,a==b?0:b};
                for(int z:ls)if(z){
                    int ds[224],cnt=divisors(z,ds);sort(ds,ds+cnt,greater<int>());
                    int u=first[z],v=other[z];
                    for(int j=0;j<cnt && ds[j]*D>best;++j){
                        int d=ds[j];
                        for(int k=d;k<=most;k+=d)if(k!=z && stamp[k]==seen){
                            int x=first[k],y=other[k];
                            L hit=max(dist(u,x),dist(u,y));
                            if(v!=u)hit=max(hit,max(dist(v,x),dist(v,y)));
                            best=max(best,hit*d);
                        }
                    }
                }
            }
        }
        bool envelope=best<limit*1024;
        L radA=0,radB=0;
        if(envelope){
            sieve();
            fill(envHead,envHead+most/2+1,-1);
            for(int j=0;j<nlab;++j){
                int z=lids[j];if(z==eraseA || z==eraseB)continue;
                int u=z;bool multiple=false;
                for(int k=2*z;k<=most;k+=z)if(k!=eraseA && k!=eraseB && stamp[k]==seen){multiple=true;break;}
                if(!multiple)u=factor[z]?z/int(factor[z]&1023):1;
                if(u<2)continue;
                envNext[j]=envHead[u];envHead[u]=j;
            }
        }
        for(int g=most/2;limit*g>best && g>=2;--g){
            if(envelope){
                for(int j=envHead[g];j>=0;j=envNext[j]){
                    int z=lids[j],u=first[z],v=other[z];
                    radA=max(radA,max(toA[u],toA[v]));radB=max(radB,max(toB[u],toB[v]));
                }
                if((radA+radB-D)*g<=best)continue;
            }
            nd=0;int labels=0;
            for(int i=g;i<=most;i+=g)if(stamp[i]==seen && i!=eraseA && i!=eraseB){addLabel(i);++labels;}
            if(labels>=2)best=groupDia(g,D,best);
        }
    }else{
        sieve();dlist.clear();grouped.clear();int floor=best/D,ceiling=most/2;
        for(int i=0;i<nlab;++i){
            int U=lids[i];if(U<=floor)continue;
            int dv[224],ss=divisors(U,dv);
            for(int j=0;j<ss;++j){
                int d=dv[j];if(d<=floor || d>ceiling)continue;
                uint64_t k=groupMap[d],tag=uint64_t(seen)<<32;
                if((k>>32)!=unsigned(seen)){groupMap[d]=tag|uint32_t(~U);continue;}
                int h=int(uint32_t(k));
                if(h<0){
                    if(d>=floor*2){
                        L hit=dist(first[~h],first[U])*d;
                        if(hit>best)best=hit,floor=best/D;
                    }
                    grouped.push_back({~h,-1});h=(int)grouped.size()-1;
                    dlist.push_back(d);
                }
                grouped.push_back({U,h});groupMap[d]=tag|uint32_t(grouped.size()-1);
            }
        }
        sort(dlist.begin(),dlist.end(),greater<int>());
        for(int g:dlist){
            if(D*g<=best)break;
            int k=int(uint32_t(groupMap[g]));if(grouped[k].second==-1)continue;
            nd=0;for(;k!=-1;k=grouped[k].second)addLabel(grouped[k].first);
            best=groupDia(g,D,best);
        }
    }
    return best;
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
    while((n=rd())!=0){
        ++seen;
        sameLabels=true;int bits=0;
        for(int i=1;i<=n;++i){label[i]=rd();deg[i]=0;bits|=label[i];sameLabels&=label[i]==label[1];}
        if(n==2){rd();rd();printf("%lld\n",(long long)gcd(label[1],label[2])*rd());continue;}
        int scale=1,a=label[1],b=label[2];
        if(!(bits&1) || (a%3==0 && b%3==0) || (a%5==0 && b%5==0) || (a%7==0 && b%7==0)){
            scale=a;
            for(int i=2;i<=n && scale>1;++i)scale=gcd(scale,label[i]);
        }
        if(scale>1)for(int i=1;i<=n;++i)label[i]/=scale;
        weightSum=0;widest=0;
        for(int i=1;i<n;++i){
            int u=rd(),v=rd(),w=rd();u0[i]=u;v0[i]=v;w0[i]=w;++deg[u];++deg[v];
            weightSum+=w;if(w>widest)widest=w,heavyU=u,heavyV=v;
        }
        int j=0;
        for(int i=1;i<=n;++i){endp[i]=ec[i]=j;j+=deg[i];}
        endp[n+1]=j;
        for(int i=1;i<n;++i){
            int u=u0[i],v=v0[i],w=w0[i],a=ec[u]++,b=ec[v]++;
            adj[a]=v;wt[a]=w;adj[b]=u;wt[b]=w;
        }
        L z=!sameLabels && n<=HS && widest>8*(weightSum-widest)?solveHeavy():n<=64?solveSmall():solve();
        printf("%lld\n",(long long)(z*scale));
    }
}
