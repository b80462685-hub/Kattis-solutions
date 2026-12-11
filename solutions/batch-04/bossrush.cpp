#include <bits/stdc++.h>
using namespace std;
using ll=long long;
constexpr int N=300016, CAP=1<<22;
alignas(64) char buf[CAP+32];vector<char> big;
const char *rd=buf;
int number(){
 while(*rd>0&&*rd<=32)++rd;
 if(*rd=='+')++rd;
 unsigned x=0;
#ifndef PLAIN_IO
 if constexpr(endian::native==endian::little){
  uint64_t v;memcpy(&v,rd,8);
  uint64_t t=~v&0x1010101010101010ull;
  int k=t?__builtin_ctzll(t)/8:8;
  if(k<8)v<<=(8-k)*8;
  v&=0x0f0f0f0f0f0f0f0full;
  v=(v*10+(v>>8))&0x00ff00ff00ff00ffull;
  v=(v*100+(v>>16))&0x0000ffff0000ffffull;
  x=(unsigned)(v*10000+(v>>32));rd+=k;
 }
#endif
 while(*rd>='0'&&*rd<='9')x=x*10+(*rd++-'0');
 return x;
}
int f[N],tmp[N],hist[3][1024],pos[N],sr[N],er[N],par[N],ng;
void order(int n,int d){
 if(is_sorted(f,f+n))return;
 if(is_sorted(f,f+n,greater<int>())){reverse(f,f+n);return;}
 if(n<1000){sort(f,f+n);return;}
 if(d<=65536){static int freq[65536];for(int i=0;i<n;++i)++freq[f[i]];int j=0;
  for(int x=0;x<d;++x){int k=freq[x];fill_n(f+j,k,x);j+=k;}return;
 }
 int passes=(bit_width((unsigned)d-1)+9)/10;
 for(int i=0;i<n;++i){unsigned x=f[i];++hist[0][x&1023];++hist[1][x>>10&1023];++hist[2][x>>20];}
 int *a=f,*b=tmp;
 for(int k=0;k<passes;++k){int z=0;for(int &x:hist[k]){int c=x;x=z;z+=c;}
  for(int i=0;i<n;++i)b[hist[k][(a[i]>>(10*k))&1023]++]=a[i];
  swap(a,b);
 }
 if(a!=f)memcpy(f,a,sizeof(int)*n);
}
int root(int a){while(par[a]>=0){int b=par[a];if(par[b]>=0)par[a]=par[b];a=b;}return a;}
void join(int a,int b){if(a==b)return;a=root(a);b=root(b);if(a==b)return;if(par[a]>par[b])swap(a,b);par[a]+=par[b];par[b]=a;--ng;}
ll solve(int n,int w,int d){
 int r=w%d;if(!r)return 1LL*(n-1)*w+*max_element(f,f+n);
 order(n,d);
 int cut=lower_bound(f,f+n,d-r)-f,wrap=n-cut;
 // A rotation-invariant multiset is a union of whole residue classes mod gcd(r,d).
 bool balanced=true;
 for(int i=0;i<wrap&&balanced;++i)balanced=f[i+cut]+r-d==f[i];
 for(int i=0;i<cut&&balanced;++i)balanced=f[i]+r==f[i+wrap];
 if(balanced){int g=gcd(r,d);return 1LL*(n-1)*w+*prev(lower_bound(f,f+n,g));}
 fill(f+n,f+n+8,d);
 int H=0,peak=0,m=0,b=0;
 // Only an arrival phase can end an interval on which all clock travel is forced.
 // Record all maximum cuts and the near-maximum cuts after the last maximum.
 auto observe=[&](int x,int startRank,int endRank,int level){
  if(level>H){H=level;peak=0;}
  if(level==H)m=peak++;
  else if(level!=H-1)return;
  pos[m]=x;sr[m]=startRank;er[m++]=endRank;
 };
 for(int side=0;side<2;++side){
  int from=side?0:cut,to=side?cut:n,off=side?r:r-d,delta=side?wrap:-cut;
  for(int j=from;j<to;++j){
   if(j>from&&f[j]==f[j-1])continue;
   int x=f[j]+off;if(!x)continue;
   while(f[b+3]<x)b+=4;
   b+=(f[b]<x)+(f[b+1]<x)+(f[b+2]<x);
   observe(x,b,j+delta,wrap+b-(j+delta));
  }
 }
 observe(d,n,n,wrap);
 ll base=1LL*(w/d)*n*d+1LL*(H-1)*d-w;
 if(m<2)return base+pos[peak-1];
 fill(par,par+m,-1);ng=m;
 // End-rank is a cyclic shift of start-rank. For a whole block of ranks
 // between consecutive cuts all mandatory jobs join the very same two islands.
 for(int side=0,A=0;side<2&&ng>1;++side){
  int j=side?cut:0,to=side?n:cut,offset=side?-cut:wrap,B=0;
  while(j<to&&ng>1){
   while(A<m&&sr[A]<=j)++A;
   while(B<m&&er[B]<=j+offset)++B;
   join(A==m?0:A,B==m?0:B);
   j=min(to,min(A<m?sr[A]:n,B<m?er[B]-offset:to));
  }
 }
 if(ng==1)return base+pos[peak-1];
 for(int j=peak;j<m;++j){join(j,j+1==m?0:j+1);if(ng==1)return base+pos[j];}
 for(int j=0;j<peak;++j){join(j,j+1==m?0:j+1);if(ng==1)return base+d+pos[j];}
 abort();
}
int main(){
 size_t nread=fread(buf,1,CAP,stdin);
 if(nread==CAP){big.assign(buf,buf+CAP);while((nread=fread(buf,1,CAP,stdin)))big.insert(big.end(),buf,buf+nread);big.resize(big.size()+32);rd=big.data();}
 int n=number(),w=number(),d=number();for(int i=0;i<n;++i)f[i]=number();
 printf("%lld\n",solve(n,w,d));
}
