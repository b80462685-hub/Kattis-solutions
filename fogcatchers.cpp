#include <cstdio>
#if defined(__x86_64__) && !defined(PORTABLE)
#include <immintrin.h>
#endif
#include <cstring>
#include <cstdint>
#include <algorithm>
using namespace std;
using P=uint64_t;
const int M=100000,B=1<<15;
int m[1000],d[1000],a[1000],b[1000],h[1000],dt[1000],dx[1000],dh[1000],id[1000],leftend[1000],rightend[1000];
int le[M],ri[M],ht[M],day[M],E,miss;unsigned char flag[M];
P endpoint[2*M],ev[M],temp[2*M];int cnt[B],cnt2[B];
void order(P*v,int n){
 if(n<100){sort(v,v+n);return;}memset(cnt,0,sizeof cnt);memset(cnt2,0,sizeof cnt2);
 for(int i=0;i<n;++i){unsigned k=v[i]>>32;++cnt[k&(B-1)];++cnt2[k>>15];}
 int s=0,t=0;for(int j=0;j<B;++j){int k=cnt[j];cnt[j]=s;s+=k;k=cnt2[j];cnt2[j]=t;t+=k;}
 for(int i=0;i<n;++i)temp[cnt[(v[i]>>32)&(B-1)]++]=v[i];
 for(int i=0;i<n;++i)v[cnt2[temp[i]>>47]++]=temp[i];
}
const int S=1<<18;int mn[2*S],floorh[2*S];
bool change(int z,int l,int r,int x,int y,int H,bool write){
 if(mn[z]>=H)return false;
 if(x<=l&&r<=y){if(write)mn[z]=floorh[z]=H;return true;}
 int c=(l+r)/2;
 if(!write){if(x<c&&change(z*2,l,c,x,y,H,false))return true;return y>c&&change(z*2+1,c,r,x,y,H,false);}
 bool u=false;if(x<c)u=change(z*2,l,c,x,y,H,true);if(y>c)u|=change(z*2+1,c,r,x,y,H,true);
 if(u)mn[z]=max(floorh[z],min(mn[z*2],mn[z*2+1]));return u;
}
const int V=16;alignas(64) int cell[2*M+V],mini[2*M/V+32],base[2*M/V+32];
#if defined(__x86_64__) && !defined(PORTABLE)
alignas(32) int lm[256][8];bool wide;
__attribute__((target("avx2"))) bool part256(int k,int a,int b,int H,bool put){
 int q=a%V,t=(b-1)%V+1;unsigned bits=((1u<<t)-1)&(~0U<<q);int *p=cell+k*V;
 __m256i h=_mm256_set1_epi32(H),x=_mm256_load_si256((__m256i*)p),y=_mm256_load_si256((__m256i*)(p+8));
 unsigned low=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(h,x))),high=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(h,y)));
 if(!(bits&(low|(high<<8))))return false;
 if(put){x=_mm256_max_epi32(x,_mm256_and_si256(h,_mm256_load_si256((__m256i*)lm[bits&255])));y=_mm256_max_epi32(y,_mm256_and_si256(h,_mm256_load_si256((__m256i*)lm[bits>>8])));_mm256_store_si256((__m256i*)p,x);_mm256_store_si256((__m256i*)(p+8),y);
  x=_mm256_min_epi32(x,y);__m128i m=_mm_min_epi32(_mm256_castsi256_si128(x),_mm256_extracti128_si256(x,1));
  m=_mm_min_epi32(m,_mm_shuffle_epi32(m,0x4e));m=_mm_min_epi32(m,_mm_shuffle_epi32(m,0xb1));mini[k]=max(base[k],_mm_cvtsi128_si32(m));}return true;
}
#endif
inline bool part(int k,int a,int b,int H,bool put){
 if(mini[k]>=H)return false;
#if defined(__x86_64__) && !defined(PORTABLE)
 if(wide)return part256(k,a,b,H,put);
#endif
 int minv=0x7fffffff;
 for(int j=a;j<b;++j)minv=min(minv,cell[j]);
 if(minv>=H)return false;
 if(put){for(int j=a;j<b;++j)cell[j]=max(cell[j],H);
  int v=0x7fffffff;for(int j=k*V;j<k*V+V;++j)v=min(v,cell[j]);mini[k]=max(base[k],v);}
 return true;
}
bool flat(int a,int b,int H,bool put){
 int x=a/V,y=(b-1)/V;if(x==y)return part(x,a,b,H,put);bool v=part(x,a,(x+1)*V,H,put);
 if(v&&!put)return true;
 for(int k=x+1;k<y;++k)if(mini[k]<H){if(!put)return true;v=true;base[k]=mini[k]=H;}
 return part(y,y*V,b,H,put)||v;
}
const int G=16,SZ=G*V;alignas(64) int bigmin[2*M/SZ+2],bigbase[2*M/SZ+2];
inline bool within(int z,int a,int b,int H,bool put){
 if(bigmin[z]>=H)return false;
 if(a==z*SZ&&b==(z+1)*SZ){if(put)bigmin[z]=bigbase[z]=H;return true;}
 bool v=flat(a,b,H,put);
 if(v&&put){int u=0x7fffffff;for(int k=z*G;k<z*G+G;++k)u=min(u,mini[k]);bigmin[z]=max(bigbase[z],u);}return v;
}
bool grid(int a,int b,int H,bool put){
 int x=a/SZ,y=(b-1)/SZ;if(x==y)return within(x,a,b,H,put);bool v=within(x,a,(x+1)*SZ,H,put);
 if(v&&!put)return true;for(int z=x+1;z<y;++z)if(bigmin[z]<H){if(!put)return true;bigmin[z]=bigbase[z]=H;v=true;}
 return within(y,y*SZ,b,H,put)||v;
}
unsigned char binL[M],binR[M];alignas(64) int Hpast[128],Hfuture[128];
#if defined(__x86_64__) && !defined(PORTABLE)
__attribute__((target("avx2"))) void bounds16(int*h, unsigned mask,int v,bool rising){
 __m256i a=_mm256_load_si256((__m256i*)h),b=_mm256_load_si256((__m256i*)(h+8)),val=_mm256_set1_epi32(v);
 __m256i x=_mm256_load_si256((__m256i*)lm[mask&255]),y=_mm256_load_si256((__m256i*)lm[mask>>8]);
 if(rising){a=_mm256_max_epi32(a,_mm256_and_si256(val,x));b=_mm256_max_epi32(b,_mm256_and_si256(val,y));}
 else{a=_mm256_blendv_epi8(a,_mm256_min_epi32(a,val),x);b=_mm256_blendv_epi8(b,_mm256_min_epi32(b,val),y);}
 _mm256_store_si256((__m256i*)h,a);_mm256_store_si256((__m256i*)(h+8),b);
}
__attribute__((target("avx2"))) bool test16(int*h,unsigned mask,int cut){
 __m256i v=_mm256_set1_epi32(cut);
 unsigned a=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v,_mm256_load_si256((__m256i*)h))));
 unsigned b=_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v,_mm256_load_si256((__m256i*)(h+8)))));
 return mask&(a|(b<<8));
}
#endif
inline unsigned bmask(int x,int y){return ((1U<<(y+1))-1)&(~0U<<x);}
inline bool small(int*h,int x,int y,int cut){
#if defined(__x86_64__) && !defined(PORTABLE)
 if(wide)return test16(h,bmask(x,y),cut);
#endif
 for(int k=x;k<=y;++k)if(h[k]<cut)return true;return false;
}
inline void update16(int*h,int x,int y,int v,bool rising){
#if defined(__x86_64__) && !defined(PORTABLE)
 if(wide){bounds16(h,bmask(x,y),v,rising);return;}
#endif
 if(rising)for(int k=x;k<=y;++k)h[k]=max(h[k],v);else for(int k=x;k<=y;++k)h[k]=min(h[k],v);
}
int main(){
#if defined(__x86_64__) && !defined(PORTABLE)
 wide=__builtin_cpu_supports("avx2");for(int m=0;m<256;++m)for(int j=0;j<8;++j)lm[m][j]=-(m>>j&1);
#endif
 int n;scanf("%d",&n);
 for(int i=0;i<n;++i){scanf("%d%d%d%d%d%d%d%d",m+i,d+i,a+i,b+i,h+i,dt+i,dx+i,dh+i);id[i]=i;
  int off=dx[i]*(m[i]-1);leftend[i]=a[i]+min(0,off);rightend[i]=b[i]+max(0,off);}
 sort(id,id+n,[](int i,int j){return leftend[i]<leftend[j];});
 for(int z=0;z<n;){int t=z+1,R=rightend[id[z]];while(t<n&&leftend[id[t]]<R){R=max(R,rightend[id[t]]);++t;}
  if(t==z+1){int i=id[z];miss+=!dx[i]&&dh[i]<=0?1:m[i];}
  else for(int j=z;j<t;++j){int i=id[j];int count=!dx[i]&&dh[i]<=0?1:m[i];
   for(int k=0;k<count;++k){int l=a[i]+k*dx[i],r=b[i]+k*dx[i];
    if(k&&dh[i]<=0){if(dx[i]>0)l=max(l,r-dx[i]);else if(dx[i]<0)r=min(r,l-dx[i]);}
    le[E]=l;ri[E]=r;ht[E]=h[i]+k*dh[i];day[E]=d[i]+k*dt[i];++E;
   }}z=t;
 }
 if(E){
  for(int i=0;i<E;++i)ev[i]=(P(day[i])<<32)+i;order(ev,E);
  int xmin=*min_element(le,le+E),xmax=*max_element(ri,ri+E),shift=0;
  while(((xmax-xmin-1)>>shift)>=16)++shift;
  for(int i=0;i<E;++i){binL[i]=(le[i]-xmin)>>shift;binR[i]=(ri[i]-1-xmin)>>shift;}
  fill(Hfuture,Hfuture+128,0x7fffffff);
  int past=0,lo=0x7fffffff,hi=-0x7fffffff;
  for(int i=0;i<E;){int j=i+1;unsigned D=ev[i]>>32;while(j<E&&(ev[j]>>32)==D)++j;
   for(int z=i;z<j;++z){int a=uint32_t(ev[z]);bool known=ht[a]>past||lo>le[a]||ri[a]>hi;
    if(!known){int x=binL[a],y=binR[a],H=ht[a];known=small(Hpast,x,y,H);}
    if(known)++miss;else flag[a]=1;}
   for(int z=i;z<j;++z){int a=uint32_t(ev[z]);past=max(past,ht[a]);lo=min(lo,le[a]);hi=max(hi,ri[a]);update16(Hpast,binL[a],binR[a],ht[a],true);}i=j;
  }
  int future=0x7fffffff;
  for(int j=E;j;){int i=j-1;unsigned D=ev[i]>>32;while(i>0&&(ev[i-1]>>32)==D)--i;
   for(int z=i;z<j;++z){int a=uint32_t(ev[z]);if(ht[a]>=future){if(small(Hfuture,binL[a],binR[a],ht[a]+1))flag[a]|=2;}}
   for(int z=i;z<j;++z){int a=uint32_t(ev[z]);if(flag[a]&1){future=min(future,ht[a]);update16(Hfuture,binL[a],binR[a],ht[a],false);}}j=i;
  }
  int low=*min_element(le,le+E),ne=0,keep=0;
  for(int z=0;z<E;++z){int i=uint32_t(ev[z]);if(!flag[i])continue;ev[keep++]=ev[z];endpoint[ne++]=(P(unsigned(le[i]-low))<<32)+2*i;endpoint[ne++]=(P(unsigned(ri[i]-low))<<32)+2*i+1;}
  E=keep;if(!E){printf("%d\n",miss);return 0;}order(endpoint,ne);
  int g=-1;unsigned old=~0U;
  for(int i=0;i<ne;++i){unsigned x=endpoint[i]>>32;unsigned j=uint32_t(endpoint[i]);if(x!=old){++g;old=x;}if(j&1)ri[j/2]=g;else le[j/2]=g;}
  int size=1;while(size<g)size*=2;
  long long span=0;for(int i=0;i<E;++i){int j=uint32_t(ev[i]);span+=ri[j]-le[j];}int mode=span<=1LL*E*(g<4096?48:650)?1:span<=1LL*E*8000?2:0;
  auto visit=[&](int a,bool put){return mode==1?flat(le[a],ri[a],ht[a],put):mode==2?grid(le[a],ri[a],ht[a],put):change(1,0,size,le[a],ri[a],ht[a],put);};
  for(int i=0;i<E;){int j=i+1;unsigned D=ev[i]>>32;while(j<E&&(ev[j]>>32)==D)++j;
   if(j-i==1){int a=unsigned(ev[i]);if(flag[a]==3)miss+=visit(a,true);else if(flag[a]&1)miss+=visit(a,false);else visit(a,true);}
   else{for(int z=i;z<j;++z){int a=unsigned(ev[z]);if(flag[a]&1)miss+=visit(a,false);}
    for(int z=i;z<j;++z){int a=unsigned(ev[z]);if(flag[a]&2)visit(a,true);}}
   i=j;
  }
 }
 printf("%d\n",miss);
}
