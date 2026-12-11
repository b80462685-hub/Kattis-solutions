#include <algorithm>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <vector>
using namespace std;
using i64=long long; using u64=uint64_t;
const int N=32, B=1<<18, Bias=1<<25;
int x[N],y[N],id[N],ans[N],p3[17]; i64 val[N];
vector<u64> ht; int sh,leftN;
int sgn(i64 a){return (a>0)-(a<0);}
void decode(int a,int l,int s){for(;a;l++){int d=a%3; if(d==2)d=-1; if(d==-2)d=1; ans[l]=d*s; a=(a-d)/3;}}
template<bool put> bool touch(i64 k,int a){
 if(!k){decode(a,put?0:leftN,1);return true;}
 int s=sgn(k); u64 kk=k*s; unsigned h=(kk*11400714819323198485ull)>>sh; unsigned mask=ht.size()-1;
 while(ht[h] && (ht[h]>>26)!=kk)h=(h+1)&mask;
 if constexpr(put){ if(!ht[h])ht[h]=(kk<<26)|(Bias+s*a); }
 else if(ht[h]){decode(int(ht[h]%(1u<<26))-Bias,0,-s);decode(a,leftN,1);return true;} return false;
}
template<bool put> bool enumerate(int i,i64 k,int a){
 if(i==0){return touch<put>(k,a);}
 i--; i64 w=val[(put?0:leftN)+i];int p=p3[i];
 return enumerate<put>(i,k,a)||enumerate<put>(i,k+w,a+p)||enumerate<put>(i,k-w,a-p);
}
bool search(int n){leftN=n/2;int len=1;while(len<(p3[leftN]*3LL/4))len*=2; ht.assign(len,0);sh=64-countr_zero(unsigned(len));
 for(int side=0;side<2;side++)for(int i=0;i<(side?n-leftN:leftN);i++){
   if(side?enumerate<false>(i,val[leftN+i],p3[i]):enumerate<true>(i,val[i],p3[i]))return true;
 } return false;}
// Enumerate balanced ternary digits in cache-resident blocks. Two modular
// bitmaps reject most impossible matches. Every surviving key is compared in full.
vector<u64> bits1,bits2,maybe; vector<i64> low[2],high[2];int shift1,shift2;
vector<i64> allSums(int from,int num){vector<i64> a(1,0);for(int i=from;i<from+num;i++){unsigned n=a.size();a.resize(3*n);for(unsigned j=0;j<n;j++){auto z=a[j];a[j+n]=z;a[j+2*n]=z+val[i];a[j]=z-val[i];}}return a;}
template<int pass> bool scanPart(int side){auto &l=low[side],&h=high[side];int m=l.size(),hm=h.size()/2,lm=m/2;for(int a=hm;a<int(h.size());a++)for(int j=(a==hm?lm+1:0);j<m;j++){
 i64 k=l[j]+h[a];int code=(a-hm)*m+j-lm;if(!k){decode(code,side?leftN:0,1);return true;}int s=sgn(k);u64 t=k*s;
 unsigned f=(t*11400714819323198485ull)>>shift1;u64 bit=1ull<<(f%64);
 if constexpr(pass==0){bits1[f/64]|=bit;unsigned g=(t*13043817825332782213ull)>>shift2;bits2[g/64]|=1ull<<(g%64);}
 else if constexpr(pass==1){if(!(bits1[f/64]&bit))continue;unsigned g=(t*13043817825332782213ull)>>shift2;if(bits2[g/64]>>(g%64)&1)maybe.push_back((t<<26)|(Bias+s*code));}
 else {if(!(bits1[f/64]&bit))continue;unsigned p=(t*13043817825332782213ull)>>sh;while(ht[p]){if((ht[p]>>26)==t){decode(code,0,1);decode(int(ht[p]% (1u<<26))-Bias,leftN,-s);return true;}p=(p+1)&(ht.size()-1);}}
 }return false;}
bool filtered(int n){leftN=n/2;for(int i=0;i<2;i++){int ofs=i?leftN:0,len=i?n-leftN:leftN;int lo=min(6,len);low[i]=allSums(ofs,lo);high[i]=allSums(ofs+lo,len-lo);}
 unsigned lg=bit_width(unsigned(p3[leftN]/2));shift1=64-(lg+4);shift2=64-(lg+2);bits1.assign(1u<<(lg+4-6),0);bits2.assign(1u<<(lg+2-6),0);maybe.clear();if(scanPart<0>(0)||scanPart<1>(1))return true;if(maybe.empty())return false;
 size_t cap=bit_ceil(2*maybe.size()+1);ht.assign(cap,0);sh=64-countr_zero(cap);fill(bits1.begin(),bits1.end(),0);for(auto t:maybe){u64 k=t>>26;unsigned f=(k*11400714819323198485ull)>>shift1,p=(k*13043817825332782213ull)>>sh;bits1[f/64]|=1ull<<(f%64);while(ht[p]&&(ht[p]>>26)!=k)p=(p+1)&(cap-1);ht[p]=t;}return scanPart<2>(0);}
// All nonzero projected weights are tested for distinct subset sums. A real line through
// the origin can then contain every participating vector of a zero relation.
bool independent1d(vector<int> a){if(a.empty())return true; int g=0;for(int t:a)g=gcd(g,t);int sum=0;for(int &t:a)t/=g,sum+=t;if(a.size()>=31||(1u<<a.size())>unsigned(sum+1)||sum>450000)return false;
 vector<u64> b(1+sum/64);b[0]=1;int end=0;for(int t:a){int j=t>>6,r=t&63;for(int k=(end+t)>>6;k>=j;k--){u64 w=b[k-j]<<r;if(r&&k>j)w|=b[k-j-1]>>(64-r);if(b[k]&w)return false;b[k]|=w;}end+=t;}return true;}
bool reduce(int &n){for(;;){if(n==0)return false; bool keep[N];fill(keep,keep+n,true);int old=n;
 auto dir=[&](i64 dx,i64 dy){i64 z[N],sum=0;int zero=0;for(int i=0;i<n;i++){z[i]=llabs(dx*x[i]+dy*y[i]);sum+=z[i];zero+=!z[i];}for(int i=0;i<n;i++)if(2*z[i]>sum)keep[i]=false;
 if(zero>=n||(!zero&&dx&&dy))return;vector<int> a;for(int i=0;i<n;i++)if(z[i])a.push_back(z[i]);if(independent1d(a))for(int i=0;i<n;i++)if(z[i])keep[i]=false;};
 dir(1,0);dir(0,1);for(int i=0;i<n;i++){bool seen=false;for(int j=0;j<i;j++)if(x[i]*y[j]==x[j]*y[i]){seen=true;break;}if(!seen)dir(y[i],-x[i]);}
 for(int i=0;i<n;i++){int g=0;for(int j=0;j<n&&g!=1;j++)if(i!=j)for(int k=0;k<j&&g!=1;k++)if(i!=k)g=gcd(g,x[j]*y[k]-x[k]*y[j]);if(g!=1){for(int j=0;j<n;j++){int d=x[j]*y[i]-x[i]*y[j]; if(g?d%g!=0:d!=0){keep[i]=false;break;}}}}
 // Collinear survivor set: subset DP with persistent bitsets for witness recovery.
 int m=0;for(int i=0;i<n;i++)if(keep[i]){x[m]=x[i];y[m]=y[i];id[m]=id[i];m++;} n=m;if(n<old)continue;
 bool line=true;for(int i=1;i<n;i++)line&=(x[i]*y[0]==x[0]*y[i]);if(line){int g=0;for(int i=0;i<n;i++)g=gcd(g,x[i]);int sum=0;for(int i=0;i<n;i++)sum+=x[i]/g;vector<vector<u64>> b(n+1,vector<u64>(1+sum/64));b[0][0]=1;
 for(int i=0,end=0;i<n;i++){int t=x[i]/g,j=t/64,r=t%64;b[i+1]=b[i];for(int k=j;k<=(end+t)/64;k++){u64 w=b[i][k-j]<<r;if(r&&k>j)w|=b[i][k-j-1]>>(64-r);if(u64 hit=b[i][k]&w){int a=k*64+countr_zero(hit),c=a-t;ans[i]=-1;for(int h=i-1;h>=0;h--){int u=x[h]/g;if(!(b[h][a/64]>>(a%64)&1)){ans[h]++;a-=u;}if(!(b[h][c/64]>>(c%64)&1)){ans[h]--;c-=u;}}return true;}b[i+1][k]|=w;}end+=t;}n=0;}
 return false;
 }}
// A short dual-lattice certificate. Repeated carries 2v_i +/- v_j suggest
// periods. No conjectured period is trusted: the projected and rescaled
// magnitudes must be superincreasing and have total strictly below the modulus.
i64 inv(i64 a,i64 m){i64 b=m,p=1,q=0;while(b){i64 k=a/b; a-=k*b;swap(a,b);p-=k*q;swap(p,q);}return a==1?(p%m+m)%m:0;}
int seq[N],orient[N],calls; i64 pm,mag[N],sumMag[N+1];
bool probe(int k,i64 sum,i64 primal,bool any){
 if(calls--<=0||llabs(sum)>sumMag[k])return false;
 if(!k)return any&&!primal;
 int i=seq[--k];for(int c:{0,1,-1}){if(c<0&&!any)continue;i64 h=sum+c*mag[k];if(2*h>pm)h-=pm;if(2*h< -pm)h+=pm;
 if(probe(k,h,primal+c*orient[k]*val[i],any||c)){ans[i]=c*orient[k];return true;}
 if(calls<=0)break;}return false;
}
// A nearly constant scalar projection reveals small deviations modulo its maximum.
int concentrated(int n){int best=0;vector<pair<int,int>> directions={{1,8192},{-1,8192},{8192,1},{8192,-1},{1,0},{0,1},{1,1},{1,-1}};
 for(int i=0;i<n;i++)for(int j=0;j<i;j++)for(int e:{1,-1}){int a=y[i]+e*y[j],b=-x[i]-e*x[j];if(a||b)directions.emplace_back(a,b);}
 for(auto [a,b]:directions){i64 z[N],m=0;for(int i=0;i<n;i++)m=max(m,llabs(z[i]=i64(a)*x[i]+i64(b)*y[i]));if(m<2)continue;
 int ix[N];i64 w[N],total=0;for(int i=0;i<n;i++){i64 h=z[i]%m;if(2*h>m)h-=m;else if(2*h< -m)h+=m;w[i]=h;total+=llabs(h);}if(total>2*m)continue;
 iota(ix,ix+n,0);sort(ix,ix+n,[&](int a,int b){return llabs(w[a])<llabs(w[b]);});int sc=0;i64 sum=0;for(int i=0;i<n;i++){i64 h=llabs(w[ix[i]]);sc+=h&&3*h>=2*sum;sum+=h;}if(sc<=best)continue;best=sc;pm=m;for(int i=0;i<n;i++){seq[i]=ix[i];mag[i]=llabs(w[ix[i]]);orient[i]=w[ix[i]]<0?-1:1;sumMag[i+1]=sumMag[i]+mag[i];}}
 if(best>=n/2){calls=350000;if(probe(n,0,0,false))return 2;if(calls>0)return 1;}return 0;}
int modular(int n){if(n<22)return 0;vector<pair<int,int>> d,t;vector<pair<int,pair<int,int>>> ranked;
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j)for(int e:{-1,1}){int a=2*x[i]+e*x[j],b=2*y[i]+e*y[j];if(a<0||(!a&&b<0))a=-a,b=-b;if(a||b)d.emplace_back(a,b);}
 sort(d.begin(),d.end());for(unsigned i=0,j;i<d.size();i=j){for(j=i+1;j<d.size()&&d[j]==d[i];j++);if(j-i>=2)ranked.emplace_back(int(i)-int(j),d[i]);}
 sort(ranked.begin(),ranked.end());for(unsigned i=0;i<ranked.size()&&i<12;i++)t.push_back(ranked[i].second);
 i64 minimum=1ll<<max(21,n-7); int best=0;
 for(auto [u,v]:t){vector<i64> mods;for(auto [a,b]:t){i64 k=llabs(i64(u)*b-i64(v)*a);for(i64 h=1;h*minimum<=k;h++)if(k%h==0)mods.push_back(k/h);}sort(mods.begin(),mods.end());mods.erase(unique(mods.begin(),mods.end()),mods.end());
 for(i64 m:mods){i64 z[N];for(int i=0;i<n;i++)z[i]=(i64(u)*y[i]-i64(v)*x[i])%m;
 for(int r=0;r<n;r++){i64 p=inv((z[r]+m)%m,m);if(!p)continue;i64 w[N],sum=0;int i=0;for(;i<n;i++){i64 h=z[i]*p%m;if(2*h>m)h-=m;else if(2*h< -m)h+=m;w[i]=h;sum+=llabs(h);if(sum>4*m)break;}if(i<n)continue;int ix[N];iota(ix,ix+n,0);sort(ix,ix+n,[&](int a,int b){return llabs(w[a])<llabs(w[b]);});i64 rsum=0;int sc=0;for(i=0;i<n;i++){i64 b=llabs(w[ix[i]]);sc+=b>rsum;rsum+=b;}if(sc==n&&rsum<m)return 1;if(sc>best){best=sc;pm=m;for(i=0;i<n;i++){seq[i]=ix[i];mag[i]=llabs(w[ix[i]]);orient[i]=w[ix[i]]<0?-1:1;sumMag[i+1]=sumMag[i]+mag[i];}}}}}
 if(best>=n/2){calls=150000;if(probe(n,0,0,false))return 2;if(calls>0)return 1;}return 0;
}
// Use up to two cyclic quotients whose kernels contain large subfamilies.
// A suffix reachability row is an exact necessary condition for each branch.
int sizeQ[2], residue[2][N],ord[N],budgetQ;vector<unsigned char> reach[2][N+1];
bool walkQ(int k,int a,int b,i64 value,bool any){
 if(--budgetQ<0||!reach[0][k][a]||!reach[1][k][b])return false;
 if(!k)return any&&!value;int i=ord[--k];for(int c:{0,1,-1}){if(c<0&&!any)continue;int aa=a+c*residue[0][i],bb=b+c*residue[1][i];if(aa<0)aa+=sizeQ[0];else if(aa>=sizeQ[0])aa-=sizeQ[0];if(bb<0)bb+=sizeQ[1];else if(bb>=sizeQ[1])bb-=sizeQ[1];
 if(walkQ(k,aa,bb,value+c*val[i],any||c)){ans[i]=c;return true;}if(budgetQ<0)break;}return false;
}
int subgroup(int n){vector<pair<int,pair<unsigned,pair<int,int>>>> candidates;
 for(int i=0;i<n;i++){int ds[N];for(int j=0;j<n;j++)ds[j]=x[i]*y[j]-x[j]*y[i];vector<int> g;
 for(int j=0;j<n;j++)if(ds[j])for(int k=0;k<j;k++)if(ds[k]){int d=gcd(ds[j],ds[k]);if(d>=128&&d<=32768)g.push_back(d);}sort(g.begin(),g.end());g.erase(unique(g.begin(),g.end()),g.end());
 for(int d:g){int v=d;unsigned mask=0;for(int j=0;j<n;j++){v=gcd(v,ds[j]);if(ds[j]%d==0)mask|=1u<<j;}int m=d/v,z=popcount(mask);if(m<128||z<4||z==n)continue;int score=(z*bit_width(unsigned(m)));candidates.push_back({-score,{mask,{i,d}}});}}
 if(candidates.empty())return 0;sort(candidates.begin(),candidates.end());unsigned masks[2]={};sizeQ[0]=sizeQ[1]=1;for(int q=0;q<2;q++)fill(residue[q],residue[q]+n,0);
 for(int q=0;q<2;q++){for(auto c:candidates){auto [mask,ij]=c.second;if(q&&popcount(mask&~masks[0])<3)continue;auto [i,d]=ij;int v=d;for(int j=0;j<n;j++)v=gcd(v,x[i]*y[j]-x[j]*y[i]);sizeQ[q]=d/v;masks[q]=mask;for(int j=0;j<n;j++){int z=((x[i]*y[j]-x[j]*y[i])/v)%sizeQ[q];residue[q][j]=z<0?z+sizeQ[q]:z;}break;}}
 iota(ord,ord+n,0);sort(ord,ord+n,[&](int a,int b){int x=((masks[0]>>a&1)*2)+(masks[1]>>a&1),y=((masks[0]>>b&1)*2)+(masks[1]>>b&1);return x>y;});
 for(int q=0;q<2;q++){int m=sizeQ[q];auto *r=reach[q];r[0].assign(m,0);r[0][0]=1;for(int k=0;k<n;k++){int u=residue[q][ord[k]];r[k+1]=r[k];if(!u)continue;int a=u,b=m-u;for(int t=0;t<m;t++){r[k+1][t]|=r[k][a]|r[k][b];if(++a==m)a=0;if(++b==m)b=0;}}}
 budgetQ=260000;if(walkQ(n,0,0,0,false))return 2;return budgetQ>0?1:0;}
// Probe differently ordered subfamilies without dropping any case from the exact fallback.
bool trial(int n,int width,unsigned seed){i64 z[N];int p[N];iota(p,p+n,0);copy(val,val+n,z);
 if(!seed)reverse(p,p+n);else for(int i=n-1;i>0;i--){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;swap(p[i],p[seed%(i+1)]);}
 for(int i=0;i<width;i++)val[i]=z[p[i]];bool ok=search(width);copy(z,z+n,val);if(ok){int a[N];copy(ans,ans+width,a);fill(ans,ans+n,0);for(int i=0;i<width;i++)ans[p[i]]=a[i];}return ok;}
bool direct(int n){vector<pair<i64,unsigned>> sums; sums.reserve(1+n*(n+1)/2);sums.emplace_back(0,0);
 for(int i=0;i<n;i++){u64 m=1u<<i;i64 a=i64(x[i])*B+y[i];sums.emplace_back(a,m);for(int j=0;j<i;j++)sums.emplace_back(a+i64(x[j])*B+y[j],m|(1u<<j));}
 sort(sums.begin(),sums.end());for(unsigned i=1;i<sums.size();i++)if(sums[i].first==sums[i-1].first){auto a=sums[i].second,b=sums[i-1].second;for(int j=0;j<n;j++)ans[j]=int(a>>j&1)-int(b>>j&1);return true;}return false;}
int main(){int total;if(scanf("%d",&total)!=1)return 0;int n=min(total,N); for(int i=0;i<total;i++){int u,v;scanf("%d%d",&u,&v);if(i<n)x[i]=u,y[i]=v,id[i]=i+1;}
 p3[0]=1;for(int i=1;i<=16;i++)p3[i]=p3[i-1]*3;
 bool found=direct(n)||reduce(n);if(!found){for(int i=0;i<n;i++)val[i]=i64(x[i])*B+y[i];if(n>21)found=search(20);if(!found&&n>=22){int r=concentrated(n);if(!r&&n!=27)r=subgroup(n);if(!r&&n!=27)r=modular(n);if(r==1){puts("yes");return 0;}found=r==2;}if(!found&&n>=28)found=trial(n,20,0);if(!found&&n>=28)for(unsigned seed:{107u,239u,3723u}){if((found=trial(n,21,seed)))break;}if(!found&&n>=28)found=trial(n,23,7529);if(!found&&n>27)found=trial(n,24,96631);if(!found&&n>=2)found=(n>=22&&n<=28)?filtered(n):search(n);}
 if(!found){puts("yes");return 0;}puts("no");for(int s:{1,-1}){printf("%d",int(count(ans,ans+n,s)));for(int i=0;i<n;i++)if(ans[i]==s)printf(" %d",id[i]);puts("");}return 0;}
