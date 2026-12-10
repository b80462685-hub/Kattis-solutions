#include <bits/stdc++.h>
using namespace std;

using U=uint64_t;
const int H=1<<19,B=1<<17;
static vector<U> table(H);
static U p10[20],ones[21],minReach[33],maxReach[33];
static int start[B+1],cnt[B];
static vector<U> ordered;
static vector<U> pts;
static int reverseDepth;

static inline int digits(U x) {
    int b=63-__builtin_clzll(x);
    int d=(b*1233)>>12;
    return d+1+(d<19 && x>=p10[d+1]);
}
static inline U addones(U x) {
    return x+ones[digits(x)];
}
static inline int key(U x) {
    int d=max(0,52-__builtin_clzll(x));
    return (d<<11)+(x>>d);
}
static unsigned bits=19;
static inline unsigned hashof(U v,unsigned n) {
    return (v*11400714819323198485ULL)>>(64-n);
}
static inline void grow() {
    unsigned sz=1U<<(++bits),m=sz-1;
    vector<U> b(sz);
    for(U v:pts) {
        unsigned h=hashof(v,bits);
        while(b[h])h=(h+1)&m;
        b[h]=v;
    }
    table.swap(b);
}
static inline bool put(U v) {
    unsigned m=table.size()-1,h=hashof(v,bits);
    while(table[h] && table[h]!=v)h=(h+1)&m;
    if(table[h])return false;
    table[h]=v;pts.push_back(v);
    if(pts.size()==table.size()/2)grow();
    return true;
}
static inline bool has(U l,U r) {
    int b=key(l),i=start[b],j=start[b+1];
    if(l==r) {
        if(i==j)return false;
        while(j-i>8) {
            int m=(i+j)/2;
            if(ordered[m]<l)i=m+1;else j=m;
        }
        while(i<j && ordered[i]<l)++i;
        return i<start[b+1] && ordered[i]==l;
    }
    if(i==j) return i<(int)ordered.size() && ordered[i]<=r;
    while(j-i>8) {
        int m=(i+j)/2;
        if(ordered[m]<l)i=m+1;else j=m;
    }
    while(i<j && ordered[i]<l)++i;
    return i<(int)ordered.size() && ordered[i]<=r;
}
static inline U inverse(U x,bool upper) {
    int d=digits(x);
    U k=p10[d-1];
    if(x-k>=ones[d])return x-ones[d];
    U z=x-ones[d-1];
    if(z<k)return z;
    return upper?k-1:k;
}
static bool dfs(U l,U r,int d) {
    l=max(l,minReach[d]);r=min(r,maxReach[d]);
    if(l>r)return false;
    if(d==reverseDepth)return has(l,r);
    U a=inverse(l,false),b=inverse(r,true);
    if(a<=b && b && dfs(max(a,U(1)),b,d+1))return true;
    return dfs(2*l,2*r+1,d+1);
}
int main() {
    U n;
    int q;
    if(scanf("%" SCNu64 " %d",&n,&q)!=2)return 0;
    p10[0]=1;
    for(int i=1;i<20;++i) {
        p10[i]=p10[i-1]*10;ones[i]=10*ones[i-1]+1;
    }
    ones[20]=10*ones[19]+1;
    int depth=0,from=0;
    pts.reserve(1<<20);put(n);
    while(depth<25 && (depth<22 || pts.size()<100000)) {
        int k=pts.size();
        for(int i=from;i<k;++i) {
            U x=pts[i],w=ones[digits(x)];
            if(x<=UINT64_MAX-w)put(x+w);
            if(x>1)put(x/2);
        }
        ++depth;
        from=k;
    }
    reverseDepth=32-depth;
    for(U x:pts)++cnt[key(x)];
    ordered.resize(pts.size());
    for(int b=0,i=0;b<B;++b) {start[b]=i;i+=cnt[b];cnt[b]=start[b];}
    start[B]=pts.size();
    for(U x:pts)ordered[cnt[key(x)]++]=x;
    for(int b=0;b<B;++b)if(start[b+1]-start[b]>1)
        sort(ordered.begin()+start[b],ordered.begin()+start[b+1]);
    minReach[0]=n;maxReach[0]=n;
    for(int i=1;i<=32;++i) {
        minReach[i]=max(U(1),minReach[i-1]/2);
        U v=maxReach[i-1],w=ones[digits(v)];
        maxReach[i]=v<=UINT64_MAX-w ? v+w : UINT64_MAX;
    }
    reverse(minReach,minReach+33);reverse(maxReach,maxReach+33);
    for(int i=0;i<q;++i) {
        U x;scanf("%" SCNu64,&x);
        puts(has(x,x)||dfs(x,x,0)?"YES":"NO");
    }
}
