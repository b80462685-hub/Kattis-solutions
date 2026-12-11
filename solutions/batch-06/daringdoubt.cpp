#include <algorithm>
#include <bit>
#include <cstdio>
#include <cstdint>
#include <cstring>
#if defined(__x86_64__)
#include <immintrin.h>
#endif
using namespace std;
constexpr int N=300005,B=32,K=15,G=(N+B-1)/B;
// A rank is one-based; zero is reserved for a missing label.
int ranks[2*N],where[N],p[N],fminv[N],fmaxv[N],bminv[N],bmaxv[N],lo[K][G],hi[K][G],starts[N],ends[N],height[N];
constexpr int CAP=1<<17;unsigned char buf[CAP+16];int at,sz;
inline void fillbuf(){int r=sz-at;if(r)memmove(buf,buf+at,r);sz=r+fread(buf+r,1,CAP-r,stdin);at=0;memset(buf+sz,0,16);}
inline int rd(){for(;;){if(sz-at<9)fillbuf();while(at<sz&&buf[at]<=32)++at;if(at<sz)break;}if(sz-at<8)fillbuf();
 uint64_t w;memcpy(&w,buf+at,8);
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
 w=__builtin_bswap64(w);
#endif
 unsigned d=countr_zero(~w&0x1010101010101010ull)/8;at+=d;w=(w&0x0f0f0f0f0f0f0f0full)<<(8*(8-d));w=(w*10+(w>>8))&0x00ff00ff00ff00ffull;w=(w*100+(w>>16))&0x0000ffff0000ffffull;return (w&65535)*10000+(w>>32);
}
static int cuts[N];alignas(64)static unsigned char lane[64];
static long long scalar(const int* v,int l,int e){long long a=0;for(int i=l;i<e;i++){int mn=v[i],mx=mn;for(int j=i;j<e;j++){mn=min(mn,v[j]);mx=max(mx,v[j]);a+=mx-mn==j-i;}}return a;}
#if defined(__x86_64__)
__attribute__((target("avx512bw,avx512f,popcnt"))) static long long micro(const int* v,int l,int e,int base){
 long long ans=0;auto idx=_mm512_load_si512(lane);
 for(int st=l;st<e;st+=64){auto a=_mm512_set1_epi8(-1),b=_mm512_setzero_si512();for(int j=st;j<e;j++){auto u=_mm512_set1_epi8(v[j]-base),t=_mm512_set1_epi8(j-st);auto mask=~uint64_t(0)>>(63-min(63,j-st));a=_mm512_mask_min_epu8(a,mask,a,u);b=_mm512_mask_max_epu8(b,mask,b,u);ans+=__builtin_popcountll(mask&_mm512_cmpeq_epi8_mask(_mm512_sub_epi8(b,a),_mm512_sub_epi8(t,idx)));}}
 return ans;
}
static long long basic16(const int* v,int l,int e,int base){
 auto idx=_mm_load_si128((const __m128i*)lane),ones=_mm_set1_epi8(-1);long long ans=0;
 for(int st=l;st<e;st+=16){auto a=ones,b=_mm_setzero_si128();for(int j=st;j<e;j++){auto u=_mm_set1_epi8(v[j]-base),age=_mm_set1_epi8(j-st);if(j-st<15){auto mask=_mm_cmpeq_epi8(_mm_min_epu8(idx,age),idx);a=_mm_min_epu8(a,_mm_or_si128(u,_mm_andnot_si128(mask,ones)));b=_mm_max_epu8(b,_mm_and_si128(u,mask));auto eq=_mm_and_si128(mask,_mm_cmpeq_epi8(_mm_sub_epi8(b,a),_mm_sub_epi8(age,idx)));ans+=__builtin_popcount(_mm_movemask_epi8(eq));}else{a=_mm_min_epu8(a,u);b=_mm_max_epu8(b,u);ans+=__builtin_popcount(_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_sub_epi8(b,a),_mm_sub_epi8(age,idx))));}}}return ans;
}
__attribute__((target("avx512bw,avx512f,popcnt"))) static long long micro16(const int* v,int l,int e,int base){
 auto idx=_mm512_cvtepu8_epi16(_mm256_load_si256((const __m256i*)lane));long long a=0;
 for(int st=l;st<e;st+=32){auto mn=_mm512_set1_epi16(-1),mx=_mm512_setzero_si512();for(int j=st;j<e;j++){auto x=_mm512_set1_epi16(v[j]-base),t=_mm512_set1_epi16(j-st);unsigned m=~0u>>(31-min(31,j-st));mn=_mm512_mask_min_epu16(mn,m,mn,x);mx=_mm512_mask_max_epu16(mx,m,mx,x);a+=__builtin_popcount(m&_mm512_cmpeq_epi16_mask(_mm512_sub_epi16(mx,mn),_mm512_sub_epi16(t,idx)));}}return a;
}
#endif
static int simd;
static long long piece(const int* v,int l,int e,int base){
#if defined(__x86_64__) && !defined(SCALAR)
 if(e-l>=7){if(simd==2){return e-l<=256?micro(v,l,e,base):micro16(v,l,e,base);}if(e-l<=256)return basic16(v,l,e,base);}
#endif
 return scalar(v,l,e);
}
// A direct (or reverse-direct) split counts all cross-block intervals at once.
static long long certified(const int* v,int n,int base){
 int dir=1,ct=0,big=0,old=0,cap=simd==2?384:simd?128:28;for(int pass=0;pass<2;pass++){int mx=0;ct=big=old=0;for(int i=0;i<n;i++){int x=dir>0?v[i]-base+1:n-(v[i]-base);mx=max(mx,x);if(mx==i+1){cuts[ct++]=i+1;big=max(big,i+1-old);old=i+1;}}
 if(big<=cap)break;dir=-dir;}
 if(big>cap)return -1;
 long long a=1LL*ct*(ct-1)/2;int l=0;
 for(int h=0;h<ct;h++){int end=cuts[h],k=end-l;if(k<=2)a+=k*(k+1)/2;else a+=piece(v,l,end,dir>0?base+l:base+n-end);l=end;}return a;
}
static int segment[N];
static long long smallruns(int n,int m){
 int g=0;for(int j=0;j<m;j++)if(p[j]>n)++g;else segment[p[j]]=g;
 long long ans=0;for(int l=1;l<=n;){if(!where[l]){++l;continue;}int r=l+1,mi=where[l],mx=mi;while(r<=n&&where[r]&&segment[r]==segment[l]){mi=min(mi,where[r]);mx=max(mx,where[r]);++r;}int w=r-l;
  if(w<=16){ans+=scalar(where,l,r);}
  else if(w<=256&&mx-mi<256&&simd)ans+=piece(where,l,r,mi);
  else if(mx-mi==w-1){long long x=certified(where+l,w,mi);if(x<0)return -1;ans+=x;}else return -1;l=r;
 }return ans;
}
static int ls[N],rs[N];
static void coarse(const int* data,int n){int len=(n+B-1)/B;for(int b=0;b<len;b++){int x=1000000,y=-1;for(int j=b*B;j<min(n,(b+1)*B);j++){x=min(x,data[j]);y=max(y,data[j]);}lo[0][b]=x;hi[0][b]=y;}
 for(int k=1;(1<<k)<=len;k++){int d=1<<(k-1);for(int i=0;i+2*d<=len;i++){lo[k][i]=min(lo[k-1][i],lo[k-1][i+d]);hi[k][i]=max(hi[k-1][i],hi[k-1][i+d]);}}
}
static inline void interior(int ba,int bb,int &mn,int &mx){int w=bb-ba-1;if(w>0){int h=bit_width(unsigned(w))-1,j=bb-(1<<h);mn=min(lo[h][ba+1],lo[h][j]);mx=max(hi[h][ba+1],hi[h][j]);}else{mn=1000000;mx=-1;}}
// A nontrivial interval requires an independently viable first and last edge.
static long long candidates(int n,int m,int common){
 if(n<1000||m<1000)return -1;
 int total=0,broad=0;for(int i=1;i<n;i+=max(1,n/512)){int a=where[i],b=where[i+1];if(a&&b){++total;broad+=abs(a-b)>m/32;}}if(total<8||2*broad<total)return -1;
 coarse(p,m);int nl=0,nr=0;
 for(int i=1;i<n;i++){int a=where[i]-1,b=where[i+1]-1;if(a<0||b<0)continue;if(a>b)swap(a,b);
  int ba=a/B,bb=b/B,mn,mx;interior(ba,bb,mn,mx);if(mn<i&&mx>i+1)continue;
  int aend=min(b+1,(ba+1)*B);for(int j=a;j<aend;j++){mn=min(mn,p[j]);mx=max(mx,p[j]);}
  if(ba!=bb)for(int j=bb*B;j<=b;j++){mn=min(mn,p[j]);mx=max(mx,p[j]);}
  if(mn>=i)ls[nl++]=i;if(mx<=i+1)rs[nr++]=i+1;
  if(1LL*nl*nr>n/2)return -1;
 }
 if(!nl||!nr)return common;
 coarse(where+1,n);long long ans=common;int z=0;
 for(int x=0;x<nl;x++){int l=ls[x],a=l-1;while(z<nr&&rs[z]<=l)++z;
  for(int y=z;y<nr;y++){int b=rs[y]-1,ba=a/B,bb=b/B,mn,mx;interior(ba,bb,mn,mx);if(!mn||mx-mn>b-a)continue;
   int aend=min(b+1,(ba+1)*B);for(int j=a;j<aend;j++){mn=min(mn,where[j+1]);mx=max(mx,where[j+1]);}
   if(ba!=bb)for(int j=bb*B;j<=b;j++){mn=min(mn,where[j+1]);mx=max(mx,where[j+1]);}
   ans+=mn>0&&mx-mn==b-a;
  }
 }return ans;
}
static int turns[N],tag[N];
static long long monotones(int n,int m,int common){
 int t=0,lim=m/48+2;
 for(int j=1;j+1<m;j++)if((p[j]<=p[j-1]&&p[j]<=p[j+1])||(p[j]>=p[j-1]&&p[j]>=p[j+1])){if(t==lim)return -1;turns[t++]=j;}
 if(!t){int z=0;long long a=0;for(int r=1;r<=n;r++)if(where[r]){z=(r>1&&where[r-1]&&abs(where[r]-where[r-1])==1)?z+1:1;a+=z;}else z=0;return a;}
 for(int j=0,b=0;j<m;j++){if(b<t&&turns[b]==j)++b;if(p[j]<=n)tag[p[j]]=b;}
 for(int j=0;j<t;j++)lo[0][j]=hi[0][j]=p[turns[j]];
 for(int k=1;(1<<k)<=t;k++){int d=1<<(k-1);for(int j=0;j+2*d<=t;j++){lo[k][j]=min(lo[k-1][j],lo[k-1][j+d]);hi[k][j]=max(hi[k-1][j],hi[k-1][j+d]);}}
 // The second stack stores suffix minima of the first stack depth.
 int ns=1,ne=1;starts[0]=1;ends[0]=n+2;height[0]=0;long long ans=common;
 for(int r=2;r<=n;r++){int mn=0,mx=n+1;
  if(where[r-1]&&where[r]){mn=r-1;mx=r;int u=tag[r-1],v=tag[r];if(u!=v){if(u>v)swap(u,v);int k=bit_width(unsigned(v-u))-1,j=v-(1<<k);mn=min(mn,min(lo[k][u],lo[k][j]));mx=max(mx,max(hi[k][u],hi[k][j]));}}
  while(ns&&starts[ns-1]>mn)--ns;int z=ns;while(ne>1&&ends[ne-1]<=r){z=min(z,height[--ne]);}height[ne-1]=min(height[ne-1],z);
  if(mx>r){ends[ne]=mx;height[ne++]=ns;}else ans+=ns-height[ne-1];starts[ns++]=r;
 }return ans;
}
int main(){int n=rd(),m=rd(),M=rd(),common=n+m-M;
 for(int i=1;i<=n;i++)ranks[rd()]=i;
 for(int j=1;j<=m;j++){int u=ranks[rd()];p[j-1]=u?u:n+1;if(u)where[u]=j;}
 if(common<=1){printf("%d\n",common);return 0;}
 for(int i=0;i<64;i++)lane[i]=i;
#if defined(__x86_64__) && !defined(SCALAR)
 simd=1;
#ifndef BASELINE
 if(__builtin_cpu_supports("avx512bw")&&__builtin_cpu_supports("popcnt"))simd=2;
#endif
#endif
 if(common==n&&m==n){long long v=certified(p,n,1);if(v>=0){printf("%lld\n",v);return 0;}}
 if(n!=common||m!=common){long long h=smallruns(n,m);if(h>=0){printf("%lld\n",h);return 0;}}
 long long rv=monotones(n,m,common);if(rv>=0){printf("%lld\n",rv);return 0;}
 long long ca=candidates(n,m,common);if(ca>=0){printf("%lld\n",ca);return 0;}
 int nb=(m+B-1)/B;
 for(int b=0;b<nb;b++){int a=b*B,e=min(a+B,m),x=n+1,y=0;for(int i=a;i<e;i++){x=min(x,p[i]);y=max(y,p[i]);fminv[i]=x;fmaxv[i]=y;}lo[0][b]=x;hi[0][b]=y;x=n+1;y=0;for(int i=e-1;i>=a;--i){x=min(x,p[i]);y=max(y,p[i]);bminv[i]=x;bmaxv[i]=y;}}
 for(int h=1;(1<<h)<=nb;h++){int t=1<<(h-1);for(int b=0;b+(2*t)<=nb;b++){lo[h][b]=min(lo[h-1][b],lo[h-1][b+t]);hi[h][b]=max(hi[h-1][b],hi[h-1][b+t]);}}
 // The second stack stores suffix minima of the first stack depth.
 int ns=1,ne=1;starts[0]=1;ends[0]=n+2;height[0]=0;long long ans=common;
 for(int r=2;r<=n;r++){
  int a=where[r-1]-1,b=where[r]-1,mn=0,mx=n+1;
  if(a>=0&&b>=0){if(a>b)swap(a,b);int x=a/B,y=b/B;if(x==y){mn=p[a];mx=p[a];for(int i=a+1;i<=b;i++){mn=min(mn,p[i]);mx=max(mx,p[i]);}}
   else{mn=min(bminv[a],fminv[b]);mx=max(bmaxv[a],fmaxv[b]);int w=y-x-1;if(w){int h=bit_width(unsigned(w))-1,t=1<<h;mn=min(mn,min(lo[h][x+1],lo[h][y-t]));mx=max(mx,max(hi[h][x+1],hi[h][y-t]));}}}
  while(ns&&starts[ns-1]>mn)--ns;
  int z=ns;while(ne>1&&ends[ne-1]<=r){z=min(z,height[--ne]);}height[ne-1]=min(height[ne-1],z);
  if(mx>r){ends[ne]=mx;height[ne++]=ns;}else ans+=ns-height[ne-1];
  starts[ns++]=r;
 }
 printf("%lld\n",ans);
}
