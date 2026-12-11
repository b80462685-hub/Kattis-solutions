#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <tuple>
#include <vector>
using namespace std;
using ll=long long;
constexpr int K=10000;
static int s[K],t[K],w[K],byS[K],byD[K],byM[K],xs[K],ys[K],yi[K];
static int ds[K], act[K], nx,ny,m;
static ll dc[K], best;
static ll base;
static vector<int> nodes[2*K+2], enter[K];
static int starts[K+1],ends[K+1],rp[K+1];
static int last[K],pos[4][K],byT[K],words;
static vector<uint64_t> on[4],off[4];
static int endY;

static void masks(){
    words=(m+63)/64;
    static vector<int> leave[K+1];
    const int *orders[]={byT,byS,byD,byM};
    for(int f=0;f<4;++f)
        for(int i=0;i<m;++i)pos[f][orders[f][i]]=i;
    for(int i=0;i<m;++i)leave[last[i]].push_back(i);
    for(int f=0;f<4;++f){
        on[f].resize(nx*words);off[f].resize(nx*words);
        uint64_t active[(K+63)/64]={};
        for(int i=0;i<nx;++i){
            for(int j:enter[i]){int k=pos[f][j];active[k>>6]|=1ull<<(k&63);}
            copy(active,active+words,on[f].data()+i*words);
        }
        fill(active,active+words,~0ull);
        for(int i=0;i<nx;++i){
            for(int j:leave[i]){int k=pos[f][j];active[k>>6]&=~(1ull<<(k&63));}
            copy(active,active+words,off[f].data()+i*words);
        }
    }
}

template<typename F>static inline void foreach_active(int f,int l,int r,F body){
    auto a=on[f].data()+r*words,b=off[f].data()+l*words;
    for(int i=0;i<words;++i){
        uint64_t x=a[i]&b[i];
        while(x){
            int k=__builtin_ctzll(x)+(i<<6);
            body(k);x&=x-1;
        }
    }
}


static void preprocess(){
    for(int i=0;i<m;++i){
        int l=upper_bound(xs,xs+nx,2*s[i]+1-t[i])-xs;
        int r=lower_bound(xs,xs+nx,t[i]-1)-xs;
        last[i]=r;
        ++starts[l];++ends[r];enter[l].push_back(i);
        for(l+=nx,r+=nx;l<r;l>>=1,r>>=1){
            if(l&1)nodes[l++].push_back(i);
            if(r&1)nodes[--r].push_back(i);
        }
    }
    for(int i=1;i<=nx;++i){starts[i]+=starts[i-1];ends[i]+=ends[i-1];}
    for(int i=nx-1;i>=0;--i)rp[i]=(!enter[i].empty()?i:rp[i+1]);
}

static ll sparse(int l,int r){
    pair<int,int> changes[3*K];
    int a=xs[l],b=xs[r],k=0;
    auto add=[&](int i){
        int h=t[i]-s[i]-1-max(0,max(a-s[i],s[i]-b));
        changes[k++]={t[i]-h,w[i]};
        changes[k++]={t[i],-2*w[i]};
        changes[k++]={t[i]+h,w[i]};
    };
    for(int v=l+nx;v;v>>=1)for(int i:nodes[v])add(i);
    for(int x=l+1;x<=r;x=rp[x]+1){
        x=rp[x];if(x>r)break;
        for(int i:enter[x])add(i);
    }
    sort(changes,changes+k);
    ll ub=0,f=0;
    int slope=0,p=0;
    for(int j=0;j<k;++j){
        auto [x,w]=changes[j];
        f+=1LL*slope*(x-p);slope+=w;p=x;ub=max(ub,f);
    }
    return ub;
}


static inline void event(int b,int weight,int &at){
    while(at<endY && ys[at]<b)++at;
    if(at<endY){ds[at]+=weight;dc[at]-=1LL*b*weight;}
}

// Bound over a slab: allow every trip to pick its own best left endpoint.
static ll evaluate(int l,int r){
    if(starts[r]-ends[l] <= m/30) return sparse(l,r);
    int a=xs[l], b=xs[r],begin=0;endY=ny;
    bool use=words>0;
    if(use){
        auto x=on[0].data()+r*words,y=off[0].data()+l*words;
        int i=0,j=words-1;
        while(i<words && !(x[i]&y[i]))++i;
        if(i==words)return 0;
        while(!(x[j]&y[j]))--j;
        begin=yi[(i<<6)+__builtin_ctzll(x[i]&y[i])];
        endY=yi[(j<<6)+63-__builtin_clzll(x[j]&y[j])]+1;
    }
    fill(ds+begin,ds+endY,0);fill(dc+begin,dc+endY,0);
    int sA=begin,sT=begin,left=0;
    auto handleT=[&](int i){
        int si=s[i],ti=t[i],wi=w[i],h;
        if(si<a || (a==b && si==a)){
            h=ti-a-1;
            if(h<=0){act[i]=0;return;}
            left+=wi;event(ti+h,wi,sA);
        }else if(si>b){
            h=ti-2*si+b-1;
            if(h<=0){act[i]=0;return;}
        }else h=ti-si-1;
        act[i]=h;
        ds[yi[i]]-=2*wi;
        dc[yi[i]]+=2LL*ti*wi;
    };
    if(use)foreach_active(0,l,r,handleT);
    else for(int i=0;i<m;++i)handleT(i);
    if(left)event(a+1,left,sT);
    int curL=begin,curM=begin;
    auto handleS=[&](int j){
        int i=byS[j];
        if(s[i]<a || (a==b && s[i]==a) || !act[i])return;
        if(s[i]<=b)event(s[i]+1,w[i],curM);
        else event(2*s[i]-b+1,w[i],curL);
    };
    if(use)foreach_active(1,l,r,handleS);
    else for(int j=0;j<m;++j)handleS(j);
    if(a<b){
        int cur=begin;
        auto handleM=[&](int j){
            int i=byM[j];
            if(a<=s[i] && s[i]<=b)event(2*t[i]-s[i]-1,w[i],cur);
        };
        if(use)foreach_active(3,l,r,handleM);
        else for(int j=0;j<m;++j)handleM(j);
    }
    int curR=begin;
    auto handleD=[&](int j){
        int i=byD[j];
        if(s[i]>b && act[i])event(2*(t[i]-s[i])+b-1,w[i],curR);
    };
    if(use)foreach_active(2,l,r,handleD);
    else for(int j=0;j<m;++j)handleD(j);
    int slope=0;ll bias=0,ub=0;
    for(int j=begin;j<endY;++j){slope+=ds[j];bias+=dc[j];ub=max(ub,1LL*slope*ys[j]+bias);}
    return ub;
}

static void search(int l,int r,ll ub){
    if(ub<=best)return;
    if(l==r){best=ub;return;}
    if(r-l<=4){
        for(int i=l;i<=r;++i)best=max(best,evaluate(i,i));
        return;
    }
    int mid=(l+r)/2;
    ll upL=evaluate(l,mid),upR=evaluate(mid+1,r);
    if(upL>=upR){search(l,mid,upL);search(mid+1,r,upR);}
    else{search(mid+1,r,upR);search(l,mid,upL);}
}

int main(){
    int n,k;
    if(scanf("%d%d",&n,&k)!=2)return 0;
    vector<pair<int,int>> points;
    for(int i=0;i<k;++i){
        int a,b;scanf("%d%d",&a,&b);if(a>b)swap(a,b);
        base+=b-a;if(b-a>1)points.emplace_back(a,b);
    }
    vector<int> xx,yy;
    for(auto [a,b]:points){xx.push_back(a);yy.push_back(b);}
    sort(xx.begin(),xx.end());sort(yy.begin(),yy.end());
    if(unique(xx.begin(),xx.end())-xx.begin()>unique(yy.begin(),yy.end())-yy.begin())
        for(auto &[a,b]:points){int x=n+1-b;b=n+1-a;a=x;}
    sort(points.begin(),points.end(),[](auto a,auto b){return tie(a.second,a.first)<tie(b.second,b.first);});
    int prev=0;
    for(auto [a,b]:points){
        if(m && s[m-1]==a && t[m-1]==b){++w[m-1];continue;}
        if(prev!=b){ys[ny++]=b;prev=b;}
        yi[m]=ny-1;s[m]=a;t[m]=b;w[m]=1;
        byS[m]=byD[m]=byM[m]=byT[m]=m;++m;
    }
    sort(byS,byS+m,[](int i,int j){return s[i]<s[j];});
    sort(byD,byD+m,[](int i,int j){return (t[i]-s[i])<(t[j]-s[j]);});
    sort(byM,byM+m,[](int i,int j){return (2*t[i]-s[i])<(2*t[j]-s[j]);});
    for(int j=0;j<m;++j){
        int a=s[byS[j]];
        if(!nx || xs[nx-1]!=a)xs[nx++]=a;
    }
    if(nx) {
        rp[nx]=nx;preprocess();
        if(nx>=1024)masks();
        best=evaluate(nx/2,nx/2);
        search(0,nx-1,evaluate(0,nx-1));
    }
    printf("%lld\n",base-best);
}
