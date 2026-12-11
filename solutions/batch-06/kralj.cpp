#include <bits/stdc++.h>
#include <sys/mman.h>
#if defined(__SSE2__) && !defined(SCALAR)
#include <emmintrin.h>
#endif
#include <unistd.h>
using namespace std;
using U=uint32_t;
using W=uint64_t;
constexpr int N=500002, B=1<<13,A=(1000000000/B+1), K=8, D=N/K+2;
char buf[1<<24];const char *rd;vector<char> big;
inline U num(){
 while(*rd>0&&*rd<=32)++rd;
 W z;memcpy(&z,rd,8);
#if __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
 z=__builtin_bswap64(z);
#endif
 W sep=(~z)&0x1010101010101010ull;int k=sep?__builtin_ctzll(sep)>>3:8;
 if(!k)return 0;rd+=k;
 z=(z<<(8*(8-k)))&0x0f0f0f0f0f0f0f0full;
 z=(z*10+(z>>8))&0x00ff00ff00ff00ffull;z=(z*100+(z>>16))&0x0000ffff0000ffffull;
 U x=U(z*10000+(z>>32));
 if(!sep)while(*rd>='0'&&*rd<='9')x=10*x+*rd++-'0';
 if(*rd)++rd;return x;
}
int n,heads[N+1],nxt[N],cnt[N],p[N],v[N],a[N];
alignas(16) unsigned short bag[A][K],sz[A];int id[A],used;
W lg[D][B/64],md[D][2];W leaf[(A+63)/64],mid[(A+4095)/4096],hi;
inline void on(int b){
 int w=b>>6;if(!leaf[w]){int g=w>>6;if(!mid[g])hi|=1ull<<g;mid[g]|=1ull<<(w&63);}leaf[w]|=1ull<<(b&63);
}
inline void off(int b){
 int w=b>>6;if(!(leaf[w]&=~(1ull<<(b&63)))){int g=w>>6;if(!(mid[g]&=~(1ull<<(w&63))))hi&=~(1ull<<g);}
}
inline int nextBucket(int b){
 int w=b>>6,g=w>>6;W x=leaf[w]&(~0ull<<(b&63));if(x)return w*64+__builtin_ctzll(x);
 x=mid[g]&(~1ull<<(w&63));if(!x){
  W y=hi&(~1ull<<g);g=__builtin_ctzll(y?y:hi);x=mid[g];
 }
 w=g*64+__builtin_ctzll(x);return w*64+__builtin_ctzll(leaf[w]);
}
inline void putLarge(int k,int z){int w=z>>6;if(!lg[k][w])md[k][w>>6]|=1ull<<(w&63);lg[k][w]|=1ull<<(z&63);}
inline void insert(int x){
 int b=x>>13,z=x&(B-1),s=sz[b]++;if(!s)on(b);
 int k=id[b];if(k){putLarge(k,z);return;}
 if(s<K){bag[b][s]=z+1;return;}
 k=id[b]=++used;for(int j=0;j<K;++j)putLarge(k,bag[b][j]-1);putLarge(k,z);
}
inline int take(int b,int l){
 if(!sz[b])return -1;
 int k=id[b],z=B;
 if(k){
  int w=l>>6;W y=lg[k][w]&(~0ull<<(l&63));
  if(!y){W left=md[k][w>>6]&(~1ull<<(w&63));
   if(!left){if(w>=64||!md[k][1])return -1;w=64+__builtin_ctzll(md[k][1]);}
   else w=(w&~63)+__builtin_ctzll(left);
   y=lg[k][w];
  }
  z=w*64+__builtin_ctzll(y);
  if(!(lg[k][w]&=~(1ull<<(z&63))))md[k][w>>6]&=~(1ull<<(w&63));
 }else{
  int at=0;
#if defined(__SSE2__) && !defined(SCALAR)
  __m128i vals=_mm_load_si128((const __m128i*)bag[b]);
  __m128i ok=_mm_cmpgt_epi16(vals,_mm_set1_epi16(l));
  __m128i r=_mm_or_si128(_mm_and_si128(vals,ok),_mm_andnot_si128(ok,_mm_set1_epi16(32767)));
  r=_mm_min_epi16(r,_mm_srli_si128(r,8));r=_mm_min_epi16(r,_mm_srli_si128(r,4));r=_mm_min_epi16(r,_mm_srli_si128(r,2));
  int mn=_mm_extract_epi16(r,0);if(mn==32767)return -1;
  at=__builtin_ctz(_mm_movemask_epi8(_mm_cmpeq_epi16(vals,_mm_set1_epi16(mn))))>>1;
  z=mn-1;
#else
  for(int j=0;j<sz[b];++j){int x=bag[b][j]-1;if(l<=x&&x<z){z=x;at=j;}}
  if(z==B)return -1;
#endif
  bag[b][at]=bag[b][sz[b]-1];bag[b][sz[b]-1]=0;
 }
 if(!--sz[b])off(b);
 return b*B+z;
}
int local[4096][8],localN[4096],shiftSize,baseV;W sl[64],su;
inline bool smalladd(int x){
 int b=(x-baseV)>>shiftSize;int k=localN[b];if(k==8)return false;
 if(!k){int w=b>>6;if(!sl[w])su|=1ull<<w;sl[w]|=1ull<<(b&63);}
 local[b][k]=x;localN[b]=k+1;return true;
}
inline int nextsm(int b){
 if(b>=4096)b=0;int w=b>>6;W v=sl[w]&(~0ull<<(b&63));
 if(!v){W u=su&(~1ull<<w);w=__builtin_ctzll(u?u:su);v=sl[w];}
 return w*64+__builtin_ctzll(v);
}
inline int smtake(int b,int t){
 int cnt=localN[b];if(!cnt)return -1;
 int x=local[b][0],at=0;if(cnt>1){
  if(x<=t)x=INT_MAX;
  for(int j=1;j<cnt;j++){int z=local[b][j];if(z>t&&z<x){x=z;at=j;}}
  if(x==INT_MAX)return -1;
 }else if(x<=t)return -1;
 local[b][at]=local[b][--localN[b]];
 if(cnt==1){int w=b>>6;if(!(sl[w]&=~(1ull<<(b&63))))su&=~(1ull<<w);}
 return x;
}
int dw[A],dc[A];
inline int finish(int t,int i){
 int cnt=n-t;
 for(int k=0;k<cnt;++k){
  int b=p[i]>>13;nxt[i]=dw[b];dw[b]=i;++dc[b];
  if(++i>n)i=1;
 }
 int delta=0,loss=0;
 for(int b=A-1;b>=0;--b){int d=dc[b],e=sz[b];
  if(delta+d>loss&&d){
   int ok=0;
   if(e)for(int j=dw[b];j;j=nxt[j])ok+=take(b,p[j]&(B-1))>=0;
   loss=max(loss,delta+d-ok);
  }
  delta+=d-e;
 }
 return cnt-loss;
}
int main(){
 bool mapped=false;
 if(fseek(stdin,0,SEEK_END)==0){long size=ftell(stdin);rewind(stdin);
#ifndef ALWAYS_READ
  if(size>0&&size<(1ll<<30)&&((size-1)&4095)<4088){
   void *q=mmap(nullptr,size,PROT_READ,MAP_PRIVATE,0,0);if(q!=MAP_FAILED){rd=(const char*)q;mapped=true;}
  }
#endif
 }
 if(!mapped){size_t t=fread(buf,1,sizeof buf-8,stdin);rd=buf;
 if(t==sizeof buf-8){big.assign(buf,buf+t);char b[1<<16];while(size_t n=fread(b,1,sizeof b,stdin))big.insert(big.end(),b,b+n);big.resize(big.size()+8);rd=big.data();}}
 n=num();bool perm=true;int minP=1000000001,maxP=0,minV=1000000001,maxV=0;
 for(int i=1;i<=n;++i){int b=a[i]=num();perm&=cnt[b]++==0;}
 int start=0,lo=0,high=0,balance=0,total=0;
 for(int i=1;i<=n;++i){total+=cnt[i];heads[i]=total;balance=total-i;high=max(high,balance);if(balance<lo){lo=balance;start=i;}}
 heads[n+1]=n;
 for(int j=1;j<=n;++j){int x=p[j]=num();minP=min(minP,x);maxP=max(maxP,x);}
 for(int j=1;j<=n;++j){int x=num();v[--heads[a[j]]]=x;minV=min(minV,x);maxV=max(maxV,x);}
 int ans=0;
 if(perm){for(int i=1;i<=n;++i)ans+=v[i-1]>p[i];}
 else if(minV>maxP)ans=n;
 else if(maxV>minP){

  int i=start,added=0;
  bool small=high-lo<6000;
  baseV=minV;shiftSize=max(0,20-__builtin_clz(maxV-minV|1));
  for(int t=0;t<n;++t){if(++i>n)i=1;
   int j=heads[i],end=heads[i+1];int x=p[i];added+=end-j;
   if(small){
    while(j<end&&smalladd(v[j]))++j;
    if(j==end){
     int b=x<=baseV?0:(x-baseV)>>shiftSize;
     int y=b<4096?smtake(b,x):-1;
     if(y<0)y=smtake(nextsm(b+1),-1);
     ans+=y>x;continue;
    }
    small=false;
    for(int q=0;q<4096;++q)for(int w=0;w<localN[q];++w)insert(local[q][w]);
   }
   for(;j<end;++j)insert(v[j]);
   if(added==n&&n-t>45000){ans+=finish(t,i);break;}
   int b=x>>13,y=take(b,x&(B-1));
   if(y<0)y=take(nextBucket(b+1),0);
   ans+=y>x;
  }
 }
 printf("%d\n",ans);
}
