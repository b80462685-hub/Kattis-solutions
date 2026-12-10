#include <bits/stdc++.h>
using namespace std;

static char in[1<<16];
static unsigned ip,ie;
static inline unsigned ch() {
    if(ip==ie) {ie=fread(in,1,sizeof(in),stdin); ip=0;}
    return ip==ie ? 0 : (unsigned char)in[ip++];
}
static inline unsigned read() {
    unsigned c=ch(),v=0;
    while(c<=32 && c) c=ch();
    while(c>32) {v=10*v+(c-'0'); c=ch();}
    return v;
}
const int N=1000000, K=1024;
static unsigned booth[N], btmp[N], cnt[K][3];
static uint64_t people[N], ptmp[N];

template<int S, int Shift, typename T>
static inline void pass(T *a,T *b,int n) {
    unsigned bucket[K];
    for(int j=0,s=0;j<K;++j) {
        bucket[j]=s; s+=cnt[j][S];
    }
    for(int i=0;i<n;++i) {
        T x=a[i]; b[bucket[(x>>(Shift+10*S))&(K-1)]++]=x;
    }
}
template<int Shift,typename T> static void order(T *&a,T *b,int n) {
    if(n<4096) {sort(a,a+n);return;}
    memset(cnt,0,sizeof(cnt));
    for(int i=0;i<n;++i) {
        unsigned x=a[i]>>Shift;
        ++cnt[x&(K-1)][0];++cnt[(x>>10)&(K-1)][1];++cnt[x>>20][2];
    }
    pass<0,Shift>(a,b,n);pass<1,Shift>(b,a,n);pass<2,Shift>(a,b,n);
    a=b;
}
int main() {
    int m=read();
    for(int i=0;i<m;++i) booth[i]=read();
    int x=read(), y=read(), n=read();
    if(m>n) {puts("0");return 0;}
    int k=0;
    for(int i=0;i<n;++i) {
        int r=read(),c=read();
        if(r<=x+abs(c-y)) people[k++]=((uint64_t)c<<32)|r;
    }
    if(m>k) {puts("0");return 0;}
    if(m==1) {
        int ans=0,b=booth[0],lim=x+abs(y-b);
        for(int i=0;i<k;++i) ans+=(int)people[i]+abs((int)(people[i]>>32)-b)<=lim;
        printf("%d\n",ans);
        return 0;
    }
    unsigned *b=booth;
    uint64_t *a=people;
    order<0>(b,btmp,m);
    order<32>(a,ptmp,k);
    int ans=INT_MAX,j=0;
    for(int i=0;i<m;++i) {
        int z=b[i], hi=(i+1<m)?(z+b[i+1])/2:INT_MAX, lim=x+abs(y-z);
        int start=j;
        while(j<k && int(a[j]>>32)<=hi) ++j;
        if(j-start<ans) {
            int good=0;
            for(int p=start;p<j;++p) good+=(int)a[p]+abs((int)(a[p]>>32)-z)<=lim;
            ans=min(ans,good);
        } else {
            int good=0;
            for(int p=start;p<j && good<ans;++p) good+=(int)a[p]+abs((int)(a[p]>>32)-z)<=lim;
            ans=min(ans,good);
        }
        if(!ans) break;
    }
    printf("%d\n",ans);
}
