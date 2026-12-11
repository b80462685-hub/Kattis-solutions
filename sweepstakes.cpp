#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;using ll=long long;
const int N=500,H=48,U=8192;constexpr double PI=3.1415926535897932384626433832795;
char ib[1<<16],ob[1<<16];int ip,ie,op;
int get(){if(ip==ie){ie=fread(ib,1,sizeof ib,stdin);ip=0;if(!ie)return 0;}return ib[ip++];}
int number(bool decimal=false){int c=get(),v=0;while(c&&c<=32)c=get();int d=-1;while(c>32){if(c=='.')d=0;else{v=v*10+c-'0';if(d>=0)d++;}c=get();}if(decimal){d=max(d,0);while(d++<6)v*=10;}return v;}
void flush(){fwrite(ob,1,op,stdout);op=0;}void out(double v,bool last){if(op+12>=int(sizeof ob))flush();int k=int(clamp(v,0.,1.)*10000000+.5);if(!k||k==10000000)ob[op++]=k?'1':'0';else{ob[op++]='0';ob[op++]='.';int pos=op+7;while(k%10==0){k/=10;pos--;}for(int j=pos;j>op;)ob[--j]='0'+k%10,k/=10;op=pos;}ob[op++]=last?'\n':' ';}
int hq;int row[N],col[N],len[U/2+1],Gseen[U/2+1],Sseen[U/2+1],seq,Cseen[U/2+1];
double gm[H+1],sm[H+1],cr[U/2+1][H+1],ci[U/2+1][H+1],gr[U/2+1],gi[U/2+1],sr[U/2+1],si[U/2+1],cs[U/2+1][N+1],sn[U/2+1][N+1];
double co[U],ss[U],pr[512],pii[512],outer[N+1],w[N+1],powbuf[N+4],pp[N+4];
void init(int m,int n){long double rows[H+1]{},cols[H+1]{},bc[H+1]{};for(int z=0;z<m+n;z++){long double v=(z<m?row[z]:col[z-m])*.000005L,p=1;auto &a=z<m?rows:cols;for(int h=0;h<=H;h++){a[h]+=p;p*=v;}}bc[0]=1;for(int h=0;h<=H;h++){long double t=0;for(int j=0;j<=h;j++)t+=bc[j]*rows[j]*cols[h-j];gm[h]=t;for(int i=min(h+1,H);i;i--)bc[i]+=bc[i-1];}
 for(int i=0;i<U;i++){co[i]=cos(2*PI*i/U);ss[i]=sin(2*PI*i/U);}}
void prep(int k){if(len[k])return;double x=.2*(co[k]-1),y=.2*ss[k],a=x,b=y,ab=hypot(x,y),p=ab;
 for(int h=1;h<=H;h++){cr[k][h]=a/h;ci[k][h]=b/h;double nr=b*y-a*x;b=-a*y-b*x;a=nr;p*=ab;if(p*(250000./(h+1))/(1-ab)<1e-15||h==H){len[k]=h;break;}}}
void subsetLog(int k){if(Sseen[k]==seq)return;Sseen[k]=seq;prep(k);double a=0,b=0;for(int h=1;h<=min(len[k],hq);h++)a+=sm[h]*cr[k][h],b+=sm[h]*ci[k][h];sr[k]=a;si[k]=b;}
void totalLog(int k){if(Gseen[k])return;Gseen[k]=1;prep(k);long double a=0,b=0;for(int h=1;h<=len[k];h++)a+=(long double)gm[h]*cr[k][h],b+=(long double)gm[h]*ci[k][h];gr[k]=a;gi[k]=b;}
void trig(int k){if(Cseen[k])return;Cseen[k]=1;for(int j=0;j<=N;j++){cs[k][j]=co[(k*j)&(U-1)];sn[k][j]=ss[(k*j)&(U-1)];}}
void moments(int s){int q=(s+3)&~3;for(int i=s;i<q;i++)pp[i]=0;for(int i=0;i<q;i++)powbuf[i]=1;for(int h=1;h<=hq;h++){double a=0,b=0,c=0,d=0;for(int j=0;j<q;j+=4){a+=(powbuf[j]*=pp[j]);b+=(powbuf[j+1]*=pp[j+1]);c+=(powbuf[j+2]*=pp[j+2]);d+=(powbuf[j+3]*=pp[j+3]);}sm[h]=(a+b)+(c+d);}}
int freq(int l,double v){if(v<=16.)return l/2;return min(l/2,int(ceil((l/PI)*asin(sqrt(16./v)))));}
// With the positive-exponent spectrum, perform its negative-exponent inverse.
void fft(int l){for(int i=1,j=0;i<l;i++){int b=l/2;for(;j&b;b/=2)j^=b;j^=b;if(i<j)swap(pr[i],pr[j]),swap(pii[i],pii[j]);}
 for(int n=2;n<=l;n*=2){int half=n/2,step=U/n;for(int i=0;i<l;i+=n)for(int j=0;j<half;j++){int a=i+j,b=a+half,k=j*step;double x=pr[b]*co[k]+pii[b]*ss[k],y=pii[b]*co[k]-pr[b]*ss[k];pr[b]=pr[a]-x;pii[b]=pii[a]-y;pr[a]+=x;pii[a]+=y;}}}
double bound(double v){return 12.+sqrt(144.+72.*v);}
int main(){int m=number(),n=number(),t=number(),q=number(),cells=m*n;ll tot=0;for(int i=0;i<m;i++)tot+=ll(row[i]=number(true))*n;for(int i=0;i<n;i++)tot+=ll(col[i]=number(true))*m;bool uniform=*min_element(row,row+m)==*max_element(row,row+m)&&*min_element(col,col+n)==*max_element(col,col+n);bool initialized=false;
 for(seq=1;seq<=q;seq++){int s=number(),maxp=0;ll sum=0,sum2=0;for(int j=0;j<s;j++){int r=number()-1,c=number()-1,z=row[r]+col[c];pp[j]=.000005*z;sum+=z;sum2+=ll(z)*z;maxp=max(maxp,z);}
 if(!sum||!t||sum==tot||t==cells){int k=!sum||!t?0:t==cells?s:t;for(int i=0;i<=s;i++)out(i==k,i==s);continue;}
 if(uniform){int lo=max(0,t-(cells-s)),hi=min(s,t),k=clamp(int((ll(s+1)*(t+1))/(cells+2)),lo,hi);w[k]=1;double z=1;for(int j=k;j<hi;j++){w[j+1]=w[j]*(s-j)*(t-j)/((j+1.)*(cells-s-t+j+1));z+=w[j+1];}for(int j=k;j>lo;j--){w[j-1]=w[j]*j*(cells-s-t+j)/((s-j+1.)*(t-j+1));z+=w[j-1];}for(int i=0;i<=s;i++)out(i<lo||i>hi?0:w[i]/z,i==s);continue;}
 if(!initialized){init(m,n);initialized=true;}double vm=sum*1e-6-sum2*1e-12,vc=max(0.,.2*gm[1]-.04*gm[2]-vm);int l=bit_ceil(unsigned(min(s+1,1+int(ceil(sum*1e-6+bound(vm)))))),f=freq(l,vm);
 // The two distributions see only retained frequencies. Bound the Taylor tail
 // for this subset at the largest angle it can ever be asked to evaluate.
 double maxSin=sin(PI*f/l);if(vc<=16)maxSin=1.;else maxSin=max(maxSin,min(1.,sqrt(16./vc)+PI/max(2.,8.*sqrt(vc))));
 double ratio=maxSin*2.e-6*maxp,power=ratio;hq=1;for(;hq<H;hq++){power*=ratio;if(s*power/((hq+1)*(1-ratio))<1e-16)break;}moments(s);
 if(sum<=2000000){ // A direct short DP: coefficients above its Chernoff cutoff are <1e-15.
 double mu=sum*1e-6;int cap=1;while(cap<=s&&(cap<=mu||cap-mu+cap*log(mu/cap)>-35.))cap++;cap=min(l-1,min(s,cap));fill(pr,pr+l,0.);pr[0]=l;
 for(int j=0;j<s;j++){double p=.2*pp[j];if(!p)continue;for(int k=min(cap,j+1);k>0;k--)pr[k]+=p*(pr[k-1]-pr[k]);pr[0]*=1-p;}}
 else{fill(pr,pr+l,0);fill(pii,pii+l,0);pr[0]=1.;for(int j=1;j<=f;j++){int k=j*(U/l);subsetLog(k);double a=exp(sr[k]),x=a*cos(si[k]),y=a*sin(si[k]);pr[l-j]=pr[j]=x;pii[j]=y;pii[l-j]=-y;}fft(l);}
 int lo=max(0,t-(cells-s)),hi=min({s,t,l-1});while(lo<=hi&&pr[lo]<l*1e-13)lo++;while(hi>=lo&&pr[hi]<l*1e-13)hi--;double mu=.2*(gm[1]-sm[1]);int need=int(ceil(max(abs(t-lo-mu),abs(t-hi-mu))+bound(vc)))+1;int L=bit_ceil(unsigned(max(2,min(cells-s+1,need))));int F=freq(L,vc);fill(outer+lo,outer+hi+1,1.);
 bool full=L<=512 && F*(hi-lo+1)>2*L*(bit_width(unsigned(L))-1);
 if(full){
  for(int i=lo;i<=hi;i++)w[i]=max(0.,pr[i]);
  fill(pr,pr+L,0.);fill(pii,pii+L,0.);pr[0]=1.;
  for(int j=1;j<=F;j++){int k=j*(U/L);totalLog(k);subsetLog(k);double mag=exp(min(0.,gr[k]-sr[k])),phase=gi[k]-si[k];double a=mag*cos(phase),b=mag*sin(phase);pr[j]=pr[L-j]=a;pii[j]=b;pii[L-j]=-b;}
  fft(L);for(int i=lo;i<=hi;i++)outer[i]=pr[(t-i)&(L-1)];
 }else{
 for(int j=1;j<=F;j++){int k=j*(U/L);totalLog(k);subsetLog(k);double mag=exp(min(0.,gr[k]-sr[k]))*(2*j==L?1:2),phase=gi[k]-si[k]-2*PI*(ll(j)*t%L)/L;double a=mag*cos(phase),b=mag*sin(phase);trig(k);for(int i=lo;i<=hi;i++)outer[i]+=a*cs[k][i]-b*sn[k][i];}
 }
 double z=0;for(int i=lo;i<=hi;i++){w[i]=(full?w[i]:max(0.,pr[i]))*max(0.,outer[i]);z+=w[i];}for(int i=0;i<=s;i++)out(i<lo||i>hi?0:w[i]/z,i==s);
 }flush();}
