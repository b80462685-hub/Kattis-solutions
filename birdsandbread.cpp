#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>
using namespace std;

static unsigned char ib[1<<16];
static unsigned ip,ie;
static inline int gc(){
    if(ip==ie){ie=fread(ib,1,sizeof ib,stdin);ip=0;if(!ie)return 0;}
    return ib[ip++];
}
static inline int read(){
    int c=gc();while(c<=32)c=gc();
    int sign=1;if(c=='-'){sign=-1;c=gc();}
    int x=c-'0';while((c=gc())>32)x=x*10+c-'0';
    return sign*x;
}
static char out[1200000];
static unsigned op;
static inline void print(unsigned x){
    char a[12];int m=0;
    do{a[m++]=char('0'+x%10);x/=10;}while(x);
    while(m)out[op++]=a[--m];
    out[op++]='\n';
}

static int ts[2000], xs[2000], ys[2000], query[100000];
static uint32_t events[1999000], tmp[1999000];
static unsigned countby[3][2048];

int main(){
    int tests=read();
    while(tests--){
        int n=read(),q=read();
        for(int i=0;i<n;++i){ts[i]=read();xs[i]=read();ys[i]=read();}
        for(int i=0;i<q;++i)query[i]=read();
        int last=query[q-1], first=query[0], e=0, permanent=0;
        for(int j=1;j<n && ts[j]<=last;++j){
            int tj=ts[j],xj=xs[j],yj=ys[j];
            for(int i=0;i<j;++i){
                long long dx=xj-xs[i],dy=yj-ys[i],d2=dx*dx+dy*dy;
                long long dt=tj-ts[i];
                if(d2<dt*dt)continue;
                if(d2==dt*dt){
                    if(tj<first)++permanent;
                    else events[e++]=(uint32_t(tj-first)<<2)|2;
                    continue;
                }
                int sum=tj+ts[i];
                long long reach=2LL*last-sum;
                if(d2>reach*reach)continue;
                long long early=2LL*first-sum;
                if(early>0 && d2<early*early){permanent+=2;continue;}
                // Conversion to double can round d2, so verify using integers.
                int t=(sum+(long long)sqrt((double)d2))/2;
                long long s=2LL*t-sum;
                if(s*s<d2 || s<0){++t;s+=2;}
                if(t<first)permanent+=2;
                else events[e++]=(uint32_t(t-first)<<2)|(s*s==d2);
            }
        }
        uint32_t *a=events,*b=tmp;
        if(e<2048)sort(a,a+e);
        else{
            unsigned hi=0;
            for(int i=0;i<e;++i){
                unsigned x=a[i];hi|=x;
                ++countby[0][x&2047];++countby[1][x>>11&2047];++countby[2][x>>22];
            }
            for(int shift=0;shift<32 && hi>>shift;shift+=11){
                auto c=countby[shift/11];
                unsigned s=0;
                for(int j=0;j<2048;++j){unsigned z=c[j];c[j]=s;s+=z;}
                for(int i=0;i<e;++i){unsigned x=a[i];b[c[x>>shift&2047]++]=x;}
                swap(a,b);
            }
            for(auto &c:countby)fill(c,c+2048,0);
        }
        int p=0;
        for(int i=0;i<q;++i){
            unsigned t=query[i]-first;
            while(p<e && (a[p]>>2)<t){
                permanent+=2-(a[p]&2)/2;++p;
            }
            int exact=0;
            while(p<e && (a[p]>>2)==t){
                permanent+=2-(a[p]&2)/2; exact+=a[p]&1; ++p;
            }
            print(permanent-exact);
        }
    }
    fwrite(out,1,op,stdout);
}
