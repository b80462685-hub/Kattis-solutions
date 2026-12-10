#include <bits/stdc++.h>
using namespace std;
using I = long long;
using W = __int128_t;
constexpr int N=2000;
constexpr double PI=3.14159265358979323846;
using P = array<int,2>;
using H = array<int,3>;
P g[N];
H hill[2*N];
int ng, nh, order[2*N];
int lowx[4*N], lowy[4*N], highx[4*N], highy[4*N], leaf[4*N], nodes;
int child0[4*N], child1[4*N];
bitset<N> edges[N];

int tree(int a,int b) {
    int v=++nodes;
    int x0=INT_MAX, y0=INT_MAX, x1=INT_MIN, y1=INT_MIN;
    for (int j=a;j<b;++j) {
        auto [x,y,r]=hill[order[j]];
        x0=min(x0,x-r); x1=max(x1,x+r);
        y0=min(y0,y-r); y1=max(y1,y+r);
    }
    lowx[v]=x0; highx[v]=x1; lowy[v]=y0; highy[v]=y1;
    if (b-a==1) { leaf[v]=order[a]+1; return v; }
    int m=(a+b)/2, axis=x1-x0<y1-y0;
    nth_element(order+a,order+m,order+b,[&](int i,int j){return hill[i][axis]<hill[j][axis];});
    child0[v]=tree(a,m); child1[v]=tree(m,b);
    return v;
}

bool visible(P a,P b) {
    const auto [x,y]=a;
    const int dx=b[0]-x, dy=b[1]-y;
    const int mx=min(x,b[0]), Mx=max(x,b[0]), my=min(y,b[1]), My=max(y,b[1]);
    const bool same=(dx<0)==(dy<0);
    const I len=I(dx)*dx+I(dy)*dy, line=I(dx)*y-I(dy)*x;
    auto hit=[&](auto&& self,int v)->bool {
        const int x0=lowx[v], x1=highx[v], y0=lowy[v], y1=highy[v];
        if (x1<mx || x0>Mx || y1<my || y0>My) return false;
        const I c=I(dx)*y0-I(dy)*(same?x1:x0)-line;
        const I d=I(dx)*y1-I(dy)*(same?x0:x1)-line;
        if ((c>0 && d>0) || (c<0 && d<0)) return false;
        if (!leaf[v]) return self(self,child0[v]) || self(self,child1[v]);
        auto [X,Y,r]=hill[leaf[v]-1];
        X-=x; Y-=y;
        I dot=I(dx)*X+I(dy)*Y, z=I(dx)*Y-I(dy)*X;
        return dot>0 && dot<len && W(z)*z<=W(r)*r*len;
    };
    return !hit(hit,1);
}

int skip[N+1];
int nextFree(int i) {
    while (i!=skip[i]) i=skip[i]=skip[skip[i]];
    return i;
}

void sweep(int s) {
    const auto [sx,sy]=g[s];
    pair<double,int> dest[N];
    I len[N];
    vector<pair<I,int>> blocks;
    int cnt=0, west=-1;
    for (int j=0;j<ng;++j) if (j!=s) {
        const int x=g[j][0]-sx, y=g[j][1]-sy;
        if (y==0 && x<0) {
            if (west<0 || g[j][0]>g[west][0]) west=j;
            continue;
        }
        dest[cnt++]={atan2((double)y,(double)x),j};
        len[j]=I(x)*x+I(y)*y;
    }
    if (west>=0 && visible(g[s],g[west])) {edges[s].set(west); edges[west].set(s);}
    if (!cnt) return;
    sort(dest,dest+cnt,[&](auto a,auto b){
        if (abs(a.first-b.first)>1e-12) return a.first<b.first;
        const int i=a.second,j=b.second;
        I cr=I(g[i][0]-sx)*(g[j][1]-sy)-I(g[i][1]-sy)*(g[j][0]-sx);
        return cr ? cr>0 : len[i]<len[j];
    });
    int un=0;
    for (int i=0;i<cnt;++i) {
        int b=dest[i].second;
        if (un && abs(dest[un-1].first-dest[i].first)<1e-12) {
            int a=dest[un-1].second;
            if (I(g[a][0]-sx)*(g[b][1]-sy)==I(g[a][1]-sy)*(g[b][0]-sx)) {
                if (len[b]<len[a]) dest[un-1]=dest[i];
                continue;
            }
        }
        dest[un++]=dest[i];
    }
    cnt=un;
    if (cnt<30) {
        for(int i=0;i<cnt;++i) {
            int j=dest[i].second;
            if(visible(g[s],g[j])) {edges[s].set(j); edges[j].set(s);}
        }
        return;
    }
    iota(skip,skip+cnt+1,0);
    blocks.reserve(nh);
    for (int k=0;k<nh;++k) {
        auto [x,y,r]=hill[k];
        x-=sx; y-=sy;
        blocks.emplace_back(I(x)*x+I(y)*y-I(r)*r,k);
    }
    sort(blocks.begin(),blocks.end());
    // On a common ray, entry * exit equals power. Disjoint disks therefore
    // have the same ordering by power as by distance along that ray.
    for (auto [power,k] : blocks) {
        if (nextFree(0)==cnt) break;
        auto [x,y,r]=hill[k];
        x-=sx; y-=sy;
        const double a=atan2((double)y,(double)x), w=atan2((double)r,sqrt((double)power));
        double lo=a-w, hi=a+w;
        auto rayHit=[&](int j) {
            const int dx=g[j][0]-sx, dy=g[j][1]-sy;
            const I z=I(dx)*y-I(dy)*x, d=I(dx)*x+I(dy)*y;
            return d>0 && W(z)*z<=W(r)*r*len[j];
        };
        auto bound=[&](double angle,bool upper) {
            int l=0,h=cnt;
            while(l<h) {
                int m=(l+h)/2;
                double diff=dest[m].first-angle;
                bool before=fabs(diff)>1e-12 ? diff<0 : (upper==rayHit(dest[m].second));
                if (before) l=m+1; else h=m;
            }
            return l;
        };
        auto paint=[&](int l,int h) {
            for (int i=nextFree(l);i<h;i=skip[i]) {
                int j=dest[i].second;
                I d=I(g[j][0]-sx)*x+I(g[j][1]-sy)*y;
                if(d>len[j]) { edges[s].set(j); edges[j].set(s); }
                skip[i]=nextFree(i+1);
            }
        };
        if (lo < -PI) {
            paint(0,bound(hi,true));
            paint(bound(lo+2*PI,false),cnt);
        } else if (hi>PI) {
            paint(bound(lo,false),cnt);
            paint(0,bound(hi-2*PI,true));
        } else paint(bound(lo,false),bound(hi,true));
    }
    for (int i=nextFree(0);i<cnt;i=nextFree(i+1)) {
        int j=dest[i].second; edges[s].set(j); edges[j].set(s);
    }
}

int tin[N], low[N], par[N], bytime[N], tick;
bool safe[N], rootBlock[N];
int root;
void dfs(int u,int p) {
    par[u]=p; bytime[tick]=u; tin[u]=low[u]=++tick;
    for (size_t v=edges[u]._Find_first();v<(size_t)ng;v=edges[u]._Find_next(v)) if ((int)v!=p) {
        if (!tin[v]) {
            dfs(v,u);
            low[u]=min(low[u],low[v]);
        } else low[u]=min(low[u],tin[v]);
    }
}
int main() {
    if (scanf("%d%d",&ng,&nh)!=2) return 0;
    root=ng-1; safe[root]=true;
    for (int i=0;i<ng;++i) scanf("%d%d",&g[i][0],&g[i][1]);
    for (int i=0;i<nh;++i) scanf("%d%d%d",&hill[i][0],&hill[i][1],&hill[i][2]);
    { for (int i=0;i<ng;++i) hill[nh+i]={g[i][0],g[i][1],0}; iota(order,order+nh+ng,0); tree(0,nh+ng); }
    auto link=[](int a,int b){edges[a].set(b); edges[b].set(a);};
    vector<int> seeds, undecided, deferred;
    for (int j=0;j<root;++j) {
        if (visible(g[root],g[j])) { safe[j]=true; seeds.push_back(j); link(root,j); }
        else undecided.push_back(j);
    }
    mt19937 rng(193471);
    shuffle(seeds.begin(),seeds.end(),rng);
    int seen[N]{}, tried=0;
    for (int k=0;k<24 && k<(int)seeds.size() && !undecided.empty();++k) {
        int a=seeds[k]; ++tried;
        deferred.clear();
        for (int b:undecided) {
            if (visible(g[a],g[b])) {
                link(a,b);
                if (++seen[b]==2) { safe[b]=true; seeds.push_back(b); continue; }
            }
            deferred.push_back(b);
        }
        undecided.swap(deferred);
    }
    if (tried==(int)seeds.size()) {
        int gateway=-1;
        bool multiple=false;
        for(int i:undecided) if(seen[i]) {
            int v=edges[i]._Find_first();
            if(gateway<0) gateway=v;
            else if(gateway!=v) multiple=true;
        }
        if(!multiple) undecided.clear();
    }
    auto classify=[&]() {
        fill(tin,tin+ng,0); fill(rootBlock,rootBlock+ng,false); tick=0;
        dfs(root,-1);
        rootBlock[root]=true;
        for (int t=1;t<tick;++t) {
            int v=bytime[t], p=par[v];
            rootBlock[v]=p==root || (rootBlock[p] && low[v]<tin[p]);
        }
    };
    if (undecided.size()>16) {
        for(int i:undecided) {
            I best[4][3];
            int who[4][3];
            for(int q=0;q<4;++q) for(int j=0;j<3;++j) {best[q][j]=LLONG_MAX; who[q][j]=-1;}
            for(int j=0;j<ng;++j) if(i!=j) {
                int dx=g[j][0]-g[i][0], dy=g[j][1]-g[i][1];
                int q=(dx>=0)*2+(dy>=0);
                I d=I(dx)*dx+I(dy)*dy;
                for(int k=0;k<3;++k) if (d<best[q][k]) {
                    swap(d,best[q][k]);
                    int u=j;
                    swap(u,who[q][k]);
                    for(int t=k+1;t<3;++t) {swap(u,who[q][t]);swap(d,best[q][t]);}
                    break;
                }
            }
            for(int q=0;q<4;++q) for(int k=0;k<3;++k) {
                int j=who[q][k];
                if(j>=0 && !edges[i][j] && visible(g[i],g[j])) link(i,j);
            }
        }
        classify();
        deferred.clear();
        for(int i:undecided) {
            if(rootBlock[i]) safe[i]=true;
            else deferred.push_back(i);
        }
        undecided.swap(deferred);
    }
    if (undecided.size()>16) {
        P mn[2]={{INT_MAX,INT_MAX},{INT_MAX,INT_MAX}};
        P mx[2]={{INT_MIN,INT_MIN},{INT_MIN,INT_MIN}};
        for(int i=0;i<ng;++i) for(int a=0;a<2;++a) {
            mn[safe[i]][a]=min(mn[safe[i]][a],g[i][a]);
            mx[safe[i]][a]=max(mx[safe[i]][a],g[i][a]);
        }
        P corners[2][4];
        for(int a=0;a<2;++a) for(int i=0;i<4;++i)
            corners[a][i]={i&1?mx[a][0]:mn[a][0],i&2?mx[a][1]:mn[a][1]};
        for(int k=0;k<nh;++k) {
            auto [x,y,r]=hill[k];
            const I rr=I(r)*r;
            auto blocked=[&](P a,P b){
                int dx=b[0]-a[0],dy=b[1]-a[1],X=x-a[0],Y=y-a[1];
                I dot=I(dx)*X+I(dy)*Y,len=I(dx)*dx+I(dy)*dy;
                if(dot<=0) return I(X)*X+I(Y)*Y<=rr;
                if(dot>=len) {X-=dx;Y-=dy;return I(X)*X+I(Y)*Y<=rr;}
                I cr=I(dx)*Y-I(dy)*X;
                return W(cr)*cr<=W(rr)*len;
            };
            bool wall=true;
            for(P a:corners[0]) for(P b:corners[1])
                if(!blocked(a,b)) {wall=false; break;}
            if(wall) {undecided.clear(); break;}
        }
    }
    if (undecided.size()>16 && undecided.size()*(ng-undecided.size())<=160000) {
        int gateway=-1;
        bool multiple=false;
        for(int j=0;j<root && !multiple;++j) if(safe[j]) {
            for(int i:undecided) if(edges[i][j] || visible(g[i],g[j])) {
                link(i,j);
                if(gateway<0) gateway=j;
                else if(gateway!=j) multiple=true;
                break;
            }
        }
        if(!multiple) undecided.clear();
    }
    if (!undecided.empty()) {
        // With few unresolved vertices, the geometric tree is faster than
        // sorting a full radial sweep. Otherwise cap the worst case by sweeping.
        if (undecided.size()<=16) {
            for (int i:undecided)
                for (int j=0;j<ng;++j)
                    if (i!=j && (safe[j] || j>i) && visible(g[i],g[j])) link(i,j);
        } else {
            for (int i:undecided) sweep(i);
        }
        classify();
    }
    for (int j=0;j<root;++j) if(safe[j] || rootBlock[j]) printf("%d\n",j+1);
}
