#include <algorithm>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
using namespace std;using U=uint64_t;
const int N=1000000;alignas(2097152) int a[N+2];U bits[15627],m1[246],m2[5],top;
const char *beg,*endp;
void input(){off_t len=lseek(0,0,SEEK_END);if(len>0){lseek(0,0,SEEK_SET);void*v=mmap(nullptr,len,PROT_READ,MAP_PRIVATE,0,0);if(v!=MAP_FAILED){beg=(const char*)v;endp=beg+len;}}
 madvise(a,sizeof(a),MADV_HUGEPAGE);}
int slow(const char*&p){while(p<endp&&*p<=32)p++;int v=0;if(p<endp&&*p=='+')p++;while(p<endp&&*p>32)v=v*10+(*p++-'0');return v;}
inline U word(const char*p){U x;memcpy(&x,p,8);if constexpr(endian::native==endian::big)x=byteswap(x);return x;}
inline int compact(U x){x&=0x0f0f0f0f0f0f0f0full;x=(x*10+(x>>8))&0x00ff00ff00ff00ffull;x=(x*100+(x>>16))&0x0000ffff0000ffffull;return uint32_t(x)*10000+(x>>32);}
inline int fwd(const char*&p){for(;;){while(*p<=32)p++;U x=word(p);int z=countr_zero((~x)&0x1010101010101010ull)/8;if(!z){p++;continue;}p+=z;if(z==8){int v=compact(x);while(*p>32)v=v*10+(*p++-'0');p++;return v;}p++;return compact(x<<(8*(8-z)));}}
inline int rev(const char*&p){while(p[-1]<=32)p--;U x=word(p-8);int z=countl_zero((~x)&0x1010101010101010ull)/8;p-=z;if(z==8){int v=compact(x),hi=0,m=1;while(p[-1]>32){int d=*--p-'0';if(d>=0)hi+=d*m;if(m<100)m*=10;}p--;return v+hi*100000000;}p--;return compact(x&(~0ull<<(8*(8-z))));}
void ones(U*s,int n){int q=n>>6;fill(s,s+q,~0ull);s[q]=n%64?(1ull<<(n%64))-1:0;}
int highest(int n){return (n+63)>>6;}
int take(int p){int w=p>>6;U v=bits[w]&(~0ull<<(p&63));if(!v){int j=w>>6;U z=m1[j]&(~1ull<<(w&63));if(!z){int k=j>>6;U y=m2[k]&(~1ull<<(j&63));if(!y){U h=top&(~1ull<<k);if(!h)return -1;k=countr_zero(h);y=m2[k];}j=k*64+countr_zero(y);z=m1[j];}w=j*64+countr_zero(z);v=bits[w];}
 int b=countr_zero(v);if(!(bits[w]^=1ull<<b)){int j=w>>6;if(!(m1[j]^=1ull<<(w&63))){int k=j>>6;if(!(m2[k]^=1ull<<(j&63)))top^=1ull<<k;}}return 64*w+b;}
int leftn,hi;
void init(int n){int nw=highest(n),n1=highest(nw),n2=highest(n1);ones(bits,n);ones(m1,nw);ones(m2,n1);top=(1ull<<n2)-1;leftn=n;hi=n-1;}
inline bool suffix(int i){int x=a[i],y=x,from=0;for(int j=i-1;j>=0;j--){x=min(x,a[j]);y=max(y,a[j]);int r=max(from,y-x-1);if(r>hi)break;int z=take(r);if(z<0)break;if(!--leftn)return true;if(z==hi)while(!(bits[hi>>6]>>(hi&63)&1))hi--;from=z+1;}return false;}
bool smallok(int m,int lim){uint32_t free=(1u<<lim)-1;
 for(int i=1;i<m;i++){if(abs(a[i]-a[i-1])>lim)continue;int x=a[i],y=x;for(int j=i-1;j>=0;j--){x=min(x,a[j]);y=max(y,a[j]);int r=max(0,y-x-1);if(r>=lim)break;uint32_t q=free&(~0u<<r);if(!q)break;free^=q&-q;if(!free)return true;}}return false;}
inline int twice(int i,int t){int x=a[i],lo=min(x,a[i-1]),hi=max(x,a[i-1]);return (hi-lo<=t)+(max(hi,a[i-2])-min(lo,a[i-2])<=t);}
bool solve(int n){if(n<3)return false;int cap=n,len=3;while(len*(len-1)/2<n)len++;for(int q=0;q<32;q++){int j=(n-len)*q/31,lo=a[j],hi=a[j];for(int i=j+1;i<j+len;i++)lo=min(lo,a[i]),hi=max(hi,a[i]);cap=min(cap,hi-lo-1);if(cap<1)return true;}if(!smallok(n,min(cap,24)))return false;if(cap<=24)return true;

 for(int pass=0;pass<3&&cap>n/64;pass++){int t=cap/2,s=0;for(int j=0;j<64;j++)s+=twice(2+(n-3)*j/63,t);if((long long)s*n<48ll*cap)break;int got=(abs(a[1]-a[0])<=t);for(int j=2;j<n;j++)got+=twice(j,t);if(got<cap)break;cap=t-1;}if(cap<1)return true;init(cap);for(int j=1;j<n;j++)if(suffix(j))return true;return false;}
char pipebuf[(1<<16)+8];const char *r,*e;
void more(){int n=read(0,pipebuf,1<<16);r=pipebuf;e=r+max(n,0);}
inline int streamnum(){for(;;){if(r==e){more();if(r==e)return 0;}if(*r<=32||*r=='+'){r++;continue;}break;}
 int v=0;if(e-r>=8){U x=word(r);int len=countr_zero((~x)&0x1010101010101010ull)/8;r+=len;if(len<8){r++;return compact(x<<(8*(8-len)));}v=compact(x);}
 for(;;){if(r==e){more();if(r==e)return v;}int c=*r++;if(c<=32)return v;v=v*10+c-'0';}}
const int CAP=1<<16;char buf[CAP+64];int stash[CAP/2+8];
int decode(const char *lo,const char*hi,int count){
 int *v=stash+CAP/2+8;
 while(hi-lo>=24){while(lo<hi&&*lo<=32)lo++;while(lo<hi&&hi[-1]<=32)hi--;if(hi-lo<24)break;a[count++]=fwd(lo);if(hi-lo>10)*--v=rev(hi);}
 while(lo<hi){while(lo<hi&&*lo<=32)lo++;if(lo>=hi)break;int x=0;if(*lo=='+')lo++;while(lo<hi&&*lo>32)x=x*10+(*lo++-'0');a[count++]=x;}
 int cnt=int(stash+CAP/2+8-v);memcpy(a+count,v,cnt*sizeof(int));return count+cnt;
}
bool pipework(){
#if defined(F_SETPIPE_SZ) && !defined(DEFAULT_PIPE)
 fcntl(0,F_SETPIPE_SZ,1<<20);
#endif
 int n=streamnum();if(n<3)return false;int count=0,s=e-r;char*b=buf+16;memset(buf,' ',16);memcpy(b,r,s);bool eof=false,tested=false;
 for(;;){int w=s;if(!eof)while(w&&b[w-1]>32)w--;if(w){b[s]=' ';count=decode(b,b+w,count);}
  if(!tested&&count>=1800){int mn=a[0],mx=a[0];for(int i=1;i<1800;i++)mn=min(mn,a[i]),mx=max(mx,a[i]);if(mx-mn<=1)return true;tested=true;}
  if(eof||count==n)break;
  int tail=s-w;if(tail==CAP){w+=CAP-12;tail=12;}memmove(b,b+w,tail);int z=read(0,b+tail,CAP-tail);s=tail+max(0,z);eof=z<=0;
 }return solve(n);}
bool run(){input();if(!beg)return pipework();
 const char*p=beg,*q=endp;int n=slow(p);if(n<100){for(int i=0;i<n;i++)a[i]=slow(p);}else{for(int j=0;j<n/2;j++){a[j]=fwd(p);a[n-1-j]=rev(q);}if(n&1)a[n/2]=fwd(p);}return solve(n);}
int main(){puts(run()?"stable":"unstable");return 0;}
