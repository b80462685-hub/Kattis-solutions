#include <cstdio>
#include <bit>
#include <algorithm>
#include <cstdint>
using namespace std;
using U=uint64_t;
static int C[61][61],D[61][61],q[61][61],r2[61][61];
static double dp[966468],inv[61];
int main(){
 int n,k;if(scanf("%d%d",&n,&k)!=2)return 0;
 int cnt[101]={},a[61]={};for(int i=0,t;i<n;i++){scanf("%d",&t);++cnt[t];}
 int top=*max_element(cnt,cnt+101);
 if(top*2>=n){printf("%d\n",k*(n-top));return 0;}
 for(int j=0;j<=n;j++)C[0][j]=1;
 for(int t=1;t<=n;t++)for(int j=1;j<=n;j++){C[t][j]=C[t][j-1]+(j<=t?C[t-j][j]:0);D[t][j]=C[t][j]-C[t-1][j];}
 sort(cnt,cnt+k+1,ranges::greater{});
 int target=0,t=n,prev=n;
 for(int i=0;t;i++){int b=cnt[i];target+=C[t][prev]-C[t][b];t-=b;prev=b;}
 for(int b=2;b<=n;b++)for(int f=0;f<=n;f++){q[b][f]=(b+f)/(b-1);r2[b][f]=(b+f)%(b-1);}
 for(int j=1;j<=n;j++)inv[j]=1./j;
 // A block fixes every part >= 3; T is its residual total of ones and twos.
 U mask=U(1)<<n;a[n]=1;int len=1,T=0;
 for(int R=0;;){
  int u=T/2;
  int high=mask ? 63-countl_zero(mask) : 0;
  if(2*high>=n){
   fill(dp+R,dp+R+u+1,n-high);
  }else if(!T){
   double v=1;int low=0,delta=0,old=0;
   for(U m=mask;m;m&=m-1){int b=countr_zero(m),f=a[b],ways=f-!old;
    if(old)delta+=D[low][old]-D[low][b];
    if(ways)v+=ways*dp[R+delta-C[low+(f-1)*b-1][b]];
    old=b;low+=f*b;
   }dp[R]=v*inv[len-1];
  }else{
   double sum[31];fill(sum,sum+u+1,1.);
   int low=T,delta=0,old=1,L=R+u;
   // Fixed-prefix targets occupy consecutive slots across the entire block.
   for(U m=mask;m;m&=m-1){int b=countr_zero(m),f=a[b];
    delta+=D[low][old]-D[low][b];
    int i=L+delta-C[low+(f-1)*b-1][b];
    for(int h=0;h<u+(T%2);h++)sum[h]+=f*dp[i-h];
    if(!(T%2))sum[u]+=f*dp[i-u+1];
    old=b;low+=f*b;
   }
   for(int h=u;h>=0;h--){int ones=T-2*h,w=h-!ones;
    if(w)sum[h]+=w*dp[R-h+!ones];
    if(ones>=2)sum[h]+=(ones-1)*dp[L-h-1];
    dp[L-h]=sum[h]*inv[len+T-h-1];
   }
  }
  if(target<=R+u){printf("%.12f\n",k*dp[target]);return 0;}
  R+=u+1;
  int b=countr_zero(mask);
  if(--a[b]==0)mask^=U(1)<<b;
  int f=q[b][T],r=r2[b][T];len--;
  if(b>3){a[b-1]+=f;mask|=U(1)<<(b-1);len+=f;T=0;}else T=f*2;
  if(r>=3){a[r]++;mask|=U(1)<<r;len++;}else T+=r;
 }
}
