#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
static unsigned char ib[1<<20];
static char ob[1<<18];
static unsigned char *in=ib, *limit=ib;
static char *out=ob;
inline void refill() {
    size_t left=limit-in;
    memmove(ib,in,left);
    in=ib;
    limit=ib+left+fread(ib+left,1,sizeof(ib)-left,stdin);
}
inline U readu() {
    do {
        if(limit-in<24) refill();
        while(in<limit && *in<=32) ++in;
    } while(in==limit);
    U x=0;
#if __BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__
    while(limit-in>=8) {
        U v;memcpy(&v,in,8);
        if((((v+0x4646464646464646ULL)|(v-0x3030303030303030ULL))&0x8080808080808080ULL)!=0) break;
        v=(v&0x00ff00ff00ff00ffULL)*10+(v>>8&0x00ff00ff00ff00ffULL)-0x0210021002100210ULL;
        v=(v&0x0000ffff0000ffffULL)*100+(v>>16&0x0000ffff0000ffffULL);
        x=x*100000000+uint32_t(v)*10000+uint32_t(v>>32);
        in+=8;
    }
#endif
    for(;;) {
        while(in<limit && *in>32) x=x*10+(*in++-'0');
        if(in<limit) return x;
        refill();
        if(in==limit) return x;
    }
}
inline void flush() {
    fwrite(ob,1,out-ob,stdout);
    out=ob;
}
inline void putu(U x,char end='\n') {
    if(ob+sizeof(ob)-out<24) flush();
    out=to_chars(out,out+24,x).ptr; *out++=end;
}
constexpr int S=100000;
int sp[S+1],po[S+1],ord[S+1];
int pw(int a,int e,int p) {
    int b=1;
    while(e) {
        if(e&1) b=U(b)*a%p;
        a=U(a)*a%p;
        e>>=1;
    }
    return b;
}
int main() {
    int q=readu();
    for(int p=2;p<=S;++p) if(!sp[p]) {
        sp[p]=p;
        if(p<=316) for(int j=p*p;j<=S;j+=p) if(!sp[j]) sp[j]=p;
    }
    ord[1]=1;po[1]=1;
    for(int n=3;n<=S;n+=2) if(n%5) {
        int p=sp[n], m=n/p, same=sp[m]==p;
        po[n]=same?po[m]*p:p;
        int o=po[n];
        if(o<n) {
            int a=ord[o],b=ord[n/o];
            ord[n]=a/std::gcd(a,b)*b;
        } else if(p==3) ord[n]=n;
        else {
            int f=n-n/p, e=f;
            while(f>1) {
                int k=sp[f];
                while(e%k==0 && pw(10,e/k,n)==1) e/=k;
                do f/=k; while(f%k==0);
            }
            ord[n]=e;
        }
    }
    while(q--) {
        int n=readu(), d=readu();
        n/=gcd(n,d);
        int e=__builtin_ctz(n);
        n>>=e;
        int f=0;
        while(n%5==0) n/=5,++f;
        putu(ord[n],' ');putu(max(e,f));
    }
    flush();
}
