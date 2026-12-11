#include <cstdio>
#include <cstdlib>
#include <bit>
#include <numeric>
#include <algorithm>
#include <vector>
#include <tuple>
#include <queue>
#include <unordered_map>
using namespace std;
using U=unsigned long long;using I=long long;
// A lattice is indexed by odd(g) * 2^(2*v2(g)+checkerboard).
U code(I x,I y){
 U a=llabs(x),b=llabs(y),g=gcd(a,b);if(!g)return 0;
 int t=countr_zero(g),s=(((a^b)>>t)&1)==0;
 return g<<(t+s);
}
bool divs(U a,U b){return !b || (a && b%a==0);}
using Card=tuple<I,U,U>;
I solve(vector<Card>&all,U t){
 if(!t)return 0;sort(all.begin(),all.end());U g=0,prev;
 do{prev=g;for(auto [p,a,b]:all)if(divs(g,a))g=gcd(g,b);}while(prev!=g);
 if(!divs(g,t))return -1;
 U unit=t;for(auto [p,a,b]:all)if(divs(g,a))unit=gcd(unit,a);
 vector<Card> c;for(auto [p,a,b]:all)if(divs(g,a)){
  a/=unit;b/=gcd(b,unit);bool use=true;
  for(auto [pp,aa,bb]:c)if(bb<=b && divs(bb,b)&&divs(a,aa)){use=false;break;}
  if(use)c.emplace_back(p,a,b);
 }
 t/=unit;
 I best=0;g=0;
 while(!divs(g,t)){for(auto [p,a,b]:c)if(divs(g,a)&&!divs(g,b)){g=gcd(g,b);best+=p;break;}}
 if(best==get<0>(c.front()))return best;
 // A small projection of the true lattice graph certifies lower bounds.
 int n=c.size();vector<unsigned>pr;
 auto take=[&](U x){if(!(x&1))pr.push_back(2),x>>=countr_zero(x);unsigned a=x;
  for(unsigned j=3;j*j<=a;j+=2)if(a%j==0){pr.push_back(j);do a/=j;while(a%j==0);}
  if(a>1)pr.push_back(a);};
 for(int h=0;h<min(n,32);h++)take(get<2>(c[h*n/min(n,32)]));
 sort(pr.begin(),pr.end());pr.erase(unique(pr.begin(),pr.end()),pr.end());
 vector<pair<int,U>> counts;
 for(unsigned p:pr){U prev=1,u=p;for(;;){int tot=0;bool matters=t%prev==0 && t%u!=0;
   for(auto [price,a,b]:c){tot+=b%u==0;if(!matters&&a&&a%prev==0&&a%u)matters=true;}
   if(!tot)break;if(matters)counts.emplace_back(tot,u);if(u>~U(0)/p)break;prev=u;u*=p;}}
 sort(counts.rbegin(),counts.rend());int h=min(12,int(counts.size())),full=(1<<h)-1,goal=0;
 for(int j=0;j<h;j++)if(t%counts[j].second==0)goal|=1<<j;
 vector<int>keep(n),where(n);vector<tuple<int,int,I>> kinds;vector<I>lb(1<<h);
 for(int i=0;i<n;i++){auto [p,a,b]=c[i];for(int j=0;j<h;j++){U u=counts[j].second;if(b%u==0)keep[i]|=1<<j;if(a%u==0)where[i]|=1<<j;}
  if(keep[i]!=full)kinds.emplace_back(keep[i],where[i],p);}
 sort(kinds.begin(),kinds.end());kinds.erase(unique(kinds.begin(),kinds.end(),[](auto a,auto b){return get<0>(a)==get<0>(b)&&get<1>(a)==get<1>(b);}),kinds.end());
 for(int s=1;s<=full;s++){if(!(s&~goal))continue;I z=best;for(auto [k,w,p]:kinds)if(!(s&~w)&&(s&k)!=s)z=min(z,p+lb[s&k]);lb[s]=z;}
 if(lb[full]>=best)return best;
 g=0;int cur=full;I price=0;
 while(!divs(g,t)&&price<best){I bz=1LL<<60;int j=-1;
  for(int i=0;i<n;i++){auto [p,a,b]=c[i];I z=p+lb[cur&keep[i]];if(z<bz&&divs(g,a)&&!divs(g,b))bz=z,j=i;}
  if(j<0)break;price+=get<0>(c[j]);g=gcd(g,get<2>(c[j]));cur&=keep[j];}
 if(divs(g,t))best=min(best,price);if(lb[full]>=best)return best;
 using S=tuple<I,I,U,int>;priority_queue<S,vector<S>,greater<S>> pq;unordered_map<U,I>dist;dist.reserve(1024);
 dist[0]=0;pq.emplace(lb[full],0,0,full);
 while(!pq.empty()){auto [priority,v,q,mask]=pq.top();pq.pop();if(priority>=best)break;
  if(dist[q]!=v)continue;
  for(int i=0;i<n;i++){auto [p,a,b]=c[i];I nd=v+p;if(nd>=best)break;
   int m=mask&keep[i];if(nd+lb[m]>=best||!divs(q,a))continue;
   U r=gcd(q,b);if(q==r)continue;if(divs(r,t)){best=nd;continue;}
   auto [it,ins]=dist.try_emplace(r,nd);if(!ins && nd>=it->second)continue;it->second=nd;pq.emplace(nd+lb[m],nd,r,m);
  }
 }return best;
}
int main(){int n;while(scanf("%d",&n)==1){I sr=0,sc=0;vector<Card> c;c.reserve(n);for(int i=0;i<n;i++){
 I r,s,a,b,p;scanf("%lld%lld%lld%lld%lld",&r,&s,&a,&b,&p);if(!i)sr=r,sc=s;
 c.emplace_back(p,code(r-sr,s-sc),code(a,b));
 }printf("%lld\n",solve(c,code(sr,sc)));}}
