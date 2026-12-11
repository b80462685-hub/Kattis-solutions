#include <cstdio>
#include <cmath>
#include <algorithm>
#include <array>
#include <cstring>
#ifdef __linux__
#include <sys/mman.h>
#endif
#if defined(__x86_64__) && !defined(FORCE_BASE)
#include <immintrin.h>
#endif
using namespace std;
constexpr int N=504;constexpr double INF=1e40;
int n,x[N],y[N],hx[2],hy[2],firstQ[N][2],lastQ[N][2];unsigned char mask[N][N],forbid[N][N];
alignas(1<<21) double dp[521][N],dpT[521][N],one[521][N],oneT[521][N];
alignas(64) double w[N][N];
using D2=double __attribute__((vector_size(16)));
inline D2 ld2(const double*p){D2 x;memcpy(&x,p,sizeof x);return x;}
inline D2 mn(D2 x,D2 y){return x<y?x:y;}
inline double dot0(const double *aa,const double*bb,int l,int r){
 if(l>=r)return INF;double best=INF;if(l&1){best=aa[l]+bb[l];l++;}
 auto a=(const double*)__builtin_assume_aligned(aa+l,16),b=(const double*)__builtin_assume_aligned(bb+l,16);r-=l;l=0;
 D2 c={INF,INF},d=c,e=c,f=c;
 for(;l+8<=r;l+=8){c=mn(c,ld2(a+l)+ld2(b+l));d=mn(d,ld2(a+l+2)+ld2(b+l+2));e=mn(e,ld2(a+l+4)+ld2(b+l+4));f=mn(f,ld2(a+l+6)+ld2(b+l+6));}
 c=mn(mn(c,d),mn(e,f));for(;l+2<=r;l+=2)c=mn(c,ld2(a+l)+ld2(b+l));best=min(best,min(c[0],c[1]));return l<r?min(best,a[l]+b[l]):best;
}
#if defined(__x86_64__) && !defined(FORCE_BASE)
__attribute__((target("avx2"))) inline double dot4(const double *a,const double*b,int l,int r){auto v=_mm256_set1_pd(INF);for(;l+4<=r;l+=4)v=_mm256_min_pd(v,_mm256_add_pd(_mm256_loadu_pd(a+l),_mm256_loadu_pd(b+l)));alignas(32)double c[4];_mm256_store_pd(c,v);double m=min(min(c[0],c[1]),min(c[2],c[3]));for(;l<r;l++)m=min(m,a[l]+b[l]);return m;}
__attribute__((target("avx512f"))) inline double dot8(const double *a,const double*b,int l,int r){auto v=_mm512_set1_pd(INF);for(;l+16<=r;l+=16){auto c=_mm512_add_pd(_mm512_loadu_pd(a+l),_mm512_loadu_pd(b+l)),d=_mm512_add_pd(_mm512_loadu_pd(a+l+8),_mm512_loadu_pd(b+l+8));v=_mm512_min_pd(v,_mm512_min_pd(c,d));}if(l+8<=r){v=_mm512_min_pd(v,_mm512_add_pd(_mm512_loadu_pd(a+l),_mm512_loadu_pd(b+l)));l+=8;}if(l<r){unsigned m=(1u<<(r-l))-1;auto c=_mm512_maskz_loadu_pd(m,a+l),d=_mm512_maskz_loadu_pd(m,b+l);v=_mm512_mask_min_pd(v,m,v,_mm512_add_pd(c,d));}return _mm512_reduce_min_pd(v);}
#endif
// dp = no house: unrestricted; one house: on the root triangle;
// two houses: separated by two diagonals. one = single house at depth one.
template<auto F> __attribute__((always_inline)) inline void core(){
 for(int i=n-3;i>=0;i--)for(int j=i+2;j<n;j++){double d=INF,e=INF;int h=mask[i][j],lo=i+1,hi=j;auto A=dp[i],B=dpT[j];if(!forbid[i][j]){
 // At a split k, each enclosed house moves right child -> root triangle -> left child.
 if(!h)d=F(A,B,lo,hi);else if(h!=3){int q=h>>1,g=clamp(lastQ[j][q]+1,lo,hi),b=clamp(firstQ[i][q],lo,hi);if(g<b)d=F(A,B,g,b);if(lo<g)e=F(A,B,lo,g);if(b<hi)e=min(e,F(A,B,b,hi));}
 else{int a=clamp(lastQ[j][0]+1,lo,hi),b=clamp(firstQ[i][0],lo,hi),c=clamp(lastQ[j][1]+1,lo,hi),f=clamp(firstQ[i][1],lo,hi);int l=min(a,c),g=max(a,c),v=min(b,f),r=max(b,f);
 if(lo<l)d=F(A,B,lo,l);if(v<g)d=min(d,F(A,B,v,g));if(r<hi)d=min(d,F(A,B,r,hi));if(l<min(g,v))d=min(d,F(A,oneT[j],l,min(g,v)));if(max(g,v)<r)d=min(d,F(one[i],B,max(g,v),r));}}
 dp[i][j]=dpT[j][i]=d+w[i][j];if(h==1||h==2)one[i][j]=oneT[j][i]=e+w[i][j];}
}
void run0(){core<dot0>();}
#if defined(__x86_64__) && !defined(FORCE_BASE)
__attribute__((target("avx2"))) void run4(){core<dot4>();}
__attribute__((target("avx512f"))) void run8(){core<dot8>();}
#endif
int main(){int which=0;
#ifdef __linux__
#if defined(MADV_HUGEPAGE) && !defined(NO_THP)
 for(auto a:{dp,dpT,one,oneT})madvise(a,1<<21,MADV_HUGEPAGE);
#endif
#endif
 if(scanf("%d",&n)!=1)return 1;for(int i=0;i<n;i++)scanf("%d%d",x+i,y+i);for(int i=0;i<2;i++)scanf("%d%d",hx+i,hy+i);
#if defined(__x86_64__) && !defined(FORCE_BASE)
 if(__builtin_cpu_supports("avx2"))which=1;
#ifndef FORCE_AVX2
 if(__builtin_cpu_supports("avx512f"))which=2;
#endif
#endif
 // The cut is arbitrary; anchoring near the houses often leaves longer empty caps.
 int start=0,least=1<<30;
 for(int i=0;i<n;i++){
  int dx=2*x[i]-hx[0]-hx[1],dy=2*y[i]-hy[0]-hy[1],key=dx*dx+dy*dy;
  if(key<least){least=key;start=i;}
 }
 rotate(x,x+start,x+n);rotate(y,y+start,y+n);
 for(int i=0;i<n;i++)for(int q=0;q<2;q++){firstQ[i][q]=n;lastQ[i][q]=-1;}
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){int dx=x[j]-x[i],dy=y[j]-y[i];w[i][j]=(i+1==j||(i==0&&j==n-1))?0:sqrt(double(dx*dx+dy*dy));for(int q=0;q<2;q++){int side=dx*(hy[q]-y[i])-dy*(hx[q]-x[i]);if(!side)forbid[i][j]=1;if(side>0){mask[i][j]|=1<<q;firstQ[i][q]=min(j,firstQ[i][q]);lastQ[j][q]=max(i,lastQ[j][q]);}}}
 // Consecutive separating diagonals are two edges of the middle triangle.
 int degree[N]={};bool viable=false;for(int i=0;i<n;i++)for(int j=i+2;j<n;j++)if(!forbid[i][j]&&(mask[i][j]==1||mask[i][j]==2)){degree[i]++;degree[j]++;if(degree[i]>=2||degree[j]>=2)viable=true;}if(!viable){puts("IMPOSSIBLE");return 0;}
 if(which==2){
#if defined(__x86_64__) && !defined(FORCE_BASE)
 run8();
#endif
 }else if(which==1){
#if defined(__x86_64__) && !defined(FORCE_BASE)
 run4();
#endif
 }else run0();
 double ans=dp[0][n-1];if(ans>=INF)puts("IMPOSSIBLE");else printf("%.8f\n",ans);}
