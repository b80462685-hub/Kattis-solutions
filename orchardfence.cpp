#include <cstdio>
#include <cmath>
#include <algorithm>
#include <numeric>
#include <numbers>
#include <utility>
using namespace std;
using I=long long;
constexpr int M=1024;
static I x[2001],y[2001];
static unsigned long long seq[2001];
static double prob[2001],w[2001];
using Point=pair<I,I>;
static I cross(Point a,Point b,Point c){return (b.first-a.first)*(c.second-a.second)-(b.second-a.second)*(c.first-a.first);}
static double hull(int n){
 Point p[2000],q[4001];for(int i=0;i<n;i++)p[i]={x[i],y[i]};sort(p,p+n);
 int m=0;for(int j=0;j<2;j++){int t=m;
  for(int i=0;i<n;i++){Point v=p[j?n-1-i:i];while(m>t+1&&cross(q[m-2],q[m-1],v)<=0)m--;q[m++]=v;}m--;}
 double length=0;for(int j=0;j<m;j++){auto [a,b]=q[j];auto [c,d]=q[(j+1)%m];length+=hypot(double(a-c),double(b-d));}
 return length/100;
}
int main(){
 int n,k,d;if(scanf("%d%d%d",&n,&k,&d)!=3)return 0;
 double cx,cy;for(int i=0;i<n;++i){scanf("%lf%lf",&cx,&cy);x[i]=llround(cx*100);y[i]=llround(cy*100);seq[i+1]=i;}
 double fence=d*numbers::pi,per=0;
 if(k==n&&n>1)per=hull(n);
 else if(k==2||k==3){
  for(int i=0;i<n;i++)for(int j=0;j<i;j++){double a=x[i]-x[j],b=y[i]-y[j];per+=sqrt(a*a+b*b);}
  per*=2.*k/(double(n)*(n-1)*100);
 }else if(k>1){
  prob[0]=double(k)/n;for(int i=1;i<=n-k;i++){prob[i]=prob[i-1]*(n-k-i+1)/(n-i);if(prob[i]<1e-22)break;}
  int top=0;for(int i=0;i<n/2;i++){w[i]=prob[i]-prob[n-1-i];if(w[i]>0)top=i+1;}
  // Integrate expected projection width with a certified relative error.
  constexpr I scale=1000000000LL,bias=1500000000000000LL;
  for(int j=0;j<M;j++){
   double a=numbers::pi*j/M;I dx=llround(scale*cos(a)),dy=llround(scale*sin(a));
   for(int i=1;i<=n;i++){unsigned p=seq[i]&2047;seq[i]=((unsigned long long)(bias+dx*x[p]+dy*y[p])<<11)|p;}
   // Direction advances monotonically; each unordered point pair crosses at most once.
   if(!j)sort(seq+1,seq+n+1);
   else for(int i=2;i<=n;i++){auto v=seq[i];if(v<seq[i-1]){int p=i;
    do{seq[p]=seq[p-1];--p;}while(v<seq[p-1]);seq[p]=v;}}
   double v=0;for(int i=0;i<top;i++)v+=w[i]*((seq[n-i]>>11)-(seq[1+i]>>11));per+=v;
  }
  per*=4*tan(numbers::pi/(4*M))/(scale*100.);
 }
 printf("%.12f\n",per+fence);
}
