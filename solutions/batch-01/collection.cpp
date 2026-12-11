#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
static char input[1<<16];
static unsigned in_at, in_end;
inline unsigned readu() {
    unsigned c, x=0;
    do {
        if (in_at==in_end) in_end=fread(input,1,sizeof input,stdin), in_at=0;
        c=input[in_at++];
    } while (c<=32);
    do {
        x=10*x+(c-'0');
        if (in_at==in_end) in_end=fread(input,1,sizeof input,stdin), in_at=0;
        c=in_at<in_end?(unsigned char)input[in_at++]:0;
    } while (c>32);
    return x;
}
using U=uint32_t;
using V=uint64_t;
const int N=100005;
static array<U,4> tree[2*N];  // tag, size, children or low/high mask
static int roots[N], stale[N], free_nodes[2*N], nf, used, ns;
static char output[1<<16];
static unsigned no;

inline void emit(unsigned n){
    if (no+8>=sizeof output) { fwrite(output,1,no,stdout); no=0; }
    auto p=to_chars(output+no,output+sizeof output,n).ptr;
    *p++='\n'; no=p-output;
}
inline int make(U tag,U sz,U a,U b) {
    int u=nf?free_nodes[--nf]:++used;
    tree[u]={tag,sz,a,b};
    return u;
}
inline void discard(int u){ free_nodes[nf++]=u; }
inline U size(int u){return tree[u][1];}
inline V mask(int u){return (V(tree[u][3])<<32)|tree[u][2];}
inline void setmask(int u,V m,U sz){tree[u][1]=sz;tree[u][2]=m;tree[u][3]=m>>32;}
inline int bit(unsigned n){return 1u<<(31-__builtin_clz(n));}

int unite(int a,int b) {
    U ta=tree[a][0], tb=tree[b][0];
    U ba=ta&2047, bb=tb&2047;
    U ka=ta>>11, kb=tb>>11, x=ka^kb;
    U mx=max(ba,bb), s=size(a)+size(b);
    if (x && x>=2*mx) {
        U h=bit(x);
        if (ka&h) swap(a,b);
        return make(((ka&~(2*h-1))<<11)|h,s,a,b);
    }
    if (ba<bb) {swap(a,b);swap(ba,bb);swap(ka,kb);}
    if (ba>bb) {
        int i=2+bool(kb&ba);
        tree[a][i]=unite(tree[a][i],b);
        tree[a][1]=s;
    } else {
        if (!ba) setmask(a,mask(a)|mask(b),s);
        else {
            tree[a][2]=unite(tree[a][2],tree[b][2]);
            tree[a][3]=unite(tree[a][3],tree[b][3]);
            tree[a][1]=s;
        }
        discard(b);
    }
    return a;
}

inline int select64(V m,int k) {
    int x=0;
    for (int h=32;h>0;h>>=1) {
        V left=m&((V(1)<<h)-1);
        int sz=__builtin_popcountll(left);
        if (k>sz) {k-=sz;m>>=h;x+=h;}
        else m=left;
    }
    return x;
}
__attribute__((target("bmi2"))) inline int select_bmi(V m,int k) {
    return __builtin_ctzll(_pdep_u64(V(1)<<(k-1),m));
}
template<bool bmi> inline int selectbit(V m,int k) {
    if constexpr(bmi) return select_bmi(m,k);
    return select64(m,k);
}
template<bool bmi> pair<int,int> split(int u,int k) {
    int s=size(u);
    U tag=tree[u][0];
    if (!(tag&2047)) {
        V m=mask(u);
        V cut=(V(1)<<selectbit<bmi>(m,k+1))-1;
        V a=m&cut,b=m&~cut;
        setmask(u,a,k);
        return {u,make(tag,s-k,b,b>>32)};
    }
    int a=tree[u][2], b=tree[u][3], sz=size(a);
    if (k==sz) {discard(u);return {a,b};}
    if (k<sz) {
        auto [l,r]=split<bmi>(a,k);
        tree[u][2]=r;tree[u][1]=s-k;
        return {l,u};
    }
    auto [l,r]=split<bmi>(b,k-sz);
    tree[u][3]=l;tree[u][1]=k;
    return {u,r};
}
template<bool bmi> inline int kth(int u,int k) {
    while (tree[u][0]&2047) {
        int a=tree[u][2], sz=size(a);
        if (k<=sz) u=a;
        else {k-=sz;u=tree[u][3];}
    }
    return ((tree[u][0]>>11)<<6)+selectbit<bmi>(mask(u),k)+1;
}
template<bool bmi> void solve(int q) {
    while (q--) {
        int t=readu(),i=readu(),j=readu();
        if (t==1) emit(kth<bmi>(roots[i],j));
        else if (t==2) { roots[i]=unite(roots[i],roots[j]); stale[ns++]=j; }
        else {
            auto [l,r]=split<bmi>(roots[i],j);
            roots[i]=l; roots[stale[--ns]]=r;
        }
    }
}
int main(){
    int n=readu(),q=readu();
    for (int i=0;i<n;++i) {
        V m=V(1)<<(i&63);
        roots[i+1]=make((i>>6)<<11,1,m,m>>32);
    }
    if (__builtin_cpu_supports("bmi2")) solve<true>(q);
    else solve<false>(q);
    fwrite(output,1,no,stdout);
}
