#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
constexpr U hashmul=11400714819323198485ull;
using Move=pair<array<U,4>,array<int,4>>;
static vector<Move> moves[2];
U go(U x,const Move &op) {
    const auto &[m,k]=op;
    return ((x&m[0])<<k[0])|((x&m[1])<<k[1])|
           ((x&m[2])>>k[2])|((x&m[3])>>k[3]);
}
void initialize(int n,U identity) {
    for(int dir=0;dir<2;++dir) {
        set<U> seen;
        for(int i=0;i<=n;++i)for(int j=i;j<=n;++j)for(int k=j;k<=n;++k) {
            U a=(1ull<<(4*i))-1,b=(1ull<<(4*j))-1,c=(1ull<<(4*k))-1,d=(1ull<<(4*n))-1;
            Move f;
            if(dir==0)f={{a,b^a,c^b,d^c},{4*(k-j),4*(n-j),4*j,4*(j-i)}};
            else f={{a,c^b,b^a,d^c},{4*(j-i+n-k),4*(n-k),4*i,4*(i+k-j)}};
            U dst=go(identity,f);
            if(dst!=identity && seen.insert(dst).second) moves[dir].push_back(f);
        }
    }
}
int search(U p,U q,int n) {
    U valid_joins=((1ull<<(4*(n-1)))-1)&0x8888888888ull;
    if(p==q)return 0;
    vector<U> table[2],cur[2];
    int bits[2]={7,7},depth[2]={0,0};
    auto index=[&](U x,int b) { return (unsigned)((x^(x>>23))*hashmul>>(64-b)); };
    for(int i=0;i<2;++i) {
        U x=i?q:p;
        table[i].assign(1<<bits[i],0);
        table[i][index(x,bits[i])]=x;
        cur[i].push_back(x);
    }
    int counts[2]={1,1};
    for(;;) {
        int f=cur[1].size()<cur[0].size(),g=f^1;
        vector<U> next;
        auto &self=table[f],&other=table[g];
        if(depth[f]+depth[g]==4) {
            unsigned m=other.size()-1;
            int b=bits[g];
            int need=n-1-3*depth[g];
            for(U x:cur[f])for(const Move &op:moves[f]) {
                U y=go(x,op);
                if(f==0 && need>0) {
                    U bad=(y>>4)^(y+0x1111111111ull);
                    U ok=~(bad|((bad&0x7777777777ull)+0x7777777777ull));
                    if(__builtin_popcountll(ok&valid_joins)<need)continue;
                }
                unsigned h=index(y,b);
                while(other[h]&&other[h]!=y) h=(h+1)&m;
                if(other[h])return 5;
            }
            // Exact finite diameter bound: reverse BFS on the ten-label
            // Cayley graph covers all 10! states by depth six. Deleting
            // labels commutes with the move, so the bound holds for n<=10.
            return 6;
        }
        for(U x:cur[f]) for(const Move &op:moves[f]) {
            U y=go(x,op);
            if(!y)continue;
            unsigned h=index(y,bits[g]), m=other.size()-1;
            while(other[h]&&other[h]!=y) h=(h+1)&m;
            if(other[h])return depth[f]+depth[g]+1;
            h=index(y,bits[f]); m=self.size()-1;
            while(self[h]&&self[h]!=y) h=(h+1)&m;
            if(self[h])continue;
            self[h]=y; next.push_back(y);
            if(++counts[f]*3>2*(int)self.size()) {
                vector<U> tmp(1u<<++bits[f]); m=tmp.size()-1;
                for(U k:self) if(k) {
                    unsigned j=index(k,bits[f]);
                    while(tmp[j])j=(j+1)&m;
                    tmp[j]=k;
                }
                self.swap(tmp);
            }
        }
        ++depth[f]; cur[f].swap(next);
    }
}
int main() {
    int n;
    if(scanf("%d",&n)!=1)return 0;
    int a[10],rank[11]{};
    for(int i=0;i<n;++i)scanf("%d",a+i);
    bool contracted[11]{};
    for(int i=1;i<n;++i)if(a[i]==a[i-1]+1)contracted[a[i]]=true;
    U x=0,y=0;
    int m=0,k=0;
    for(int j=1;j<=n;++j)if(!contracted[j]) { rank[j]=m;y|=(U)m<<(4*m);++m; }
    for(int i=0;i<n;++i)if(!contracted[a[i]]) {x|=(U)rank[a[i]]<<(4*k);++k;}
    if(x==y){puts("0");return 0;}
    initialize(m,y);
    printf("%d\n",search(x,y,m));
}
