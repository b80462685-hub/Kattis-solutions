#include <cstdio>
#include <cstdint>
#include <cstring>
#if defined(__x86_64__)&&!defined(PLAIN)
#include <immintrin.h>
#define X86
#endif
#include <bit>
#include <vector>
using U=uint64_t;
using u16=uint16_t;using u32=uint32_t;
constexpr int leaf=5461, N=21845;
alignas(64) u16 hh[341][32],mm[16384][16];alignas(64)u32 tags[leaf];
alignas(64) unsigned char ch[N][32];unsigned char store[2000032],*s=store,out[900000]; int ix,ox;
int num(){while(s[ix]<=32)++ix;if(s[ix]=='+')++ix;
 if(__BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__){U v;memcpy(&v,s+ix,8);U mask=~v&0x1010101010101010ull;
  int k=mask?__builtin_ctzll(mask)>>3:8;v<<=(8-k)*8;v&=0xf0f0f0f0f0f0f0full;
  v=(10*v+(v>>8))&0xff00ff00ff00ffull;v=(100*v+(v>>16))&0xffff0000ffffull;int a=(10000*v+(v>>32))&0xffffffffull;
  ix+=k;if(!mask)while(s[ix]>32)a=a*10+s[ix++]-48;return a;}
 int a=0;do a=10*a+s[ix++]-48;while(s[ix]>32);return a;}
u32 four[10000],lead[10000];unsigned char dl[10000];void output_init(){for(int i=0;i<10000;i++){char b[4];int v=i;for(int j=4;j--;)b[j]='0'+v%10,v/=10;int l=dl[i]=i<10?1:i<100?2:i<1000?3:4;memcpy(four+i,b,4);memcpy(lead+i,b+4-l,l);}}
void emit(int x){if(x>=10000){int a=x/10000;memcpy(out+ox,lead+a,4);ox+=dl[a];memcpy(out+ox,four+x-10000*a,4);ox+=4;}else{memcpy(out+ox,lead+x,4);ox+=dl[x];}out[ox++]=10;}
using b16=unsigned char __attribute__((vector_size(16), aligned(1), may_alias));
using b8=unsigned char __attribute__((vector_size(8), aligned(1), may_alias));
using t8=u16 __attribute__((vector_size(16), aligned(1), may_alias));
using t2=u16 __attribute__((vector_size(4), aligned(1), may_alias));
#ifdef X86
using V=__m128i;
#endif

// Each byte counts a child rotation modulo 10, expressed as a cyclic read offset.
inline void pull(int z,u32 inc){
 unsigned x=tags[z]+inc, c=(x+0x06060606)&0x10101010; tags[z]=x-=((c>>1)+(c>>3));
 if(z==0)return;
 int a=4*z+1;
 if(z>=341){
  auto A=ch[a]+(x&255),B=ch[a+1]+((x>>8)&255),C=ch[a+2]+((x>>16)&255),D=ch[a+3]+(x>>24);
  auto E=ch[z];
  b16 v=*(b16*)A+*(b16*)B+*(b16*)C+*(b16*)D;*(b16*)E=v;*(b16*)(E+10)=v;return;
 }
 if(z>=85){
  auto A=ch[a]+(x&255),B=ch[a+1]+((x>>8)&255),C=ch[a+2]+((x>>16)&255),D=ch[a+3]+(x>>24);auto E=hh[z];
  auto wide=[](auto p){return __builtin_convertvector(*(b8*)p,t8);};
  t8 v=wide(A)+wide(B)+wide(C)+wide(D);*(t8*)E=v;*(t8*)(E+10)=v;
  E[8]=E[18]=A[8]+B[8]+C[8]+D[8];E[9]=E[19]=A[9]+B[9]+C[9]+D[9];return;
 }
 auto A=hh[a]+(x&255),B=hh[a+1]+((x>>8)&255),C=hh[a+2]+((x>>16)&255),D=hh[a+3]+(x>>24);
 {
  auto E=hh[z];
  t8 v=*(t8*)A+*(t8*)B+*(t8*)C+*(t8*)D;*(t8*)E=v;*(t8*)(E+10)=v;
  t2 w=*(t2*)(A+8)+*(t2*)(B+8)+*(t2*)(C+8)+*(t2*)(D+8);*(t2*)(E+8)=w;*(t2*)(E+18)=w;
 }
}
// A boundary leaf stores one position bitmask per raw digit. Only selected bits move.
inline void part(int z,unsigned mask){
 auto m=mm[z-leaf];auto E=ch[z];
#ifndef X86
 t8 x=*(t8*)m,y=x&u16(mask);t8 t=__builtin_shufflevector(y,y,0,0,1,2,3,4,5,6);t[0]=m[9]&mask;
 t2 old=*(t2*)(m+8),y2=old&u16(mask),last={y[7],y2[0]};t2 hi=(old^y2)|last;*(t2*)(m+8)=hi;
 x=(x^y)|t;*(t8*)m=x;auto pc=[](auto a){a-=(a>>1)&0x5555;a=(a&0x3333)+((a>>2)&0x3333);a=(a+(a>>4))&0x0f0f;return (a+(a>>8))&31;};
 b8 u=__builtin_convertvector(pc(x),b8);*(b8*)E=u;*(b8*)(E+10)=u;hi=pc(hi);E[8]=E[18]=hi[0];E[9]=E[19]=hi[1];
#else
 auto x=_mm_load_si128((V*)m),y=_mm_and_si128(x,_mm_set1_epi16(mask));
 auto t=_mm_or_si128(_mm_slli_si128(y,2),_mm_cvtsi32_si128(m[9]&mask));
 u32 tail;memcpy(&tail,m+8,4);u32 M=mask&65535u; M|=M<<16;
 u32 nw=(tail&~M)|(((tail<<16)|_mm_extract_epi16(y,7))&M);memcpy(m+8,&nw,4);
 x=_mm_or_si128(_mm_xor_si128(x,y),t);_mm_store_si128((V*)m,x);
 auto pc=[](V a){a=_mm_sub_epi16(a,_mm_and_si128(_mm_srli_epi16(a,1),_mm_set1_epi16(0x5555)));
  a=_mm_add_epi16(_mm_and_si128(a,_mm_set1_epi16(0x3333)),_mm_and_si128(_mm_srli_epi16(a,2),_mm_set1_epi16(0x3333)));
  a=_mm_and_si128(_mm_add_epi16(a,_mm_srli_epi16(a,4)),_mm_set1_epi16(0xf0f));
  return _mm_and_si128(_mm_add_epi16(a,_mm_srli_epi16(a,8)),_mm_set1_epi16(31));};
 x=_mm_packus_epi16(pc(x),pc(_mm_cvtsi32_si128(nw)));_mm_store_si128((V*)E,x);_mm_storeu_si128((V*)(E+10),x);
#endif
}
int ww[10]={0,-9,-16,-21,-24,-25,-24,-21,-16,-9};
// f(d)=d(d-10) has cyclic first difference 2d-9. A constant offset cancels.
int potential(){
#ifdef X86
 V acc=_mm_setzero_si128(),w=_mm_setr_epi16(-9,-16,-21,-24,-25,-24,-21,-16);
 int t=0;unsigned x=tags[0];for(int j=1;j<=4;j++,x>>=8){auto p=hh[j]+(x&255);
 auto v=_mm_xor_si128(_mm_loadu_si128((V*)(p+1)),_mm_set1_epi16(-32768));
 acc=_mm_add_epi32(acc,_mm_madd_epi16(v,w));t-=9*p[9];}
 acc=_mm_add_epi32(acc,_mm_srli_si128(acc,8));acc=_mm_add_epi32(acc,_mm_srli_si128(acc,4));return t+_mm_cvtsi128_si32(acc);
#else
 using i4=int __attribute__((vector_size(16))); i4 sum={}; int tail=0;auto x=tags[0];for(int j=1;j<=4;j++,x>>=8){auto p=hh[j]+(x&255);
  for(int i=0;i<4;i++)sum[i]+=p[i+1]*ww[i+1]+p[i+5]*ww[i+5];tail+=p[9]*ww[9];}
 return sum[0]+sum[1]+sum[2]+sum[3]+tail;
#endif
}
const u32 LM[]={0x09090900,0x09090000,0x09000000,0}, RM[]={0,9,0x0909,0x090909};
// Six empty positions per 250 ensure both byte and halfword histograms fit.
int qs[100016][3];int phys(int i){return i+(i/250)*6;}
#if defined(__x86_64__) && !defined(PLAIN)
__attribute__((target_clones("avx2","default")))
#endif
int run(){
 int all=fread(s,1,sizeof(store)-32,stdin); std::vector<unsigned char> extra;
 if(all==sizeof(store)-32){extra.assign(s,s+all);while((all=fread(store,1,sizeof store,stdin)))extra.insert(extra.end(),store,store+all);extra.resize(extra.size()+32);s=extra.data();}output_init();
 int n=num(),q=num();while(s[ix]<=32)ix++;
 for(int i=0;i<n;i++){int v=s[ix++]-48,k=phys(i),j=k/16;mm[j][v]|=1u<<(k%16);++ch[leaf+j][v];}
 for(int i=0;i<16384;i++)memcpy(ch[leaf+i]+10,ch[leaf+i],10);
 for(int z=leaf;z--;)pull(z,0);
 for(int i=0;i<q;i++){int a=num()-1,b=num()-1;qs[i][0]=phys(a);qs[i][1]=phys(b);qs[i][2]=b-a+1;}
 int was=potential();
 for(int i=0;i<q;i++){
  for(int j=0;j<2;j++){int z=qs[i+10][j]/16;__builtin_prefetch(mm[z],1);__builtin_prefetch(ch[leaf+z],1);int par=(leaf+z-1)/4;for(int k=1;k<=4;k++)__builtin_prefetch(ch[4*par+k]);}
  int l=qs[i][0],r=qs[i][1],len=qs[i][2];unsigned a=leaf+l/16,b=leaf+r/16;
  unsigned L=65535u<<(l%16),R=65535u>>(15-r%16);
  if(a==b)part(a,L&R);
  else{
   part(a,L);part(b,R);
   while((a-1)/4!=(b-1)/4){
    u32 ml=LM[(a-1)%4],mr=RM[(b-1)%4];
    a=(a-1)/4;b=(b-1)/4;pull(a,ml);pull(b,mr);
   }
   u32 mf=LM[(a-1)%4]&RM[(b-1)%4];
   a=(a-1)/4;pull(a,mf);
  }
  while(a)pull(a=(a-1)/4,0);
  int now=potential(); emit((now-was+9*len)/2);was=now;
 }
 fwrite(out,1,ox,stdout);return 0;
}

int main(){return run();}
