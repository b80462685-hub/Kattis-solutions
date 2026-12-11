#include <cstdio>
#include <cstdint>
#include <cstring>
#include <charconv>
#include <algorithm>
#include <unistd.h>
#include <sys/mman.h>
#if !defined(CAVES_SCALAR) && (defined(__x86_64__) || defined(__i386__))
#include <immintrin.h>
#endif
using namespace std;
using U=uint32_t;using L=int64_t;
constexpr int N=20004,M=100004,B=1<<18,K=32768;
static unsigned char buf[B+32],*p=buf,*ep=buf;static bool mapped;
static void refill(){auto n=ep-p;if(mapped){memcpy(buf,p,n);mapped=false;}else memmove(buf,p,n);
 n+=fread(buf+n,1,B-n,stdin);p=buf;ep=p+n;memset(ep,0,32);}
static U num(){
 if(ep-p<8)refill();
 while(*p<=' '){++p;if(p>=ep)refill();}
 U v=0;while(*p>='0'){v=v*10+(*p++-'0');if(p>=ep)refill();}
 return v;
}
static U val[N],need[N],din[N],off[N],posi[N],from[M],adj[M],q[N];static uint16_t to[M];static L best[N];
static char out[7*N+16],*op=out;
static uint64_t ids[N];static unsigned char lens[N];
static bool ordered;
static inline void edge(int t,U x,U y,U c){
 ++need[x];++din[y];from[t]=x<<14|c;to[t]=y;
}
template<bool values> static inline void store3(int t,U x,U y,U w){
 if constexpr(values){val[3*t+1]=x;val[3*t+2]=y;val[3*t+3]=w;}
 else edge(t,x,y,w);
}
#if !defined(CAVES_SCALAR) && (defined(__x86_64__) || defined(__i386__))
alignas(16) static unsigned char tab[8][8][8][2][16];
alignas(16) static unsigned char one[3][24][6][2][16];
alignas(16) static unsigned char packed[8][8][8][2][16];
static void tables(){
 memset(packed,128,sizeof(packed));
 for(int a=1;a<=7;a++)for(int b=1;b<=7;b++)for(int c=1;c<=7;c++){
  int lens[]={a,b,c},s=0;
  for(int j=0;j<3;j++){int n=min(lens[j],5);
   for(int u=0;u<n;u++){int i=s+lens[j]-n+u,o=u==0&&n==5?12+j:4*j+4-n+u;
    packed[a][b][c][i>=16][o]=i<16?i:i-8;
   }s+=lens[j]+1;
  }
 }
 memset(one,255,sizeof(one));
 for(int j=0;j<3;j++)for(int s=0;s<24;s++)for(int len=1;len<=5&&s+len<=24;len++)for(int u=0;u<len;u++){
  int i=s+u,o=u==0 && len==5 ? 12+j : 4*j+4-len+u;one[j][s][len][i>=16][o]=i<16?i:i-8;
 }
 memset(tab,128,sizeof(tab));
 for(int a=1;a<=5;a++)for(int b=1;b<=5;b++)for(int c=1;c<=5;c++){
  int lens[]={a,b,c},s=0;
  for(int j=0;j<3;j++){
   for(int u=0;u<lens[j];u++){
    int i=s+u,o=u==0 && lens[j]==5 ? 12+j : 4*j+4-lens[j]+u;
    tab[a][b][c][i>=16][o]=i<16?i:i-8;
   }
   s+=lens[j]+1;
  }
 }
}
template<bool values> __attribute__((target("sse4.1"))) static void loadfast(int m,int t=0){
 __m128i z=_mm_set1_epi8('0'),lo=_mm_set1_epi8(15);
 for(;t<m;t++){
  if(ep-p<24)refill();
  while(*p<=' '){++p;if(p>=ep)refill();}
  if(ep-p<24)refill();
  __m128i s=_mm_loadu_si128((const __m128i*)p),s8=_mm_loadu_si128((const __m128i*)(p+8));
  unsigned sep=_mm_movemask_epi8(_mm_cmplt_epi8(s,z))|(_mm_movemask_epi8(_mm_cmplt_epi8(s8,z))<<8);
  unsigned mask=sep | (7u<<24);
  int a=__builtin_ctz(mask);mask&=mask-1;
  int b=__builtin_ctz(mask);mask&=mask-1;
  int c=__builtin_ctz(mask);
  int lb=b-a-1,lc=c-b-1;
  __m128i ctrl,ctrh;
  if((unsigned)(a-1)<5&&(unsigned)(lb-1)<5&&(unsigned)(lc-1)<5){
   auto ctl=tab[a][lb][lc];
   ctrl=_mm_load_si128((const __m128i*)ctl[0]);ctrh=_mm_load_si128((const __m128i*)ctl[1]);
  }else{
   unsigned dig=(~sep)&((1u<<24)-1);
   unsigned ends=(sep & (dig<<1))|(7u<<24),starts=(dig & ~(dig<<1) & ~1u)|(7u<<24);
   int ea=__builtin_ctz(ends);ends&=ends-1;
   int eb=__builtin_ctz(ends);ends&=ends-1;c=__builtin_ctz(ends);
   int sb=__builtin_ctz(starts);starts&=starts-1;int sc=__builtin_ctz(starts);
   int wb=eb-sb,wc=c-sc;
   if(ea<1||ea>5||sb>=24||sc>=24||wb<1||wb>5||wc<1||wc>5||c>=24){U x=num(),y=num(),v=num();store3<values>(t,x,y,v);continue;}
   auto A=one[0][0][ea],BB=one[1][sb][wb],C=one[2][sc][wc];
   ctrl=_mm_and_si128(_mm_load_si128((const __m128i*)A[0]),_mm_and_si128(_mm_load_si128((const __m128i*)BB[0]),_mm_load_si128((const __m128i*)C[0])));
   ctrh=_mm_and_si128(_mm_load_si128((const __m128i*)A[1]),_mm_and_si128(_mm_load_si128((const __m128i*)BB[1]),_mm_load_si128((const __m128i*)C[1])));
  }
  {
   __m128i d=_mm_and_si128(lo,_mm_or_si128(_mm_shuffle_epi8(s,ctrl),_mm_shuffle_epi8(s8,ctrh)));
   __m128i high=_mm_mullo_epi32(_mm_cvtepu8_epi32(_mm_srli_si128(d,12)),_mm_set1_epi32(10000));
   __m128i ans=_mm_add_epi32(high,_mm_madd_epi16(_mm_maddubs_epi16(d,_mm_set1_epi16(266)),_mm_set1_epi32(65636)));
   store3<values>(t,_mm_cvtsi128_si32(ans),_mm_extract_epi32(ans,1),_mm_extract_epi32(ans,2));
   p+=c+(p+c<ep);
  }
 }
}
template<bool values> __attribute__((target("avx2,bmi,bmi2"))) static void loadwide(int m){
 unsigned z=0;
 __m256i ZERO=_mm256_set1_epi8('0');
 for(;z+3<=unsigned(m);){
  if(ep-p<96)refill();
  while(*p<=' '){++p;if(p>=ep)refill();}
  if(ep-p<96)break;
  __m256i v0=_mm256_loadu_si256((const __m256i*)p),v1=_mm256_loadu_si256((const __m256i*)(p+32));
  uint64_t sep=uint32_t(_mm256_movemask_epi8(_mm256_cmpgt_epi8(ZERO,v0)))|(uint64_t(uint32_t(_mm256_movemask_epi8(_mm256_cmpgt_epi8(ZERO,v1))))<<32);
  uint64_t ends=sep & (~sep<<1),last=_pdep_u64(256,ends);
  if(!last){loadfast<values>(z+1,z);++z;continue;}
  uint64_t A=_pdep_u64(0x49,ends),BB=_pdep_u64(0x92,ends),C=_pdep_u64(0x124,ends);
  int front=0;
  for(int h=0;h<3;h++){
   int a=__builtin_ctzll(A),b=__builtin_ctzll(BB),c=__builtin_ctzll(C);
   A=_blsr_u64(A);BB=_blsr_u64(BB);C=_blsr_u64(C);
   int f=front,wa=a-f,wb=b-a-1,wc=c-b-1;
   if((unsigned)(wa-1)>=7||(unsigned)(wb-1)>=7||(unsigned)(wc-1)>=7){
    p+=f;loadfast<values>(z+1,z);z++;goto again;
   }
   auto ctl=packed[wa][wb][wc];
   __m128i ctrl=_mm_load_si128((const __m128i*)ctl[0]),ctrh=_mm_load_si128((const __m128i*)ctl[1]);
   __m128i u=_mm_loadu_si128((const __m128i*)(p+f)),w=_mm_loadu_si128((const __m128i*)(p+f+8));
   __m128i raw=_mm_or_si128(_mm_shuffle_epi8(u,ctrl),_mm_shuffle_epi8(w,ctrh));
   __m128i d=_mm_and_si128(_mm_cmpgt_epi8(raw,_mm_set1_epi8(47)),_mm_and_si128(raw,_mm_set1_epi8(15)));
   __m128i hi=_mm_mullo_epi32(_mm_cvtepu8_epi32(_mm_srli_si128(d,12)),_mm_set1_epi32(10000));
   __m128i v=_mm_add_epi32(hi,_mm_madd_epi16(_mm_maddubs_epi16(d,_mm_set1_epi16(266)),_mm_set1_epi32(65636)));
   store3<values>(z++,_mm_cvtsi128_si32(v),_mm_extract_epi32(v,1),_mm_extract_epi32(v,2));
   front=c+1;
  }
  p+=front;
  again:;
 }
 loadfast<values>(m,z);
}

#endif
int main(){
 auto sz=lseek(0,0,SEEK_END);
 if(sz>0 && sz<2000000000){void *a=mmap(nullptr,sz,PROT_READ,MAP_PRIVATE,0,0);if(a!=MAP_FAILED){p=(unsigned char*)a;ep=p+sz;mapped=true;}else lseek(0,0,SEEK_SET);}
 else if(sz>=0)lseek(0,0,SEEK_SET);
#if !defined(CAVES_SCALAR) && (defined(__x86_64__) || defined(__i386__))
 tables();
#endif
 for(int i=1;i<N;i++){char a[8]={};int l=to_chars(a,a+6,i).ptr-a;a[l]=' ';lens[i]=l+1;memcpy(ids+i,a,8);}
 for(int T=num();T--;){
  int n=num(),m=num();memset(need,0,(n+1)*4);memset(din,0,(n+1)*4);memset(best,0,(n+1)*8);ordered=true;
  int nv=0;
#if !defined(CAVES_SCALAR) && (defined(__x86_64__) || defined(__i386__))
  bool wide=__builtin_cpu_supports("avx2")&&__builtin_cpu_supports("bmi2")&&__builtin_cpu_supports("bmi");
  #ifdef CAVES_SSE_ONLY
  wide=false;
  #endif
  bool simd=__builtin_cpu_supports("sse4.1");
  if(wide){loadwide<true>(n/3);nv=n/3*3;}else if(simd){loadfast<true>(n/3);nv=n/3*3;}
#endif
  for(int i=nv+1;i<=n;++i)val[i]=num();
#if !defined(CAVES_SCALAR) && (defined(__x86_64__) || defined(__i386__))
  if(wide)loadwide<false>(m);else if(simd)loadfast<false>(m);else
#endif
  for(int i=0;i<m;i++){U x=num(),y=num(),v=num();edge(i,x,y,v);}
  for(int i=1;i<=n;++i){off[i+1]=off[i]+din[i];posi[i]=off[i];}
  for(int i=0;i<m;++i)adj[posi[to[i]]++]=from[i];
  for(int j=0;j<m&&ordered;j++)ordered=(from[j]>>14)<to[j];
  U h=0,t=0;
  if(ordered){
   for(int y=n;y;--y){L v=((best[y]&-L(K))+L(val[y])*K+y);
    for(U j=off[y];j<off[y+1];++j){U w=adj[j],x=w>>14;best[x]=max(best[x],v-L(w&16383)*K);}
   }
  }else{
   for(int i=1;i<=n;i++)if(!need[i])q[t++]=i;
   while(h<t){
    U y=q[h++];L v=((best[y]&-L(K))+L(val[y])*K+y);
    for(U j=off[y];j<off[y+1];++j){U w=adj[j],x=w>>14;best[x]=max(best[x],v-L(w&16383)*K);q[t]=x;t+=!--need[x];}
   }
  }
  op=out;int cnt=0;
  for(U y=1;y;y=best[y]&(K-1)){memcpy(op,ids+y,8);op+=lens[y];++cnt;}op[-1]='\n';
  char hdr[32],*h1=to_chars(hdr,hdr+14,val[1]+(best[1]>>15)).ptr;
  *h1++=' ';h1=to_chars(h1,hdr+31,cnt).ptr;*h1++='\n';
  fwrite(hdr,1,h1-hdr,stdout);fwrite(out,1,op-out,stdout);
 }

}
