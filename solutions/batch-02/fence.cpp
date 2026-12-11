#include <bits/stdc++.h>
using namespace std;

constexpr int S=1<<16;
static int n,x[16],y[16],v[16],w[16],ord[16],cutMask[17],best;
static int16_t turn[16][16][16];
static double dis[16][16],len[S];
static uint16_t up[S],dn[S],stamp[S],tag;
static vector<pair<int,int>> opt[17];

static inline int hi(unsigned m) {return 31-__builtin_clz(m);}
static inline int lo(unsigned m) {return __builtin_ctz(m);}
static inline int orient(int a,int b,int c) {
    long long z=1LL*(x[b]-x[a])*(y[c]-y[a])-1LL*(y[b]-y[a])*(x[c]-x[a]);
    return (z>0)-(z<0);
}
static double perimeter(int s) {
    if(stamp[s]==tag)return len[s];
    int p=hi(s),t=s^(1<<p);
    double a=perimeter(t);
    unsigned u=up[t],d=dn[t];
    if(u) {
        int b=hi(u);
        while(u&(u-1)) {
            int o=u^(1<<b),i=hi(o);
            if(turn[i][b][p]<0)break;
            a-=dis[i][b];u=o;b=i;
        }
        a+=dis[b][p];
    }
    if(d) {
        int b=hi(d);
        while(d&(d-1)) {
            int o=d^(1<<b),i=hi(o);
            if(turn[i][b][p]>0)break;
            a-=dis[i][b];d=o;b=i;
        }
        a+=dis[b][p];
    }
    up[s]=u|(1<<p);dn[s]=d|(1<<p);stamp[s]=tag;
    return len[s]=a;
}
static bool fits(int s,int wood) {
    double z=perimeter(s)-wood;
    if(abs(z)>1e-8)return z<0;
    long double sum=0;
    for(unsigned m:{(unsigned)up[s],(unsigned)dn[s]}) {
        if(!m)continue;
        int a=lo(m);m&=m-1;
        while(m) {
            int b=lo(m);m&=m-1;
            long long dx=x[a]-x[b],dy=y[a]-y[b];
            sum+=sqrtl(dx*dx+dy*dy);
            a=b;
        }
    }
    return sum<=wood+1e-12L;
}

static void search(int i,int kept,int wood,int cost) {
    if(cost>=best)return;
    const auto &p=opt[i];
    double need=perimeter(kept)-wood;
    if(need>p.back().second+1e-8)return;
    if(need>1e-8) {
        int k=(int)ceil(need-1e-8);
        auto it=lower_bound(p.begin(),p.end(),k,
            [](const auto &a,int b){return a.second<b;});
        if(it==p.end()||cost+it->first>=best)return;
    }
    if(fits(kept|cutMask[i],wood)) {
        best=cost;return;
    }
    if(i==n)return;
    int a=ord[i];
    search(i+1,kept|(1<<a),wood,cost);
    search(i+1,kept,wood+w[a],cost+v[a]);
}
static int solve() {
    ++tag;stamp[0]=tag;
    int all=(1<<n)-1;
    int sv=0,maxv=0;
    for(int i=0;i<n;++i) {
        sv+=v[i];maxv=max(maxv,v[i]);ord[i]=i;
        for(int j=0;j<i;++j) {
            double a=x[i]-x[j],b=y[i]-y[j];
            dis[i][j]=dis[j][i]=sqrt(a*a+b*b);
            for(int k=0;k<j;++k)turn[k][j][i]=orient(k,j,i);
        }
    }
    best=sv-maxv;
    if(!best)return 0;
    int s=all,wood=0,cost=0;
    while(!fits(s,wood)) {
        double base=perimeter(s),cur=-1;
        int pick=0;
        for(unsigned m=s;m;m&=m-1) {
            int a=lo(m);
            double z=(w[a]+base-perimeter(s^(1<<a)))/(v[a]+0.001);
            if(z>cur)cur=z,pick=a;
        }
        s^=1<<pick;wood+=w[pick];cost+=v[pick];
    }
    best=min(best,cost);
    if(!best)return 0;
    sort(ord,ord+n,[](int a,int b){return v[a]>v[b];});
    opt[n]={{0,0}};cutMask[n]=0;
    for(int i=n-1;i>=0;--i) {
        int a=ord[i];cutMask[i]=cutMask[i+1]|(1<<a);
        const auto &p=opt[i+1];
        auto &q=opt[i];q.clear();
        int t=p.size(),l=0,r=0,mx=-1;
        while(l<t||r<t) {
            int cv=l<t?p[l].first:INT_MAX,cn=r<t?p[r].first+v[a]:INT_MAX;
            int k=min(cv,cn),h=-1;
            if(cv==k)h=p[l++].second;
            if(cn==k)h=max(h,p[r++].second+w[a]);
            if(h>mx && k<best)q.emplace_back(k,h),mx=h;
        }
    }
    search(0,0,0,0);
    return best;
}
int main() {
    while(scanf("%d",&n)==1 && n) {
        array<int,4> p[16];
        for(int i=0;i<n;++i)scanf("%d%d%d%d",&p[i][0],&p[i][1],&p[i][2],&p[i][3]);
        sort(p,p+n);
        for(int i=0;i<n;++i)x[i]=p[i][0],y[i]=p[i][1],v[i]=p[i][2],w[i]=p[i][3];
        printf("The lost value is %d.\n",solve());
    }
}
