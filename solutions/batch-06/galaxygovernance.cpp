#include <cstdio>
#include <cstdint>
#include <cstring>
#include <charconv>
#include <algorithm>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <immintrin.h>
using namespace std;
constexpr int N=200005,M=500005,B=1<<18;
alignas(16) static unsigned char shuffle16[16][16][16], spaces[7][16][7][16];
static unsigned char buf[B+32],*p,*endp;
static bool mapped;
static void refill(){
 int left=int(endp-p);
 if(mapped){
  if(left>16)return;
  memcpy(buf,p,left); memset(buf+left,0,32); mapped=false;p=buf;endp=buf+left;return;
 }
 memmove(buf,p,left);
 int got=fread(buf+left,1,B-left,stdin);
 p=buf;endp=buf+left+got;memset(endp,0,32);
}
static int number(){
 while(true){if(p>=endp)refill();if(*p>' ')break;++p;}
 int v=0;
 while(true){if(p>=endp){refill(); if(p==endp)break;}if(*p<'0')break;v=v*10+(*p++-'0');}
 return v;
}
static int xx[M],yy[M],de[N],off[N],pos[N],ed[M*2],q[N], col[N],mark[N+2];
__attribute__((target("ssse3"))) static void loadpairs(int m){
 for(int i=1;i<=6;++i)for(int j=i+2;j<=i+7;++j){
  auto t=shuffle16[i][j]; memset(t,128,16);
  for(int h=0;h<i;++h)t[8-i+h]=h;
  for(int h=i+1;h<j;++h)t[16-j+h]=h;
 }
 for(int i=1;i<=6;++i)for(int start=i+2;start<15;++start)
  for(int len=1;len<=6 && start+len<16;++len){
   auto t=spaces[i][start][len];memset(t,128,16);
   for(int h=0;h<i;h++)t[8-i+h]=h;
   for(int h=0;h<len;h++)t[16-len+h]=start+h;
  }
 const __m128i a=_mm_set1_epi16(266), b=_mm_set1_epi32(65636), c=_mm_set1_epi16(0x000f0f),z=_mm_set1_epi8('0');
 for(int t=0;t<m;t++){
  if(p>=endp)refill();
  while(*p<=' '){++p;if(p>=endp)refill();}
  if(endp-p<16)refill();
  __m128i s=_mm_loadu_si128((const __m128i*)p);
  unsigned mask=_mm_movemask_epi8(_mm_cmplt_epi8(s,z))|65536;
  int i=__builtin_ctz(mask);mask&=mask-1;
  int j=__builtin_ctz(mask|65536);
  int x,y;
  unsigned char *sh=nullptr;
  if(i>=1&&i<=6){
   if(j>=i+2&&j<=i+7)sh=shuffle16[i][j];
   else{
    unsigned digits=(~(unsigned)_mm_movemask_epi8(_mm_cmplt_epi8(s,z)))&65535u;
    int start=__builtin_ctz((digits & (~0u<<i))|65536);
    j=__builtin_ctz((mask & (~0u<<start))|65536);
    if(start<15 && j<16 && j>start && j-start<=6)sh=spaces[i][start][j-start];
   }
  }
  if(sh){
   s=_mm_shuffle_epi8(_mm_and_si128(s,c),_mm_load_si128((const __m128i*)sh));
   s=_mm_madd_epi16(_mm_maddubs_epi16(s,a),b);
   alignas(16) unsigned w[4]; _mm_store_si128((__m128i*)w,s);
   x=w[0]*10000+w[1];y=w[2]*10000+w[3];
   p+=j+(p+j<endp);
  }else{x=number();y=number();}
  xx[t]=x;yy[t]=y;++de[x];++de[y];
 }
}
static char out[7*N];static unsigned char lowcol[N];
int main(){
 auto bytes=lseek(0,0,SEEK_END);
 if(bytes>0 && bytes<=1000000000){
  void *a=mmap(nullptr,bytes,PROT_READ,MAP_PRIVATE,0,0);
  if(a!=MAP_FAILED){p=(unsigned char*)a;endp=p+bytes;mapped=true;}
  else lseek(0,0,SEEK_SET);
 } else if(bytes>=0)lseek(0,0,SEEK_SET);
 if(!p){p=endp=buf;refill();}
 int n=number(),m=number(),k=number();
 if(k==n-1){for(int i=1;i<=n;++i)col[i]=i;}
 else if(m==0){for(int i=1;i<=n;++i)col[i]=1;}
 else{
  if(__builtin_cpu_supports("ssse3"))loadpairs(m);
  else for(int i=0;i<m;i++){int x=number(),y=number();xx[i]=x;yy[i]=y;de[x]++;de[y]++;}
  for(int i=1;i<=n;++i){off[i+1]=off[i]+de[i];pos[i]=off[i];}
  for(int i=0;i<m;++i){int x=xx[i],y=yy[i];ed[pos[x]++]=y;ed[pos[y]++]=x;}
  int head=0,tail=0;
  for(int i=1;i<=n;++i)if(de[i]<=k)q[tail++]=i;
  while(head<tail){
   int v=q[head++];
   if(head+8<tail){
    __builtin_prefetch(ed+off[q[head+7]]);
    for(int j=off[v];j<off[v+1];j++){int w=ed[j];q[tail]=w;tail+=(--de[w]==k);}
   }else{
    for(int j=off[v];j<off[v+1];j++){int w=ed[j];if(--de[w]==k)q[tail++]=w;}
   }
  }
  if(k<63){
   for(int h=n;h-->0;){int v=q[h];
    if(h>8)__builtin_prefetch(ed+off[q[h-8]]);
    uint64_t bits=1;
    for(int j=off[v];j<off[v+1];j++) bits|=1ull<<lowcol[ed[j]];
    lowcol[v]=__builtin_ctzll(~bits);
   }
   for(int i=1;i<=n;++i)col[i]=lowcol[i];
  }else{
   for(int h=n;h-->0;){int v=q[h],a=1;
    for(int j=off[v];j<off[v+1];j++) mark[col[ed[j]]]=v;
    while(mark[a]==v)++a;
    col[v]=a;
   }
  }
 }
 char *s=out;
 for(int i=1;i<=n;++i){int c=col[i]; if(c<10)*s++='0'+c;else s=to_chars(s,s+6,c).ptr;*s++=' ';}
 s[-1]='\n';fwrite(out,1,s-out,stdout);
}
