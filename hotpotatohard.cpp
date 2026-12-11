#include <cstdio>
#include <cerrno>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <bit>
#include <algorithm>
#if defined(__unix__)
#include <sys/mman.h>
#include <unistd.h>
#if defined(__linux__)
#include <fcntl.h>
#include <cerrno>
#endif
#endif
#if defined(__x86_64__)
#include <immintrin.h>
#endif
using namespace std;
using P=const unsigned char*;using U=uint32_t;using V=uint64_t;
P scalar(P b,P e,int k,bool back){
 if(!back){while(b<e){while(b<e&&*b<=32)b++;if(!k--)return b;while(b<e&&*b>32)b++;}}
 else{while(e>b){while(e>b&&e[-1]<=32)e--;while(e>b&&e[-1]>32)e--;if(!k--)return e;}}
 return e;
}
P packed(P b,P e,int k,bool back){
 constexpr V hi=0x8080808080808080ULL,sep=0x2121212121212121ULL,one=0x0101010101010101ULL;
 P base=b;V prev=0;
 if(!back){while(e-b>=8){V x;memcpy(&x,b,8);if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);V a=((x|hi)-sep)&hi,m=a&~((a<<8)|prev);
   int c=((m>>7)*one)>>56;if(k<c){while(k--)m&=m-1;return b+countr_zero(m)/8;}k-=c;prev=a>>56;b+=8;}
  if(prev)while(b<e&&*b>32)b++;return scalar(b,e,k,false);
 }while(e-b>=8){e-=8;V x;memcpy(&x,e,8);if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);V a=((x|hi)-sep)&hi,m=a&~((a>>8)|(prev<<56));
  int c=((m>>7)*one)>>56;if(k<c){while(k--)m^=V(1)<<(63-countl_zero(m));P p=e+7-countl_zero(m)/8;while(p>base&&p[-1]>32)p--;return p;}
  k-=c;prev=a&128;
 }if(prev)while(e>b&&e[-1]>32)e--;return scalar(b,e,k,true);
}
#if defined(__x86_64__)
__attribute__((target("avx2,popcnt"))) P locate(P b,P e,int k,bool back){
 auto space=_mm256_set1_epi8(32);P base=b;unsigned prev=0;
 if(!back){
  while(e-b>=32){U x=_mm256_movemask_epi8(_mm256_cmpgt_epi8(_mm256_loadu_si256((const __m256i*)b),space));U m=x&~(x*2+prev);int c=popcount(m);
   if(k<c){while(k--)m&=m-1;return b+countr_zero(m);}k-=c;prev=x>>31;b+=32;}
  if(prev)while(b<e&&*b>32)b++;
  return scalar(b,e,k,false);
 }
 while(e-b>=32){e-=32;U x=_mm256_movemask_epi8(_mm256_cmpgt_epi8(_mm256_loadu_si256((const __m256i*)e),space));U m=x&~((x>>1)|(prev<<31));int c=popcount(m);
  if(k<c){while(k--)m^=U(1)<<(31-countl_zero(m));P p=e+31-countl_zero(m);while(p>base&&p[-1]>32)p--;return p;}
  k-=c;prev=x&1;
 }
 if(prev)while(e>b&&e[-1]>32)e--;
 return scalar(b,e,k,true);
}
#endif
inline U parse(P &p,P end){
 while(p<end&&*p<=32)p++;
 if(end-p>=8){
  constexpr V hi=0x8080808080808080ULL,sep=0x2121212121212121ULL;
  V x;memcpy(&x,p,8);if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);
  V m=~((x|hi)-sep)&hi;int len=countr_zero(m)/8;
  if(len&&len<=7){
   x=(x&0x0f0f0f0f0f0f0f0fULL)<<(8*(8-len));
   x=(x*10+(x>>8))&0x00ff00ff00ff00ffULL;
   x=(x*100+(x>>16))&0x0000ffff0000ffffULL;
   p+=len;return U((x*10000+(x>>32))&0xffffffffULL);
  }
 }
 U x=0;while(p<end&&*p>32)x=x*10+*p++-'0';return x;
}
inline U backnum(P &p,P base){
 while(p>base&&p[-1]<=32)p--;
 if(p-base>=8){
  constexpr V hi=0x8080808080808080ULL,sep=0x2121212121212121ULL;
  V x;memcpy(&x,p-8,8);if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);
  V m=~((x|hi)-sep)&hi;int len=countl_zero(m)/8;
  if(len&&len<=7){x&=(~V(0)<<(8*(8-len)))&0x0f0f0f0f0f0f0f0fULL;
   x=(x*10+(x>>8))&0x00ff00ff00ff00ffULL;x=(x*100+(x>>16))&0x0000ffff0000ffffULL;
   p-=len;return U((x*10000+(x>>32))&0xffffffffULL);}
 }
 U x=0,place=1;while(p>base&&p[-1]>32){x+=(*--p-'0')*place;place*=10;}return x;
}
void residues(const U* a,U*out,int n,int first){for(int i=0;i<n;i++)out[i]=a[-i]%(first+i);}
#if defined(__x86_64__)
__attribute__((target("avx2"))) void residue8(const U* a,U*out,int n,int first){
 auto rev=_mm256_setr_epi32(7,6,5,4,3,2,1,0),den=_mm256_setr_epi32(first,first+1,first+2,first+3,first+4,first+5,first+6,first+7),inc=_mm256_set1_epi32(8);int i=0;
 for(;i+8<=n;i+=8){auto x=_mm256_permutevar8x32_epi32(_mm256_loadu_si256((const __m256i*)(a-i-7)),rev);
  auto q=_mm256_cvttps_epi32(_mm256_div_ps(_mm256_cvtepi32_ps(x),_mm256_cvtepi32_ps(den)));
  _mm256_storeu_si256((__m256i*)(out+i),_mm256_sub_epi32(x,_mm256_mullo_epi32(q,den)));den=_mm256_add_epi32(den,inc);}
 for(;i<n;i++)out[i]=a[-i]%(first+i);
}
#endif
int main(){
 P b=nullptr,e=nullptr;
#if defined(__unix__) && !defined(FORCE_READ)
 auto pos=lseek(0,0,SEEK_CUR);if(pos==0){auto len=lseek(0,0,SEEK_END);lseek(0,pos,SEEK_SET);if(len>0){
  void *a=mmap(nullptr,len,PROT_READ,MAP_PRIVATE,0,0);if(a!=MAP_FAILED){b=(P)a;e=b+len;}}}
#endif
 if(!b){
#if defined(__linux__)
  if(fcntl(0,F_GETPIPE_SZ)>0)fcntl(0,F_SETPIPE_SZ,1<<20);
#endif
  size_t cap=48u<<20,n=0;void*mem=nullptr;
#if defined(__linux__)
  if(posix_memalign(&mem,2u<<20,cap)==0)madvise(mem,cap,MADV_HUGEPAGE);
#endif
  auto p=(unsigned char*)(mem?mem:malloc(cap));if(!p)return 1;
  for(;;){if(n==cap){cap*=2;auto q=(unsigned char*)realloc(p,cap);if(!q)return 1;p=q;}
#if defined(__unix__)
   auto z=read(0,p+n,min(cap-n,size_t(4<<20)));if(z<0){if(errno==EINTR)continue;return 1;}
#else
   auto z=fread(p+n,1,min(cap-n,size_t(4<<20)),stdin);
#endif
   n+=z;if(!z)break;
  }b=p;e=p+n;}
 P p=b;int n=parse(p,e),k=parse(p,e);while(p<e&&*p<=32)p++;P names=p;
 auto find=packed;auto reduce=residues;
#if defined(__x86_64__) && !defined(FORCE_SCALAR)
 if(__builtin_cpu_supports("avx2")){reduce=residue8;if(__builtin_cpu_supports("popcnt"))find=locate;}
#endif
 P toys;static U a[1000000];int z=min(k,n-1);U mx=0,all=0;
 if(k>n*2){toys=find(names,e,n,false);p=toys;for(int i=0;i<z;i++){a[i]=parse(p,e)+1;mx=max(mx,a[i]);all|=a[i]^a[0];}}
 else{p=e;for(int i=k-1;i>=z;--i)backnum(p,names);for(int i=z-1;i>=0;i--){a[i]=backnum(p,names)+1;mx=max(mx,a[i]);all|=a[i]^a[z-1];}toys=p;}
 if(k<256&&n>k){int old=k;k*=((512+k-1)/k);for(int i=old;i<k;i++)a[i]=a[i-old];}
 U r=0;int last=(n-2)%k;static U tmp[256];
 if(!all&&a[0]==1)r=n-1;
 else if(!all&&a[0]==2)r=2*(n-bit_floor(U(n)));
 else for(int m=2;m<=n;){int cnt=min({last+1,n-m+1,256});
  if(mx<=U(m)){for(int i=0;i<cnt;i++){r+=a[last-i];U b=m+i;if(r>=b)r-=b;}}
  else{
   if(mx<U(2*m)){for(int i=0;i<cnt;i++){U x=a[last-i],b=m+i;tmp[i]=x>=b?x-b:x;}}
   else reduce(a+last,tmp,cnt,m);
   for(int i=0;i<cnt;i++){r+=tmp[i];U b=m+i;if(r>=b)r-=b;}
  }
  m+=cnt;last-=cnt;if(last<0)last=k-1;
 }
 P name=r<U(n/2)?find(names,toys,r,false):find(names,toys,n-1-r,true),q=name;while(q<toys&&*q>32)q++;
 fwrite(name,1,q-name,stdout);putchar('\n');
}
