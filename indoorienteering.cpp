#include <cstdio>
#include <algorithm>
#include <numeric>
#include <cstdint>
#include <climits>
using namespace std;
using ll=long long;
constexpr int MAX=1<<13;
ll raw[14][14],e[13][13],mn[MAX][13],mx[MAX][13],mem[1500000],keys[1024];
int off[MAX][13],ct[MAX][13],head[65536],nxt[1024],m,all,tmp[13];
uint64_t slacks[MAX][13];int stamp;
template<bool mixed> bool match(int S,int T,int p,ll target){
 auto hh=[](ll z){uint64_t x=(uint64_t)z;if constexpr(mixed){x^=x>>31;x*=0x9e3779b97f4a7c15ull;x^=x>>29;x*=0xbf58476d1ce4e5b9ull;}else x*=0x9e3779b97f4a7c15ull;return unsigned(x>>48);};
 stamp+=1024;int at=0,clash=0;
 for(int w=S;w;w&=w-1){int u=__builtin_ctz(w),s=off[S][u],k=ct[S][u];ll h=e[u][p];
    for(int j=0;j<k;j++){ll val=mem[s+j]+h;unsigned b=hh(val);int tail=head[b];
      if(tail>stamp){if(keys[tail&1023]==val)continue;clash++;}
      keys[++at]=val;nxt[at]=tail;head[b]=stamp+at;
    }
 }
 if constexpr(!mixed){if(clash>at/4 && clash>8)return match<true>(S,T,p,target);}
 bool dense=mixed && clash>at/3 && clash>8;if(dense)sort(keys+1,keys+at+1);
 for(int w=T;w;w&=w-1){int u=__builtin_ctz(w),s=off[T][u],k=ct[T][u];ll h=target-e[u][p];
    if(dense){for(int j=0;j<k;j++)if(binary_search(keys+1,keys+at+1,h-mem[s+j]))return true;}
    else for(int j=0;j<k;j++){ll val=h-mem[s+j];for(int u=head[hh(val)];u>stamp;u=nxt[u&1023])if(keys[u&1023]==val)return true;}
 }return false;
}
bool modularly_impossible(int n,ll target){
 ll a[100],pre[101]={},suf[101]={};int len=0;
 for(int i=1;i<n;i++)for(int j=0;j<i;j++)a[len++]=raw[i][j];sort(a,a+len);
 for(int i=1;i<len;i++)pre[i]=gcd(pre[i-1],a[i]-a[i-1]);
 for(int i=len-2;i>=0;i--)suf[i]=gcd(suf[i+1],a[i+1]-a[i]);
 for(int i=0;i<len;i++){
   ll base=i?a[0]:a[1],g=i==0?suf[1]:i==len-1?pre[i-1]:gcd(gcd(pre[i-1],suf[i+1]),a[i+1]-a[i-1]);
   ll z=target-base*n,d=a[i]-base;
   if(g){if(z%g && (z-d)%g)return true;}else if(z && z!=d)return true;
 }
 // If the edge residues fit in a short circular interval, the n-edge
 // sum must fit in its n-fold dilation. Modulus guesses affect speed only.
 ll moduli[4300];int mc=0;
 for(int i=1;i<len;i++)if(a[i]!=a[i-1]){
  ll d=a[i]-a[i-1];moduli[mc++]=d;
  for(int j=1;j<i;j++)if(a[j]!=a[j-1])moduli[mc++]=gcd(d,a[j]-a[j-1]);
 }
 sort(moduli,moduli+mc);mc=unique(moduli,moduli+mc)-moduli;
 for(int t=0;t<mc;t++){ll q=moduli[t];if(q<2)continue;ll lo=0,hi=0;
  for(int i=1;i<len&&n*(hi-lo)<q;i++){ll z=(a[i]-a[0])%q;if(z>q/2)z-=q;lo=min(lo,z);hi=max(hi,z);}
  if(n*(hi-lo)>=q)continue;
  ll rem=(target-n*(a[0]+lo))%q;if(rem<0)rem+=q;
  if(rem>n*(hi-lo))return true;
 }
 // Discard the graph constraints: any tour must still use n distinct edges.
 // A modulus occurring as a value gap often leaves just 1--3 edge residues.
 ll last=0;
 for(int i=1;i<len;i++){
  ll q=a[i]-a[i-1];if(q<2 || q==last)continue;last=q;
  ll r[3];int count[3]={},k=0;
  for(int j=0;j<len;j++){ll z=a[j]%q;int h=0;while(h<k&&r[h]!=z)h++;if(h==3){k=4;break;}if(h==k)r[k++]=z;count[h]++;}
  if(k>3)continue;
  ll z=target%q;bool ok=false;
  for(int x=0;x<=min(n,count[0]);x++)for(int y=0;y<=min(n-x,count[1]);y++){
   int u=n-x-y;if(u<=count[2] && (x*r[0]+y*(k>1?r[1]:0)+u*(k>2?r[2]:0))%q==z)ok=true;}
  if(!ok)return true;
 }
 for(int dir=0;dir<2;dir++){
  ll sum[101]={};for(int i=0;i<len;i++)sum[i+1]=sum[i]+a[i];
  for(int i=max(n,len-10);i<len;i++)if(a[i]-a[i-1]>n*(a[i-1]-a[0])){
   int h=len-i;ll sums[1024]={};bool ok=false;
   for(int mask=0;mask<(1<<h);mask++){if(mask)sums[mask]=sums[mask&(mask-1)]+a[i+__builtin_ctz((unsigned)mask)];
    int k=n-__builtin_popcount((unsigned)mask);ll rem=target-sums[mask];
    if(k>=0&&sum[k]<=rem&&rem<=sum[i]-sum[i-k]){ok=true;break;}}
   if(!ok)return true;break;
  }
  ll high=a[len-1];reverse(a,a+len);for(int i=0;i<len;i++)a[i]=high-a[i];target=n*high-target;
 }
 return false;
}
bool solve(int n,ll L){
 if(n==2)return raw[0][1]*2==L;
 if(modularly_impossible(n,L))return false;
 m=n-1;all=(1<<m)-1;ll target=-L,lo=LLONG_MAX,hi=0;
 for(int u=0;u<m;u++){
  target+=2*raw[0][u+1];
  for(int v=0;v<u;v++){
   ll z=raw[0][u+1]+raw[0][v+1]-raw[u+1][v+1];
   e[u][v]=e[v][u]=z;lo=min(lo,z);hi=max(hi,z);
  }
 }
 target-=lo*(m-1);if(target<0 || target>(hi-lo)*(m-1))return false;
 ll g=0;for(int u=0;u<m;u++)for(int v=0;v<u;v++)g=gcd(g,e[u][v]-lo);
 if(!g)return !target;
 if(target%g)return false;target/=g;
 for(int u=0;u<m;u++)for(int v=0;v<u;v++)e[u][v]=e[v][u]=(e[u][v]-lo)/g;
 for(int S=1;S<=all;S++)for(int z=S;z;z&=z-1){
  int u=__builtin_ctz(z),sub=S^(1<<u);if(!sub)continue;ll a=LLONG_MAX,b=0;
  for(int w=sub;w;w&=w-1){int v=__builtin_ctz(w);a=min(a,mn[sub][v]+e[u][v]);b=max(b,mx[sub][v]+e[u][v]);}mn[S][u]=a;mx[S][u]=b;
 }
 lo=*min_element(mn[all],mn[all]+m);hi=*max_element(mx[all],mx[all]+m);
 if(target==lo||target==hi)return true;
 if(target<lo||target>hi)return false;
 bool rev=target-lo>hi-target;ll gap=rev?hi-target:target-lo;
 if(gap<64){
  for(int S=1;S<=all;S++)for(int z=S;z;z&=z-1){
   int u=__builtin_ctz(z),sub=S^(1<<u);uint64_t bits=!sub;
   for(int w=sub;w;w&=w-1){int v=__builtin_ctz(w);ll k=rev?mx[S][u]-e[u][v]-mx[sub][v]:e[u][v]+mn[sub][v]-mn[S][u];if(k<=gap)bits|=slacks[sub][v]<<k;}
   slacks[S][u]=bits;
  }
  for(int u=0;u<m;u++){ll k=rev?mx[all][u]-target:target-mn[all][u];if(k>=0&&k<=gap&&(slacks[all][u]>>k&1))return true;}return false;
 }
 int ties=0,sets=0;
 for(int i=0;i<n;i++)for(int j=0;j<i;j++)for(int k=0;k<j;k++)for(int l=0;l<k;l++){
  ll a=raw[i][j]+raw[k][l],b=raw[i][k]+raw[j][l],c=raw[i][l]+raw[j][k];ties+=(a==b)+(a==c)+(b==c);sets++;}
 bool compact=ties*30>sets;
 ll shortkeys[512];int life[512]={},epoch=0;
 int a=(m-1)/2,b=m-1-a,total=0;
 for(int S=1;S<=all;S++){
  if(__builtin_popcount((unsigned)S)>b)continue;
  for(int z=S;z;z&=z-1){
   int u=__builtin_ctz(z),sub=S^(1<<u),beg=total;off[S][u]=beg;
   if(mn[S][u]==mx[S][u])mem[total++]=mn[S][u];
   else for(int w=sub;w;w&=w-1){int v=__builtin_ctz(w),s=off[sub][v],k=ct[sub][v];ll h=e[u][v];for(int j=0;j<k;j++)mem[total++]=mem[s+j]+h;}
   if(compact && total-beg>=6){
    ++epoch;int out=beg;
    for(int j=beg;j<total;j++){ll val=mem[j];uint64_t x=val;x^=x>>29;unsigned h=(x*0x9e3779b97f4a7c15ull)>>55;
     while(life[h]==epoch && shortkeys[h]!=val)h=(h+1)&511;
     if(life[h]!=epoch){life[h]=epoch;shortkeys[h]=val;mem[out++]=val;}}
    total=out;
   }
   ct[S][u]=total-beg;
  }
 }
 for(int S=1;S<all;S++)if(__builtin_popcount((unsigned)S)==a){
  for(int z=all^S;z;z&=z-1){
   int p=__builtin_ctz(z),T=all^S^(1<<p);if(a==b&&S>T)continue;
   ll l1=LLONG_MAX,l2=LLONG_MAX,h1=0,h2=0;
   for(int w=S;w;w&=w-1){int u=__builtin_ctz(w);l1=min(l1,mn[S][u]+e[u][p]);h1=max(h1,mx[S][u]+e[u][p]);}
   for(int w=T;w;w&=w-1){int u=__builtin_ctz(w);l2=min(l2,mn[T][u]+e[u][p]);h2=max(h2,mx[T][u]+e[u][p]);}
   if(target<l1+l2 || target>h1+h2)continue;
   if(match<false>(S,T,p,target))return true;
  }
 }
 return false;
}
int main(){int n;ll L;if(scanf("%d%lld",&n,&L)!=2)return 0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)scanf("%lld",&raw[i][j]);puts(solve(n,L)?"possible":"impossible");}
