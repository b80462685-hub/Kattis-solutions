#include <bits/stdc++.h>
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
const int N=200005;
static uint64_t by_x[N], by_y[N], tmp[N];
static int col[N], xr[N], prv[N], nxt[N], tail[N], cnt[N+1];
static int fenwick[N+10];
void radix(uint64_t *a, int n) {
    // Coordinates use at most 30 bits. The low word is the point index.
    uint64_t *from=a,*to=tmp;
    for (int s=32;s<62;s+=10) {
        int f[1024]={};
        for (int i=0;i<n;++i) ++f[(from[i]>>s)&1023];
        int p=0;
        for (int &v:f) { int z=v; v=p; p+=z; }
        for (int i=0;i<n;++i) to[f[(from[i]>>s)&1023]++]=from[i];
        swap(from,to);
    }
    memcpy(a,from,n*sizeof(*a));
}

// Fenwick counts only the points strictly below the current y.
int run(int n, int m, int best) {
    for (int x=1;x<=m;++x) fenwick[x]=cnt[x]-cnt[x-(x&-x)];
    auto pref=[&](int x){
        int z=0;
        for (;x;x-=x&-x) z+=fenwick[x];
        return z;
    };
    for (int i=n;i>0;) {
        unsigned y=by_y[i-1]>>32;
        int j=i;
        do {
            int x=xr[(uint32_t)by_y[--j]];
            for (++x;x<=m;x+=x&-x) --fenwick[x];
        } while (j && (by_y[j-1]>>32)==y);
        for (;i>j;) {
            int id=(uint32_t)by_y[--i];
            if (prv[id]<-1) continue;  // A higher point of this color at the same x.
            int a=prv[id], b=nxt[id];
            if (a>=0) nxt[a]=b;
            if (b>=0) prv[b]=a;
            int right=b>=0?pref(xr[b]):j;
            int left=a>=0?pref(xr[a]+1):0;
            best=max(best,right-left);
        }
    }
    return best;
}

int main() {
    int t=readu();
    while (t--) {
        int n=readu(), k=readu();
        for (int i=0;i<n;++i) {
            uint64_t x=readu(),y=readu();
            col[i]=readu();
            by_x[i]=x<<32|i;
            by_y[i]=y<<32|i;
        }
        radix(by_x,n);
        // Keep only the lowest y per (x,color) for the forbidden boundaries.
        fill(tail+1,tail+k+1,-1);
        int m=0, best=0;
        for (int i=0;i<n;) {
            unsigned x=by_x[i]>>32;
            cnt[m]=i;
            do {
                int id=(uint32_t)by_x[i++];
                xr[id]=m;
                int &p=tail[col[id]];
                if (p>=0 && xr[p]==m) {
                    if (by_y[p]<by_y[id]) { prv[id]=-2; continue; }
                    prv[id]=prv[p];
                    prv[p]=-2;
                } else {
                    prv[id]=p;
                    best=max(best,cnt[m]-(p<0?0:cnt[xr[p]+1]));
                }
                if (prv[id]>=0) nxt[prv[id]]=id;
                nxt[id]=-1;
                p=id;
            } while (i<n && (by_x[i]>>32)==x);
            ++m;
        }
        cnt[m]=n;
        for (int c=1;c<=k;++c) best=max(best,n-cnt[xr[tail[c]]+1]);
        radix(by_y,n);
        printf("%d\n",run(n,m,best));
    }
}
