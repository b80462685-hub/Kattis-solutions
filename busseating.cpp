#include <algorithm>
#include <bit>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace std;
using U = uint64_t;

static unsigned char ib[65537], *cur=ib, *endin=ib;
void refill() { cur=ib; endin=ib+fread(ib,1,65536,stdin); *endin=0; }
int num() {
    unsigned char *z=cur; int v=0;
    while (*z<=32) {
        if (z<endin) { ++z; continue; }
        refill(); z=ib;
    }
    for (;;) {
        while (*z>32) { v=v*10+(*z-'0'); ++z; }
        if (z<endin) { cur=z+1; return v; }
        refill(); z=ib;
        if (z==endin) return v;
    }
}

static U dec[40000], b[32][3125], t[32][49], root[32];
static unsigned char len[40000];
static char out[1600000];
static int load[200000], cnt[32], lo[32], hi[32];

// Toggle a row in one occupancy layer; the upper masks index nonempty words.
void flip(int l,int x) {
    int w=x>>6, g=w>>6;
    U u=b[l][w]; b[l][w]^=U(1)<<(x&63);
    if (u && b[l][w]) return;
    U v=t[l][g]; t[l][g]^=U(1)<<(w&63);
    if (!v || !t[l][g]) root[l]^=U(1)<<g;
}
int extreme(int l,bool last) {
    U R=root[l]; int g=last?63-countl_zero(R):countr_zero(R);
    U T=t[l][g]; int w=64*g+(last?63-countl_zero(T):countr_zero(T));
    U B=b[l][w]; return 64*w+(last?63-countl_zero(B):countr_zero(B));
}
int near(int l,int x) {
    int w=x>>6, g=w>>6, s=x&63, o=w&63;
    U v=b[l][w], left=v&(~U(0)>>(63-s)), right=v&(~U(0)<<s);
    int a=-1000000, c=1000000;
    if (left) a=64*w+63-countl_zero(left);
    if (right) c=64*w+countr_zero(right);
    if (!left && c-x>s) {
        U u=t[l][g]&((U(1)<<o)-1); int h=g;
        if (!u) { U r=root[l]&((U(1)<<g)-1); if (r) h=63-countl_zero(r), u=t[l][h]; }
        if (u) { int j=64*h+63-countl_zero(u); a=64*j+63-countl_zero(b[l][j]); }
    }
    if (!right && x-a>=64-s) {
        U u=t[l][g]&((~U(0)<<o)<<1); int h=g;
        if (!u) { U r=root[l]&((~U(0)<<g)<<1); if (r) h=countr_zero(r), u=t[l][h]; }
        if (u) { int j=64*h+countr_zero(u); c=64*j+countr_zero(b[l][j]); }
    }
    return x-a<=c-x?a:c;
}
int main(){int n=num(),k=num(),m=num(),C=num(),W=(n+63)/64; char *o=out;
    bool cache=n<=40000 && 8*n<=m;
    if (cache) for (int i=0;i<n;++i) {
        char *z=(char*)&dec[i], *e=to_chars(z,z+7,i+1).ptr;
        *e++=' '; len[i]=e-z;
    }
    for (int w=0;w<W;w++) {
        b[0][w]=~U(0); t[0][w>>6]|=U(1)<<(w&63); root[0]|=U(1)<<(w>>6);
    }
    if (n&63) b[0][W-1]=(U(1)<<(n&63))-1;
    cnt[0]=n; lo[0]=0; hi[0]=n-1;
    int low=0, L=bit_width(unsigned(C/(C-n+1)));
    bool only=k==1 || C>2*(n-1);
    for (int j=0;j<m;j++) {
        int x=num()-1,best=x,bp=load[x];
        if (low!=bp) {
            if (only) {
                int l=low&31; best=x<=lo[l]?lo[l]:x>=hi[l]?hi[l]:near(l,x);
            } else {
                // All loads lie in [low,low+L]; low 18 bits break utility ties.
                int shift=L+18;
                U key=bp<k?((U(C)<<(shift-(bp-low)))+(200000-x)):0;
                for (int q=low;q<bp;q++,shift--) {
                    if ((U(C)<<shift)+200000<=key) break;
                    int l=q&31;
                    if (!cnt[l]) continue;
                    int y=x<=lo[l]?lo[l]:x>=hi[l]?hi[l]:near(l,x);
                    U v=(U(C-abs(x-y))<<shift)+(200000-y);
                    if (v>key) key=v,best=y;
                }
            }
        }
        int q=load[best]++, l=q&31;
        --cnt[l]; flip(l,best);
        if (cnt[l]) {
            if (lo[l]==best) lo[l]=extreme(l,false);
            if (hi[l]==best) hi[l]=extreme(l,true);
        }
        if (q+1<k) {
            l=(q+1)&31;
            if (!cnt[l]) lo[l]=hi[l]=best;
            else { lo[l]=min(lo[l],best); hi[l]=max(hi[l],best); }
            ++cnt[l]; flip(l,best);
        }
        if (!cnt[low&31]) ++low;
        if (cache) { memcpy(o,&dec[best],8); o+=len[best]; }
        else { o=to_chars(o,o+8,best+1).ptr; *o++=' '; }
    }
    o[-1]='\n'; fwrite(out,1,o-out,stdout);
}
