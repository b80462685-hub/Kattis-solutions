#include <algorithm>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/mman.h>
#include <unistd.h>
#if defined(__SSE2__)
#include <emmintrin.h>
#include <tmmintrin.h>
#endif
using namespace std;
using u32=uint32_t;using u64=uint64_t;
const int S=1000002,MOD=1000000007;
alignas(2097152) int val[S],col[S],off[S],freq[S];u32 spine[(S+31)/32];int n,d,k;
const char *base,*limitp;
void input(){off_t len=lseek(0,0,SEEK_END);if(len>0){lseek(0,0,SEEK_SET);void*v=mmap(nullptr,len,PROT_READ,MAP_PRIVATE,0,0);if(v!=MAP_FAILED){base=(const char*)v;limitp=base+len;}}
 if(!base){size_t cap=1<<25,s=0;char *v=nullptr;if(posix_memalign((void**)&v,1<<21,cap))exit(1);madvise(v,cap,MADV_HUGEPAGE);for(;;){s+=fread(v+s,1,cap-s,stdin);if(s<cap)break;cap*=2;v=(char*)realloc(v,cap);}base=v;limitp=v+s;}
 for(auto p:{val,col,off,freq})madvise(p,sizeof(val),MADV_HUGEPAGE);}
int slow(const char*&p){while(p<limitp&&*p<=32)p++;int v=0;if(p<limitp&&*p=='+')p++;while(p<limitp&&*p>32)v=v*10+(*p++-'0');return v;}
inline int compact(u64 x){x&=0x0f0f0f0f0f0f0f0full;x=(x*10+(x>>8))&0x00ff00ff00ff00ffull;x=(x*100+(x>>16))&0x0000ffff0000ffffull;return u32(x)*10000+(x>>32);}
inline u64 rawf(const char*&p){for(;;){while(*p<=32)p++;u64 x;memcpy(&x,p,8);if constexpr(endian::native==endian::big)x=byteswap(x);int len=countr_zero((~x)&0x1010101010101010ull)/8;if(!len){p++;continue;}if(len==8){while(*p=='0')p++;if(*p<=32){p++;return 0;}continue;}p+=len+1;return x<<(8*(8-len));}}
inline u64 rawr(const char*&p){while(p[-1]<=32)p--;u64 x;memcpy(&x,p-8,8);if constexpr(endian::native==endian::big)x=byteswap(x);int len=countl_zero((~x)&0x1010101010101010ull)/8;if(len==8){p-=8;while(p[-1]>32)p--;p--;return x;}p-=len+1;return x&(~0ull<<(8*(8-len)));}
inline int fwd(const char*&p){return compact(rawf(p));}
inline void quad(const char*&al,const char*&bl,const char*&ar,const char*&br,int *v){u64 a=rawf(al),b=rawf(bl),c=rawr(ar),e=rawr(br);
#if defined(__SSE2__) && !defined(SCALAR)
 __m128i U=_mm_set_epi64x(b,a),V=_mm_set_epi64x(e,c),mask=_mm_set1_epi16(15),d=_mm_set1_epi32((1<<16)+100);
 auto pairs=[&](__m128i x){__m128i lo=_mm_and_si128(x,mask),hi=_mm_and_si128(_mm_srli_epi16(x,8),mask);return _mm_madd_epi16(_mm_add_epi16(_mm_add_epi16(_mm_slli_epi16(lo,1),_mm_slli_epi16(lo,3)),hi),d);};
 _mm_storeu_si128((__m128i*)v,_mm_madd_epi16(_mm_packs_epi32(pairs(U),pairs(V)),_mm_set1_epi32((1<<16)+10000)));
#else
 v[0]=compact(a);v[1]=compact(b);v[2]=compact(c);v[3]=compact(e);
#endif
}
inline bool layer(int x,int h){int m=off[x],z=(h==0);if(m&z)return false;off[x]=max(m>>1,h)*2+((m&1)|z);val[k]=h;col[k]=x;k+=!z;return true;}
inline bool add(int a,int b){int t=d+a-b,h=a-(t>>1);return !(t&1)&&unsigned(t)<=2u*d&&unsigned(h)<=unsigned(n-d-1)&&layer(t>>1,h);}
inline bool path(int a,int b){if(unsigned(a)>unsigned(d)||a+b!=d)return false;u32 bit=1u<<(a&31), &m=spine[a>>5];if(m&bit)return false;m|=bit;return true;}
int pw(int v,int n){u64 a=v,r=1;while(n){if(n&1)r=r*a%MOD;n>>=1;if(n)a=a*a%MOD;}return r;}
int powers[S];
int finish(){if(k!=n-d-1)return 0;if(!k)return 1;int used=0,deep=0;for(int x=0;x<=d;x++){int len=off[x]>>1;off[x]=used;freq[used]=int(1u<<31);used+=len;deep|=len;if(used>k)return 0;}if(deep<2)return 1;
 for(int j=0;j<k;j++)freq[off[col[j]]+val[j]-1]++;
 if(used==k){for(int i=0;i<used;i++)if(!(freq[i]&0x7fffffff))return 0;return 1;}
 int prev=1,largest=1;for(int i=0;i<used;i++){int z=freq[i],c=z&0x7fffffff;if(!c)return 0;int b=z<0?1:prev;powers[b]+=c;largest=max(largest,b);prev=c;}u64 res=1;
 for(int i=2;i<=largest;i++)if(powers[i])res=res*pw(i,powers[i])%MOD;
 return res;}
#if defined(__x86_64__) && !defined(PORTABLE) && !defined(SCALAR)
__attribute__((target("ssse3"))) int batched(const char*al,const char*bl,const char*ar,const char*br){
 __m128i cm=_mm_set1_epi8(15),d2=_mm_set1_epi16(266),d4=_mm_set1_epi32(65636),d8=_mm_set1_epi32(75536);
 __m128i sg=_mm_set_epi32(1,-1,1,-1),delta=_mm_set_epi32(-d,d,-d,d),top=_mm_set_epi32(2*(n-1-d),2*d,2*(n-1-d),2*d),zero=_mm_setzero_si128();
 for(int j=0;j<n/2;j++){
  u64 a=rawf(al),b=rawf(bl),c=rawr(ar),e=rawr(br);__m128i U=_mm_set_epi64x(b,a),V=_mm_set_epi64x(e,c);
  U=_mm_madd_epi16(_mm_maddubs_epi16(_mm_and_si128(U,cm),d2),d4);
  V=_mm_madd_epi16(_mm_maddubs_epi16(_mm_and_si128(V,cm),d2),d4);
  __m128i q=_mm_madd_epi16(_mm_packs_epi32(U,V),d8),av=_mm_shuffle_epi32(q,160),bv=_mm_shuffle_epi32(q,245);
  __m128i g=_mm_add_epi32(_mm_add_epi32(av,delta),_mm_sign_epi32(bv,sg));
  __m128i bad=_mm_or_si128(_mm_or_si128(_mm_cmpgt_epi32(zero,g),_mm_cmpgt_epi32(g,top)),_mm_slli_epi32(g,31));if(_mm_movemask_epi8(bad))return 0;
  int p[4];_mm_storeu_si128((__m128i*)p,_mm_srli_epi32(g,1));
  if(!layer(p[0],p[1])||!layer(p[2],p[3]))return 0;
 }
 if(n&1){int a=fwd(al),b=fwd(bl);if(!add(a,b))return 0;}
 return finish();}
#endif
#if defined(__SSE2__) && !defined(SCALAR)
int baseline(const char*al,const char*bl,const char*ar,const char*br){
 __m128i sg=_mm_set_epi32(0,-1,0,-1),delta=_mm_set_epi32(-d,d,-d,d),top=_mm_set_epi32(2*(n-1-d),2*d,2*(n-1-d),2*d),zero=_mm_setzero_si128();
 for(int j=0;j<n/2;j++){
  int v[4];quad(al,bl,ar,br,v);__m128i q=_mm_loadu_si128((__m128i*)v),a=_mm_shuffle_epi32(q,160),b=_mm_shuffle_epi32(q,245);
  __m128i g=_mm_add_epi32(_mm_add_epi32(a,delta),_mm_sub_epi32(_mm_xor_si128(b,sg),sg));__m128i bad=_mm_or_si128(_mm_or_si128(_mm_cmpgt_epi32(zero,g),_mm_cmpgt_epi32(g,top)),_mm_slli_epi32(g,31));if(_mm_movemask_epi8(bad))return 0;
  _mm_storeu_si128((__m128i*)v,_mm_srli_epi32(g,1));if(!layer(v[0],v[1])||!layer(v[2],v[3]))return 0;
 }
 if(n&1){int a=fwd(al),b=fwd(bl);if(!add(a,b))return 0;}return finish();}
#endif
int answer(){const char *p=base;n=slow(p);while(p<limitp&&*p<=32)p++;const char *start=p;if(slow(p)!=0)return 0;d=slow(p);if(d<=0||d>=n)return 0;
 const char *nl=(const char*)memchr(start,'\n',limitp-start);const char* right=nl;if(right)while(right<limitp&&*right<=32)right++;
 if(n<100||!nl||nl-start<2*n-1||limitp-right<2*n-1){p=start;static int flat[S];for(int i=0;i<n;i++)flat[i]=slow(p);for(int i=0;i<n;i++){int b=slow(p);if((!i&&b!=d)||(i==1&&b)||!add(flat[i],b))return 0;}return finish();}
 const char* btest=right;if(slow(btest)!=d||slow(btest)!=0)return 0;
 const char *al=start,*ar=nl,*bl=right,*br=limitp;
 if(d==n-1){for(int j=0;j<n/2;j++){int q[4];quad(al,bl,ar,br,q);if(!path(q[0],q[1])||!path(q[2],q[3]))return 0;}return !(n&1)||path(fwd(al),fwd(bl));}
#if defined(__x86_64__) && !defined(PORTABLE) && !defined(SCALAR)
 if(__builtin_cpu_supports("ssse3"))return batched(al,bl,ar,br);
#endif

#if defined(__SSE2__) && !defined(SCALAR)
 return baseline(al,bl,ar,br);
#else
 for(int j=0;j<n/2;j++){int q[4];quad(al,bl,ar,br,q);if(!add(q[0],q[1])||!add(q[2],q[3]))return 0;}
 if(n&1)if(!add(fwd(al),fwd(bl)))return 0;
 return finish();
#endif
}
int main(){input();printf("%d\n",answer());}
