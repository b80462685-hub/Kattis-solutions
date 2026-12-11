#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <bit>
#include <unistd.h>
#include <sys/mman.h>
using namespace std;
using U=uint32_t;using V=uint64_t;using ll=long long;
constexpr int N=200005,R=2*N+8;
static unsigned char ib[8400064];static unsigned char *p;
// Keep a zero guard page for safe eight-byte reads, even at page-aligned EOF.
static void input(){
 auto at=lseek(0,0,SEEK_CUR);if(at>=0){auto end=lseek(0,0,SEEK_END);if(end>at){size_t page=sysconf(_SC_PAGESIZE),sz=end,padded=(sz+page-1)/page*page;void *q=mmap(nullptr,padded+page,PROT_READ,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);if(q!=MAP_FAILED){if(mmap(q,sz,PROT_READ,MAP_PRIVATE|MAP_FIXED,0,0)!=MAP_FAILED){p=(unsigned char*)q+at;return;}munmap(q,padded+page);}}lseek(0,at,SEEK_SET);}
 size_t n=0;while(n+64<sizeof ib){auto z=read(0,ib+n,sizeof ib-n-64);if(z<=0)break;n+=z;}p=ib;
 if(n+64==sizeof ib){size_t cap=n*2;auto *q=(unsigned char*)malloc(cap+64);memcpy(q,ib,n);for(;;){auto z=read(0,q+n,cap-n);if(z<=0)break;n+=z;if(n==cap){cap*=2;q=(unsigned char*)realloc(q,cap+64);}}memset(q+n,0,64);p=q;}
}
inline U d8(V v){v=(v&0x0f0f0f0f0f0f0f0full)*2561>>8;v=(v&0x00ff00ff00ff00ffull)*6553601>>16;return ((v&0xffff0000ffffull)*42949672960001ull)>>32;}
inline U num(){while(*p<=32)++p;p+=*p=='+';
#ifdef SCALAR_DECIMAL
 constexpr bool plain=true;
#else
 constexpr bool plain=endian::native!=endian::little;
#endif
 if constexpr(plain){U x=0;while(*p>32)x=x*10+*p++-'0';return x;}
 V v;memcpy(&v,p,8);V gap=(~v)&0x1010101010101010ull;U x;if(gap){int k=__builtin_ctzll(gap)/8;x=d8(v<<((8-k)*8));p+=k;}else{x=d8(v);p+=8;while(*p>32)x=x*10+*p++-'0';}return x;}
static U cfg[N][2],weights[R],K;static V raw[N],buf[N],keys[R],base,missing,totalW;static int nr;
static U hist[3][2048];static V mass[1024];
static void order(V *v,int n,int off,int bits,int pass){
 int B=1<<bits;memset(hist,0,pass*sizeof hist[0]);for(int i=0;i<n;++i){V x=v[i]>>off;for(int j=0;j<pass;++j){++hist[j][x&(B-1)];x>>=bits;}}
 V *a=v,*b=buf;for(int j=0;j<pass;++j){U s=0;int t=0;for(int k=0;k<B;++k){U h=hist[j][k];hist[j][k]=s;s+=h;t+=h!=0;}if(t<=1)continue;
  for(int i=0;i<n;++i){V x=a[i];b[hist[j][(x>>(off+bits*j))&(B-1)]++]=x;}swap(a,b);}
 if(a!=v)memcpy(v,a,n*sizeof(V));
}
inline void put(V gain,U count){if(count&&gain){keys[nr]=gain;weights[nr++]=count;totalW+=count;}}
// Small/medium groups: most-significant digit buckets bring nearby deficits together.
// Exhausting the digit range or encountering ties is handled exactly, never by hashing.
static void shortsort(V *a,int n,U lo,U hi){
 if(n<=12){for(int i=1;i<n;++i){V x=a[i];int j=i;while(j&&a[j-1]>x){a[j]=a[j-1];--j;}a[j]=x;}return;}
 if(lo==hi)return;
 if(n>=256){order(a,n,0,10,3);return;}
 int bits=n<=40?3:n<=96?4:5,shift=max(0,int(bit_width(lo^hi))-bits),B=1<<bits,ct[32]{},end[32],st[32];V a2[256];
 for(int i=0;i<n;++i)++ct[(U(a[i])>>shift)&(B-1)];
 int o=0;for(int k=0;k<B;++k)st[k]=end[k]=o,o+=ct[k];
 for(int i=0;i<n;++i){V x=a[i];a2[end[(U(x)>>shift)&(B-1)]++]=x;}
 for(int b=0;b<B;++b){int q=st[b],e=end[b];if(e-q>24)sort(a2+q,a2+e);
  else for(int i=q+1;i<e;++i){V x=a2[i];int j=i;while(j>q&&a2[j-1]>x){a2[j]=a2[j-1];--j;}a2[j]=x;}}
 memcpy(a,a2,n*sizeof(V));
}
// For each distinct saturation time, emit the intervening constant marginal
// and one boundary marginal (full-paying survivors plus final remainders).
static void group(V *a,int n,U f,U c){
 if(n==1){U d=c-U(*a);if(!d)return;U q=d/f;put(f,min(K,q));if(q<K)put(d-q*f,1);return;}
 U mn=~U(0),mx=0;bool asc=true,desc=true;for(int i=0;i<n;++i){U s=a[i];mn=min(mn,s);mx=max(mx,s);if(i){asc&=U(a[i-1])<=s;desc&=U(a[i-1])>=s;}}
 if(mn==c)return;
 if(mn==mx){U d=c-mn,q=d/f;put(V(n)*f,min(K,q));if(q<K)put(V(n)*(d-q*f),1);return;}
 // If all hats in this design still pay F at the K-th step, no sorting is necessary.
 if(V(K)*f<=c-mx){put(V(n)*f,K);return;}
 U top=(c-mn-1)/f+1;
 if(n>=5&&top<=U(min(256,2*n))){
  int h[257]{};V rs[257]{};int live=n;
  for(int i=0;i<n;++i){U d=c-U(a[i]);if(!d){--live;continue;}U t=(d-1)/f+1;++h[t];rs[t]+=d-(t-1)*f;}
  U prev=0;for(U t=1;t<=min(K,top);++t)if(h[t]){
   put(V(live)*f,t-prev-1);live-=h[t];put(V(live)*f+rs[t],1);prev=t;}
  if(live)put(V(live)*f,K-prev);
  return;
 }
 if(!asc&&!desc){shortsort(a,n,mn,mx);asc=true;}
 if(asc)reverse(a,a+n);
 int i=0;while(i<n&&U(a[i])==c)++i;U last=0;
 while(i<n){int first=i;U d=c-U(a[i]),t=(d-1)/f+1;if(t>K){put(V(n-i)*f,K-last);break;}
  V rem=0;U cut=(t-1)*f;
  do{rem+=c-U(a[i])-cut;++i;}while(i<n&&V(c-U(a[i]))<=V(cut)+f);
  put(V(n-first)*f,t-last-1);put(V(n-i)*f+rem,1);last=t;
 }
}
// Weighted selection: consume whole higher-valued digit buckets and recurse
// only into the one containing the final required decoration.
static V best(int n,V k){
 V ans=0;if(!n)return 0;
 for(;;){V lo=~V(0),hi=0;for(int i=0;i<n;++i){lo=min(lo,keys[i]);hi=max(hi,keys[i]);}
  if(lo==hi)return ans+k*hi;
  int shift=max(0,int(bit_width(lo^hi))-10);memset(mass,0,sizeof mass);
  for(int i=0;i<n;++i)mass[(keys[i]>>shift)&1023]+=weights[i];
  int cut=1023;while(k>mass[cut])k-=mass[cut--];
  int m=0;for(int i=0;i<n;++i){V v=keys[i];U w=weights[i];int b=(v>>shift)&1023;
   if(b>cut)ans+=v*w;else if(b==cut){keys[m]=v;weights[m++]=w;}}
  if(!shift)return ans+k*keys[0];
  if(k==mass[cut]){for(int i=0;i<m;++i)ans+=keys[i]*weights[i];return ans;}n=m;
 }
}
#ifdef FORCE_GROUP
constexpr bool shortcuts=false;
#else
constexpr bool shortcuts=true;
#endif
static V seen[(N+63)/64];
int main(){input();int n=num(),m=num();K=num();V bound=0;
 for(int i=0;i<m;++i){U f=num(),c=num();cfg[i][0]=f;cfg[i][1]=c;if(K>=U(m)&&bound<=K)bound+=(c-1)/f+1;}
 if(shortcuts&&K>=U(m)&&bound<=K){V total=0;for(int i=0;i<n;++i){U t=num()-1;num();total+=cfg[t][1];}printf("%llu\n",(unsigned long long)total);return 0;}
 bool unique=shortcuts&&n<=m,sorted=true;U last=0,loType=~U(0),hiType=0;for(int i=0;i<n;++i){U t=num()-1,s=num();raw[i]=(V(t)<<32)|s;
  if(unique){V b=V(1)<<(t&63);V &x=seen[t>>6];unique=!(x&b);x|=b;}sorted&=t>=last;last=t;loType=min(loType,t);hiType=max(hiType,t);base+=s;if(!missing)missing=cfg[t][1]!=s;}
 if(shortcuts&&!missing){printf("%llu\n",(unsigned long long)base);return 0;}
 if(shortcuts&&loType==hiType){V total=0,inc=V(K)*cfg[loType][0],c=cfg[loType][1];for(int i=0;i<n;++i)total+=min(c,U(raw[i])+inc);printf("%llu\n",(unsigned long long)total);return 0;}
 if(unique){
  for(int i=0;i<n;++i){U t=raw[i]>>32,f=cfg[t][0],d=cfg[t][1]-U(raw[i]),q=d/f;put(f,min(K,q));if(q<K)put(d-q*f,1);}
 }else{
 if(!sorted)order(raw,n,32,9,2);
 for(int i=0;i<n;){int j=i+1;U t=raw[i]>>32;while(j<n&&(raw[j]>>32)==t)++j;group(raw+i,j-i,cfg[t][0],cfg[t][1]);i=j;}
 }
 V gain;if(K>=totalW){gain=0;for(int i=0;i<nr;++i)gain+=keys[i]*weights[i];}else gain=best(nr,K);
 printf("%llu\n",(unsigned long long)(base+gain));return 0;
}
