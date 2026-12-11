#include <cstdio>
#include <algorithm>
#include <numeric>
#include <cstdint>
#include <bit>
#if defined(__x86_64__)
#include <immintrin.h>
#endif
using namespace std;
constexpr int INF=1000000,W=50048;
pair<int,int> item[250],byprice[250];
int qm[500],ql[500],qr[500],ans[500],low[51],high[51],cheap[51],mass[51];
alignas(64) float tab[51][W];
int group_c[4],group_n[4],group_p[4][51];
int block_min[51][W/64+1];
uint64_t bits[51][W/64+2];
long long span(int n,int M,bool flip){
 int pref[251]={};for(int i=0;i<n;i++)pref[i+1]=pref[i]+(flip?-item[n-1-i].first:item[i].first);
 long long work=0;for(int i=1;i<=n;i++)for(int j=1;j<=min(M-1,i);j++)work+=pref[i]-pref[i-j]-pref[j];return work;
}
void plain(float* __restrict__ out,const float* __restrict__ prev,int width,int price){
 for(int k=0;k<width;k++)out[k]=min(out[k],prev[k]+price);
}
#if defined(__x86_64__)
__attribute__((target("avx"))) void relax8(float* out,const float* prev,int width,int price){
 auto p=_mm256_set1_ps(price);for(int k=0;k<width;k+=8){auto z=_mm256_add_ps(_mm256_loadu_ps(prev+k),p);_mm256_storeu_ps(out+k,_mm256_min_ps(_mm256_loadu_ps(out+k),z));}
}
#endif
void relax4(float* out,const float* prev,int width,int price){
 typedef float lanes __attribute__((vector_size(16)));float p=price;
 for(int k=0;k<width;k+=4){lanes a,b;__builtin_memcpy(&a,out+k,16);__builtin_memcpy(&b,prev+k,16);b+=p;a=a<b?a:b;__builtin_memcpy(out+k,&a,16);}
}
int extreme(const uint64_t* row,int l,int r,bool last){
 int u=l/64,v=r/64;
 for(int k=last?v:u;last?k>=u:k<=v;last?--k:++k){
  uint64_t z=row[k];if(k==u)z&=~0ULL<<(l%64);if(k==v)z&=~0ULL>>(63-r%64);
  if(z)return 64*k+(last?63-countl_zero(z):countr_zero(z));
 }return -1;
}
void enumerate_counts(int t,int d,int j,int sum,int price,int M){
 if(t==d){float &v=tab[j][sum-low[j]];v=min(v,float(price));return;}
 int stop=min(group_n[t],M-j);
 if(t+1==d){for(int k=0;k<=stop;k++){float &v=tab[j+k][sum-low[j+k]];v=min(v,float(price+group_p[t][k]));sum+=group_c[t];}}
 else for(int k=0;k<=stop;k++){enumerate_counts(t+1,d,j+k,sum,price+group_p[t][k],M);sum+=group_c[t];}
}
int main(){
 int n;if(scanf("%d",&n)!=1)return 0;for(int i=0;i<n;i++){int c,p;scanf("%d%d",&c,&p);item[i]={c,p};byprice[i]={p,c};}
 sort(item,item+n);sort(byprice,byprice+n);int K=min(n,50);
 for(int j=1;j<=K;j++){
  low[j]=low[j-1]+item[j-1].first;high[j]=high[j-1]+item[n-j].first;
  cheap[j]=cheap[j-1]+byprice[j-1].first;mass[j]=mass[j-1]+byprice[j-1].second;
 }
 int q;scanf("%d",&q);int M=0;
 for(int h=0;h<q;h++){
  int j,l,r;scanf("%d%d%d",&j,&l,&r);qm[h]=j;ql[h]=l*j;qr[h]=r*j;ans[h]=INF;
  if(j>K || ql[h]>high[j] || qr[h]<low[j])continue;
  if(ql[h]<=mass[j] && mass[j]<=qr[h]){ans[h]=cheap[j];continue;}
  ans[h]=-1;M=max(M,j);
 }
 if(M){
  int nn=0,run=0,last=-1;for(int i=0;i<n;i++){
   if(item[i].first!=last){last=item[i].first;run=0;}
   if(++run<=M)item[nn++]=item[i];
  }n=nn;
  bool flip=span(n,M,true)<span(n,M,false);
  if(flip){for(int i=0;i<n;i++)item[i].first=1000-item[i].first;reverse(item,item+n);
   for(int h=0;h<q;h++){int z=1000*qm[h]-ql[h];ql[h]=1000*qm[h]-qr[h];qr[h]=z;}}
  int c0=item[0].first,g=0;for(int i=1;i<n;i++)g=gcd(g,item[i].first-c0);g=max(1,g);
  for(int i=0;i<n;i++)item[i].first=(item[i].first-c0)/g;
  int p0=item[0].second,dc=item[n-1].first,dp=item[n-1].second-p0;
  bool linear=dc>0;for(int i=1;i<n;i++)if((item[i].second-p0)*dc!=dp*item[i].first)linear=false;
  bits[0][0]=1;fill(tab[0]+1,tab[0]+16,INF);
  for(int j=1;j<=M;j++){low[j]=low[j-1]+item[j-1].first;high[j]=high[j-1]+item[n-j].first;if(!linear)fill(tab[j],tab[j]+high[j]-low[j]+16,INF);}
  int pre[251]={};for(int i=0;i<n;i++)pre[i+1]=pre[i]+item[i].first;
  auto relax=relax4;
#if defined(FORCE_PLAIN)
  relax=plain;
#elif defined(__x86_64__) && !defined(FORCE_SSE2)
  if(__builtin_cpu_supports("avx"))relax=relax8;
#endif
  int d=1;for(int i=1;i<n;i++)d+=item[i-1].first!=item[i].first;
  if(!linear&&d<=4){
   int gidx=-1;for(int i=0;i<n;i++){
    if(i==0||item[i].first!=item[i-1].first)group_c[++gidx]=item[i].first;
    group_p[gidx][++group_n[gidx]]=item[i].second;
   }
   for(int t=0;t<d;t++){auto *p=group_p[t];sort(p+1,p+group_n[t]+1);partial_sum(p+1,p+group_n[t]+1,p+1);}
   enumerate_counts(0,d,0,0,0,M);
  }else for(int i=0;i<n;i++){
   auto[c,p]=item[i];for(int j=min(i+1,M);j>=1;j--){
    int width=pre[i]-pre[i-j+1]-low[j-1]+1,shift=c-item[j-1].first;
    if(!linear)relax(tab[j]+shift,tab[j-1],width,p);
    else{
     auto *to=bits[j]+shift/64,*from=bits[j-1];int t=shift%64,nw=(width+63)/64;
     if(!t){for(int k=0;k<nw;k++)to[k]|=from[k];}
     else{uint64_t carry=0;for(int k=0;k<nw;k++){auto v=from[k];to[k]|=carry|(v<<t);carry=v>>(64-t);}to[nw]|=carry;}
    }
   }
  }
  for(int h=0;h<q;h++)if(ans[h]<0){
   int j=qm[h],l=max(ql[h]-j*c0,0),r=qr[h]-j*c0;
   l=max(low[j],(l+g-1)/g);r=min(high[j],r/g);
   if(l>r)ans[h]=INF;
   else if(linear){
    int a=extreme(bits[j],l-low[j],r-low[j],dp<0);
    ans[h]=a<0?INF:int(j*p0+1LL*(low[j]+a)*dp/dc);
   }else{
    auto *row=tab[j];int a=l-low[j],b=r-low[j]+1,z=INF;
    while(a<b && a%64)z=min(z,int(row[a++]));
    while(a+64<=b){int &v=block_min[j][a/64];if(!v)v=*min_element(row+a,row+a+64);z=min(z,v);a+=64;}
    while(a<b)z=min(z,int(row[a++]));ans[h]=z;
   }
  }
 }
 for(int h=0;h<q;h++){if(ans[h]==INF)puts("impossible");else printf("%d\n",ans[h]);}
}
