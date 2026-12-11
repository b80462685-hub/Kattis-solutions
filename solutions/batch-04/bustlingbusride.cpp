#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cstdint>
using namespace std;
constexpr int N=100001;constexpr long long ONE=1LL<<32;
unsigned char buf[(1<<16)+16];int pos,sz;
void fillbuf(){int n=sz-pos;memmove(buf,buf+pos,n);sz=n+fread(buf+n,1,(1<<16)-n,stdin);pos=0;buf[sz]=0;}
int readint(){if(pos+8>=sz)fillbuf();while(buf[pos]<=32){if(pos==sz)fillbuf();else ++pos;}if(pos+8>=sz)fillbuf();int x=0;while(buf[pos]>32)x=x*10+buf[pos++]-48;return x;}
int n,b,r,w,d[N],t[N],cnt[N],num,peak;
long long ft[N],bound[N],rides;
int q[N],head,tail;
inline long long prefix(int x){long long z=0;for(;x;x-=x&-x)z+=ft[x];return z;}
inline void inc(int x,long long d){for(;x<=b;x+=x&-x)ft[x]+=d;}
inline long long added(int v){
 long long f=prefix(v);return (f>>32)+(cnt[v]?0:1+num-(int)f);
}
inline void push(int i){int v=t[i];while(head<tail && t[q[tail-1]]<=v)tail--;q[tail++]=i;peak=t[q[head]];rides+=added(v);bool fresh=!cnt[v]++;inc(v,1+fresh*ONE);num++;}
inline void pop(int i){int v=t[i];if(q[head]==i)head++;peak=head<tail?t[q[head]]:0;long long f=prefix(v);bool last=!--cnt[v];rides-=(f>>32)+(last?num-(int)f:0);inc(v,-1-last*ONE);num--;}
int main(){
 n=readint();b=readint();r=readint();w=readint()*2;
 for(int i=1;i<=b;i++)d[i]=d[i-1]+readint();
 for(int i=0;i<n;i++)t[i]=readint();
 int j=n;
 for(int i=n-1;i>=0;i--){
  push(i);long long cross=0;
  while(j>i){
   long long cost=w*rides+d[peak];if(cost<bound[j])break;
   cross=cost;pop(--j);
  }
  if(!cross)cross=w*(rides+added(t[j]))+d[max(peak,t[j])];
  long long ans=j==i?cross:min(cross,bound[j]);
  bound[i]=r+ans;
 }
 printf("%lld\n",bound[0]-r);
}
