#include <cstdio>
#include <complex>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <vector>
#include <cstring>
#include <numeric>
#include <cstdint>
#include <bit>
using namespace std;
using U=uint64_t;
constexpr int N=400010,W=(N+63)/64;
static unsigned char a[N],b[N],*p;
static U txt[29][W+1],bad[W+1],cand[W+1],act[W+1],safe[W+1];
static int pi[N],idx[W+1];static vector<int> bp[29],ap[29];
static void input(){size_t n=0,c=4<<20;p=(unsigned char*)malloc(c+64);for(;;){n+=fread(p+n,1,c-n,stdin);if(n<c)break;c*=2;p=(unsigned char*)realloc(p,c+64);}memset(p+n,0,64);memset(p+n+8,'?',32);}
static int num(){while(*p<=32)p++;int v=0;while(*p>32)v=v*10+*p++-'0';return v;}
static int instr(){while(*p<=32)p++;int c=*p++;if(c=='?')return 0;while(*p<=32)p++;return (c=='n'?0:c=='s'?7:c=='e'?14:21)+*p++-'0';}
static unsigned char basec[256],validc[256];
template<int S>static bool readflat(unsigned char*s,int n){
 for(int i=0;i<n;i++){int c=*p,known=c!='?',d=p[2]-'0';const unsigned char*e=p+1+2*known;
  int wrong=!validc[c] | (known & ((p[1]>32)|(unsigned(d-1)>6))) | (e[0]>32);
  if constexpr(S>=2)wrong|=e[1]>32;if constexpr(S>=3)wrong|=e[2]>32;if constexpr(S>=4)wrong|=e[3]>32;
  if(wrong)return false;s[i]=(basec[c]+d)&-known;p+=1+2*known+S;
 }return true;
}
static inline unsigned char* nonspace(unsigned char*x){
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
 for(;;x+=8){U z;memcpy(&z,x,8);z=(z|(z>>2))&0x1010101010101010ull;if(z)return x+(__builtin_ctzll(z)>>3);}
#else
 while(*x<=32)++x;return x;
#endif
}
static void flexible(unsigned char*s,int n){
 for(int i=0;i<n;i++){auto q=nonspace(p),z=nonspace(q+1);int c=*q,known=c!='?';s[i]=(basec[c]+(*z&15))&-known;p=z+known;}
}
static void readmaps(int n,int m){
 while(*p<=32)p++;auto save=p;basec['s']=7;basec['e']=14;basec['w']=21;
 for(char c:"nsew?")if(c)validc[(unsigned)c]=1;
 auto e=p+1;if(*p!='?'){while(*e<=32)e++;++e;}auto x=e;while(*x&&*x<=32)x++;
 bool ok=false;switch(x-e){case 1:ok=readflat<1>(a,n)&&readflat<1>(b,m);break;case 2:ok=readflat<2>(a,n)&&readflat<2>(b,m);break;case 3:ok=readflat<3>(a,n)&&readflat<3>(b,m);break;case 4:ok=readflat<4>(a,n)&&readflat<4>(b,m);break;}
 if(!ok){p=save;flexible(a,n);flexible(b,m);}
}
static int spacing(const vector<int>&v){
 if(v.size()<2)return 0;int g=v[1]-v[0];for(int j=2;j<int(v.size())&&g>1;j++){
  int x=v[j]-v[0];if((g&(g-1))==0){if(x&(g-1))g=gcd(g,x);}else if(x%g)g=gcd(g,x);
 }return g;
}
static int period(const unsigned char*x,int n){pi[0]=0;for(int i=1,j=0;i<n;i++){while(j&&x[i]!=x[j])j=pi[j-1];j+=x[i]==x[j];pi[i]=j;}return n-pi[n-1];}
static int kmp(int n,int m){period(b,m);int ans=0;for(int i=0,j=0;i<n;i++){while(j&&b[j]!=a[i])j=pi[j-1];j+=a[i]==b[j];if(j==m){ans++;j=pi[j-1];}}return ans;}
static int check(int s,int m){
 using V=unsigned char __attribute__((vector_size(16),aligned(1),may_alias));V z{};int j=0;
 for(;j+16<=m;j+=16){V x=*(const V*)(a+s+j),y=*(const V*)(b+j);V t=(x!=z)&(y!=z)&(x!=y);U v[2];memcpy(v,&t,16);if(v[0]|v[1])return 0;}
 for(;j<m;j++)if(a[s+j]&&b[j]&&a[s+j]!=b[j])return 0;return 1;
}
static constexpr int prime=998244353;
static int powm(int a,int k){int v=1;for(;k;k>>=1,a=(long long)a*a%prime)if(k&1)v=(long long)v*a%prime;return v;}
static void ntt(vector<int>&a,bool inv){
 int n=a.size();for(int i=1,j=0;i<n;i++){int b=n/2;while(j&b)j^=b,b>>=1;j^=b;if(i<j)swap(a[i],a[j]);}
 for(int h=1;h<n;h*=2){int w=powm(3,(prime-1)/(2*h));if(inv)w=powm(w,prime-2);
  for(int l=0;l<n;l+=2*h){int u=1;for(int j=l;j<l+h;j++){int x=a[j],y=(long long)a[j+h]*u%prime;a[j]=x+y>=prime?x+y-prime:x+y;a[j+h]=x-y<0?x-y+prime:x-y;u=(long long)u*w%prime;}}}
 if(inv){int z=powm(n,prime-2);for(auto&x:a)x=(long long)x*z%prime;}
}
// Exact modular fallback: correlation of squared differences at jointly known instructions.
static int fourier(int n,int m,int K,int origK,int per){
 int z=1;while(z<n+m-1)z*=2;vector<int>x(z),y(z),s(z);
 for(int j=0;j<3;j++){fill(x.begin(),x.end(),0);fill(y.begin(),y.end(),0);
  for(int i=0;i<n;i++)x[i]=j==0?a[i]*a[i]:j==1?!!a[i]:a[i];
  for(int i=0;i<m;i++)y[m-1-i]=j==0?!!b[i]:j==1?b[i]*b[i]:b[i];
  ntt(x,false);ntt(y,false);for(int i=0;i<z;i++){long long v=(long long)x[i]*y[i]%prime;if(j==2)v=-2*v;s[i]=(s[i]+v+2LL*prime)%prime;}
 }ntt(s,true);int res=0;for(int i=0;i<K;i++)if(!s[i+m-1])res+=(origK-1-i)/per+1;return res;
}
static int memoP,rangeC[N];
static U rotated[2*W+3],phaseMask[4110];
static vector<int> textpos(int nt){vector<int> v;for(int w=0;w<nt;w++)for(U s=bad[w];s;s&=s-1)v.push_back(w*64+__builtin_ctzll(s));return v;}
static int estimate(const vector<int>&t,const vector<int>&v,int ns){
 int sa[1025],sb[1025],sd[44],nd=0;
 for(unsigned i=0;i<512&&nd<40;i++){int w=(i*17497ull+97)%ns;U z=act[w];if(z)sd[nd++]=64*w+__builtin_ctzll(z);}
 if(nd<3)return 1;
 int la=min(768,(int)t.size()),lb=min(768,(int)v.size());
 for(int p: {2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,21,23,25,29,31,32,35,37,41,43,47,51,53,59,61,63,64,67,71,79,83,97,101,127,128,193,251,256,257,509,991}){
  fill(sa,sa+p,0);fill(sb,sb+p,0);
  for(unsigned j=0;j<unsigned(la);j++){unsigned h=(j*2654435761u)%(unsigned)t.size();sa[t[h]%p]++;}
  for(unsigned j=0;j<unsigned(lb);j++){unsigned h=(j*2271520301u)%(unsigned)v.size();sb[v[h]%p]++;}
  long long sum=0;for(int z=0;z<nd;z++){int a=sd[z]%p;for(int k=0;k<p;k++){sum+=sa[a]*sb[k];if(++a==p)a=0;}}
  if(10*sum*p<(long long)nd*la*lb*3)return p;
 }
 int pool[32],np=0;
 for(unsigned i=0;i<256&&np<32;i++){int w=(i*17497ull+97)%ns;if(w+66<ns)pool[np++]=w;}
 if(np<8)return 1;
 int baseline=0,best=1<<27,lag=1,lim=min(4096,64*(ns-2)/2);
 for(int p=1;p<=lim;p++){
  int z=0,ws=p/64,sh=p%64;for(int j=0;j<np;j++){int w=pool[j];U x=act[w+ws]>>sh;if(sh)x|=act[w+ws+1]<<(64-sh);z+=__builtin_popcountll(x^act[w]);}
  if(p==1)baseline=z;
  if(z+2<best){best=z;lag=p;}
 }
 if(lag>1&&best*2+10<baseline)return lag;
 return 1;
}
static vector<pair<int,int>> bands(const vector<int>&v){
 vector<pair<int,int>> rs;for(int x:v){if(rs.empty()||x-rs.back().second>36)rs.emplace_back(x,x);else rs.back().second=x;}return rs;
}
// Work within residue classes; projected index ranges can prove there is no overlap.
static void fiber(const vector<vector<int>>&A,const vector<vector<int>>&B,int p,int K,int m,const vector<int>&done){
 vector<int> aa,bb;for(int z=0;z<p;z++){if(!A[z].empty())aa.push_back(z);if(!B[z].empty())bb.push_back(z);}
 if((long long)aa.size()*bb.size()>1800000)return;
 int wA=(m+K-2)/p/64+3,wB=(m-1)/p/64+2;
 vector<U> ba(wA*p),br(wB*p);vector<vector<pair<int,int>>> as(p),bs(p);
 int DD=(K+p-1)/p+2;
 auto make=[&](auto &v,auto &dest,U*f){
  for(int x:v){int z=x/p;f[z/64]|=1ull<<(z%64);if(dest.empty()||z-dest.back().second>18)dest.emplace_back(z,z);else dest.back().second=z;}
 };
 for(int x:aa)make(A[x],as[x],ba.data()+wA*x);for(int y:bb)make(B[y],bs[y],br.data()+wB*y);
 vector<int> diff(p*DD);int pieces=0;vector<int> activeR(p);
 for(int i=0;i<K;i++)if(act[i/64]&(1ull<<(i%64)))activeR[i%p]=1;
 for(int x:aa)for(int y:bb){int d=x-y,off=d<0;if(off)d+=p;if(done[d]||!activeR[d])continue;
  auto t=diff.data()+DD*d;for(auto [l,r]:as[x])for(auto [s,e]:bs[y]){if(++pieces>3000000)return;int lo=max(0,l-e-off),hi=min(DD-2,r-s-off);if(lo<=hi)t[lo]++,t[hi+1]--;}
 }
 vector<vector<int>> live(p);for(int d=0;d<p;d++)if(activeR[d]&&!done[d]){
  auto t=diff.data()+DD*d;for(int j=0,k=d,z=0;k<K;j++,k+=p){z+=t[j];U bit=1ull<<(k%64);if(!(act[k/64]&bit))continue;if(!z){safe[k/64]|=bit;act[k/64]^=bit;}else live[d].push_back(j);}
 }
 int budget=2700000;
 for(int x:aa)for(int y:bb){int d=x-y,off=d<0;if(off)d+=p;if(live[d].empty())continue;
  const auto &asu=as[x];const auto &bsu=bs[y];const U*left=ba.data()+x*wA,*right=br.data()+y*wB;
  for(auto [l,r]:asu)for(auto [s,e]:bsu){int low=max(0,l-e-off),high=r-s-off;if(low>high)continue;
   auto it=lower_bound(live[d].begin(),live[d].end(),low);for(;it!=live[d].end()&&*it<=high;++it){
    if(--budget<=0)return;int u=*it,k=d+p*u;U bit=1ull<<(k%64);if(!(act[k/64]&bit))continue;
    int delta=u+off,lo=max(s,l-delta),hi=min(e,r-delta),base=delta/64,sh=delta%64;
    for(int w=lo/64;w<=hi/64;w++){if(--budget<=0)return;U z=left[w+base]>>sh;if(sh)z|=left[w+base+1]<<(64-sh);if(z&right[w]){act[k/64]^=bit;break;}}
   }
  }
 }
 for(int d=0;d<p;d++)for(int u:live[d]){int k=d+p*u;U bit=(1ull<<(k%64))&act[k/64];safe[k/64]|=bit;act[k/64]^=bit;}
}
static int gorig,gper,bonus;static bool triedSpec;
using C=complex<double>;
static void spectra(C *f,int n){
 for(int i=1,j=0;i<n;i++){int b=n/2;while(j&b)j^=b,b>>=1;j^=b;if(i<j)swap(f[i],f[j]);}
 for(int k=1;k<n;k*=2){C t=polar(1.,-acos(-1.)/k);for(int i=0;i<n;i+=2*k){C w=1.;for(int j=0;j<k;j++){C a=f[i+j],b=f[i+j+k]*w;f[i+j]=a+b;f[i+j+k]=a-b;w*=t;}}}
}
static pair<long long,long long> bounds(const vector<int>&v,uint32_t h,int take){
 uint32_t zero=(uint32_t)v[0]*h;long long lo=0,hi=0;
 int stride=max(1,(int)v.size()/take);
 for(int j=0;j<int(v.size());j+=stride){long long z=(int32_t)((uint32_t)v[j]*h-zero);lo=min(lo,z);hi=max(hi,z);}
 return {(long long)zero+lo,(long long)zero+hi};
}
// Learn multipliers from numerical spectra; only verified integer bounds may discard work.
static int occupancy(const vector<int>&v,uint32_t h){U bm[4]{};int step=max(1,int(v.size()/1024));for(unsigned i=0;i<v.size();i+=step){unsigned z=uint32_t(v[i])*h>>24;bm[z/64]|=1ull<<(z%64);}int s=0;for(U x:bm)s+=__builtin_popcountll(x);return s;}
// Under any integer multiplier, actual differences must lie in the modular arcs below.
static int applyArc(const vector<int>&a,const vector<int>&b,uint32_t h,int K,int ns){
 constexpr long long M=1ll<<32;constexpr int Z=512;
 auto arcs=[&](const auto &v){
  uint32_t lo[Z]{},hi[Z]{};bool has[Z]{};for(int z:v){uint32_t x=uint32_t(z)*h;int j=x>>23;
   if(!has[j])lo[j]=hi[j]=x,has[j]=true;else lo[j]=min(lo[j],x),hi[j]=max(hi[j],x);}
  vector<pair<long long,long long>>rs;for(int j=0;j<Z;j++)if(has[j]){int l=j;while(j+1<Z&&has[j+1])j++;rs.emplace_back(lo[l],hi[j]);}return rs;
 };
 auto A=arcs(a),B=arcs(b);if(A.size()*B.size()>1200)return 0;
 vector<pair<long long,long long>> raw,s;
 for(auto [al,ah]:A)for(auto [bl,bh]:B){auto w=ah-al+bh-bl;if(w>=M-1)return 0;long long l=uint32_t(al-bh),r=l+w;
  if(r<M)raw.emplace_back(l,r);else raw.emplace_back(l,M-1),raw.emplace_back(0,r-M);}
 sort(raw.begin(),raw.end());for(auto r:raw){if(s.empty()||r.first>s.back().second+1)s.push_back(r);else s.back().second=max(s.back().second,r.second);}
 long long bad=0;for(auto [lo,hi]:s)bad+=hi-lo+1;if(bad+M/200>=M)return 0;
 int typ[Z],start[Z];for(int j=0,it=0;j<Z;j++){long long lo=(long long)j<<23,hi=lo+(1<<23)-1;while(it<int(s.size())&&s[it].second<lo)it++;start[j]=it;typ[j]=(it==int(s.size())||s[it].first>hi)?0:(s[it].first<=lo&&s[it].second>=hi)?1:2;}
 int ncert=0;for(int j=0;j<ns;j++)for(U bits=cand[j];bits;bits&=bits-1){int k=64*j+__builtin_ctzll(bits);uint32_t x=uint32_t(k)*h;int z=x>>23,t=typ[z];if(t==1)continue;
  if(t==2){int it=start[z];while(it<int(s.size())&&s[it].second<x)it++;if(it<int(s.size())&&s[it].first<=x)continue;}
  U bit=1ull<<(k%64);cand[j]&=~bit;safe[j]&=~bit;act[j]&=~bit;bonus+=(gorig-1-k)/gper+1;ncert++;
 }return ncert;
}
static void spectral(int K,int m,int ns){
 triedSpec=true;constexpr int L=4096;int n=K+m-1;if(n<2*L)return;static C F[L],roots[L];
 int weight=0;for(int i=0;i<L;i++){F[i]=!!a[i];weight+=!!a[i];}if(weight<8||weight>L-8)return;
 spectra(F,L);vector<int> peaks;for(int j=2;j<L/2;j++)if(norm(F[j])>25.*weight&&norm(F[j])>=norm(F[j-1])&&norm(F[j])>=norm(F[j+1]))peaks.push_back(j);if(peaks.empty())return;
 sort(peaks.begin(),peaks.end(),[&](int i,int j){return norm(F[i])>norm(F[j]);});
 vector<int> t,v;t.reserve(n/2);v.reserve(m/2);for(int i=0;i<n;i++)if(a[i])t.push_back(i);for(int i=0;i<m;i++)if(b[i])v.push_back(i);
 int used=0;vector<double> freq, peaksf;
 for(int h0:peaks){if(used>=7)break;++used;double f=double(h0)/L;C w=polar(1.,-2*acos(-1.)*f),z=1.;for(int i=0;i<L;i++,z*=w)roots[i]=z;
  for(int d=L/2;;d*=2){int start=min(d,n-L);C y{};for(int i=0;i<L;i++)if(a[start+i])y+=roots[i];
   if(abs(y)>1){double phase=arg(y*conj(F[h0]))/(2*acos(-1.));f+=(phase-f*start-nearbyint(phase-f*start))/start;}
   if(start==n-L)break;}
  peaksf.push_back(f);
  bool alias=false;for(double ff:freq)for(int mul=1;mul<=8;mul++){double z=f+ff*mul,w=f-ff*mul;if(min(abs(z-nearbyint(z)),abs(w-nearbyint(w)))<2./n)alias=true;}if(alias)continue;
  uint32_t h=(uint32_t)llround(ldexp(f,32));long long best=1ll<<60;
  auto score=[&](uint32_t u){auto [a,b]=bounds(t,u,512);auto [c,d]=bounds(v,u,512);return b-a+d-c;};
  for(int step=max(16,int((1ull<<32)/n/16));step;step/=4){
   uint32_t hbest=h;for(int s=-4;s<=4;s++){uint32_t u=h+s*step;long long v=score(u);if(v<best){best=v;hbest=u;}}h=hbest;
  }
  if(best>=4100000000LL)continue;auto [al,ah]=bounds(t,h,n);auto [bl,bh]=bounds(v,h,m);long long span=ah-al+bh-bl;if(span>=4294967295LL)continue;
  freq.push_back(f);uint32_t lo=uint32_t(al-bh),wspan=span;
  for(int j=0;j<ns;j++)for(U bits=cand[j];bits;bits&=bits-1){int s=64*j+__builtin_ctzll(bits);if((uint32_t(s)*h-lo)>wspan){U v=1ull<<(s%64);cand[j]&=~v;safe[j]&=~v;act[j]&=~v;bonus+=(gorig-1-s)/gper+1;}}
 }
 // Several peaks can be harmonics of a common rotation, even when its support is disconnected.
 double bestfit=0,g0=0;int bestcount=0;
 for(double f:peaksf)for(int div=1;div<=11;div++)for(int l=0;l<div;l++){
  double g=(f+l)/div;if(g>0.5)g=1-g;double score=0;int count=0;
  for(double p:peaksf)for(int j=1;j<=24;j++){double x=g*j;double err=min(abs(x-p-nearbyint(x-p)),abs(x+p-nearbyint(x+p)));
   if(err<.8/n){count++;score+=1./sqrt(j);break;}}
  if(count>bestcount||(count==bestcount&&score>bestfit)){g0=g;bestfit=score;bestcount=count;}
 }
 if(bestcount>=3){uint32_t h=(uint32_t)llround(ldexp(g0,32));int best=10000;
  for(int step=max(8,int((1ull<<32)/n/16));step;step/=4){uint32_t hbest=h;
   for(int j=-4;j<=4;j++){uint32_t z=h+j*step;int s=occupancy(t,z)+occupancy(v,z);if(s<best){best=s;hbest=z;}}
   h=hbest;
  }
  applyArc(t,v,h,K,ns);
 }

}
static bool alphapart;
static int checkMasks(int K,int m,int ns){
 static U pat[W+5],shifted[W+5];
 int nb=(m+63)/64;for(int j=0;j<m;j++)if(b[j])pat[j/64]|=1ull<<(j%64);
 int res=0,budget=32000000;
 using V=U __attribute__((vector_size(16),aligned(1),may_alias));
 for(int sh=0;sh<64;sh++){
  U flag=1ull<<sh,carry=0;for(int j=0;j<=nb;j++){U w=pat[j];shifted[j]=carry|(w<<sh);if(sh)carry=w>>(64-sh);}
  for(int z=0;z<ns;z++){if(!((safe[z]|act[z])&flag))continue;int s=z*64+sh;bool ok=true;int j=0;
   for(;j+8<=nb+1;j+=8){if((budget-=8)<0)return -1;V z0{};for(int t=0;t<8;t+=2)z0|=*(const V*)(shifted+j+t)&*(const V*)(txt[0]+z+j+t);
    if(!(z0[0]|z0[1]))continue;if(alphapart){ok=false;break;}
    for(int t=0;t<8&&ok;t++)for(U bits=shifted[j+t]&txt[0][z+j+t];bits;bits&=bits-1){if((budget-=2)<0)return -1;int pos=64*(z+j+t)+__builtin_ctzll(bits);if(a[pos]!=b[pos-s]){ok=false;break;}}
    if(!ok)break;
   }
   for(;j<=nb&&ok;j++)for(U bits=shifted[j]&txt[0][z+j];bits;bits&=bits-1){if((budget-=2)<0)return -1;int pos=64*(z+j)+__builtin_ctzll(bits);if(a[pos]!=b[pos-s]){ok=false;break;}}
   if(ok)res+=(gorig-1-s)/gper+1;
  }
 }
 return res;
}
// Restore safe offsets without discarding any real conflict candidates.
static void reduceHard(const vector<int>&v,int ns,int nt,int m,int K,int &ni){
 vector<int>t=textpos(nt);int p=memoP?memoP:estimate(t,v,ns);
 if(!triedSpec&&p>180){
  for(int w=0;w<ns;w++)cand[w]=act[w]|safe[w];
  spectral(K,m,ns);
  if(bonus>K/50){int left=0;for(int w=0;w<ns;w++)left+=__builtin_popcountll(act[w]|safe[w]);
   if(left<=20000){int rest=checkMasks(K,m,ns);if(rest>=0){bonus+=rest;fill(cand,cand+ns,0);fill(act,act+ns,0);fill(safe,safe+ns,0);ni=0;return;}}
  }int nj=0;for(int j=0;j<ni;j++)if(act[idx[j]])idx[nj++]=idx[j];ni=nj;if(!ni)return;}
 if(p>1){
  vector<vector<int>>ar(p),br(p);for(int x:t)ar[x%p].push_back(x);for(int x:v)br[x%p].push_back(x);
  vector<int> use;for(int j=0;j<p;j++)if(br[j].size())use.push_back(j);
  vector<int>able(p),done(p);for(int i=0;i<ni;i++){int w=idx[i];U z=act[w];for(U e=z;e;e&=e-1)able[(64*w+__builtin_ctzll(e))%p]=1;}
  long long costlim=1500000;int helped=0;
  for(int d=0;d<p;d++)if(able[d]){long long s=0;for(int j:use){int l=j+d;if(l>=p)l-=p;s+=(long long)ar[l].size()*br[j].size();}
   if(s>min(350000LL,costlim))continue;costlim-=s;done[d]=1;helped++;
   for(int j:use){int l=j+d;if(l>=p)l-=p;if(!ar[l].empty()&&!br[j].empty())for(int x:ar[l])for(int y:br[j]){int k=x-y;if(unsigned(k)<unsigned(K))act[k/64]&=~(1ull<<(k%64));}}
  }
  if(helped){
   memoP=p;
   for(int i=0;i<p;i++){U z=0;int a=i;for(int j=0;j<64;j++){if(done[a])z|=1ull<<j;if(++a==p)a=0;}phaseMask[i]=z;}
   for(int j=0,i=0;j<ns;j++,i=(i+64)%p){safe[j]|=act[j]&phaseMask[i];act[j]&=~phaseMask[i];}
  }
 int rem=0;for(int w=0;w<ns;w++)rem+=!!act[w];if(rem&&(long long)rem*min(t.size(),v.size())>1700000)fiber(ar,br,p,K,m,done);
 }
 int nj=0;for(int j=0;j<ni;j++)if(act[idx[j]])idx[nj++]=idx[j];ni=nj;if(!ni)return;
 auto A=bands(t),B=bands(v);if((long long)A.size()*B.size()<=50000){
  fill(rangeC,rangeC+K+1,0);for(auto [l,r]:A)for(auto [s,e]:B){int a=max(0,l-e),b=min(K-1,r-s);if(a<=b){rangeC[a]++;rangeC[b+1]--;}}
  for(int w=0,z=0;w<ns;w++){U mask=0;for(int j=0;j<min(64,K-64*w);j++){z+=rangeC[64*w+j];if(z)mask|=1ull<<j;}
   safe[w]|=act[w]&~mask;act[w]&=mask;
  }
  nj=0;for(int j=0;j<ni;j++)if(act[idx[j]])idx[nj++]=idx[j];ni=nj;if(!ni)return;
 }
 // Only P positions can matter. Sparse unresolved offsets can be settled directly.
 long long live=0;for(int j=0;j<ni;j++)live+=__builtin_popcountll(act[idx[j]]);
 if(live*min(v.size(),t.size())<=9000000){
  for(int j=0;j<ni;j++){int w=idx[j];for(U e=act[w];e;e&=e-1){int s=64*w+__builtin_ctzll(e);bool ok=true;
    if(v.size()<=t.size()){for(int x:v)if((bad[(x+s)/64]>>((x+s)%64))&1){ok=false;break;}}
    else{for(int x:t){int u=x-s;if(unsigned(u)<unsigned(m)&&binary_search(v.begin(),v.end(),u)){ok=false;break;}}}
    if(ok)safe[w]|=1ull<<(s%64);
  }act[w]=0;}ni=0;
 }
}
static int solve(int n,int m){
 int origK=n-m+1,na=0,nb=0,ct[29]{},cp[29]{};
 for(int i=0;i<n;i++)na+=!!a[i],ct[a[i]]++;
 for(int i=0;i<m;i++)nb+=!!b[i],cp[b[i]]++;
 if(!na||!nb)return origK;
 alphapart=true;for(int c=1;c<=28;c++)if(cp[c]&&ct[c])alphapart=false;
 bool conflict=false;for(int c=1;c<=28;c++)if(cp[c]&&na>ct[c])conflict=true;
 if(!conflict)return origK;
 if(na==n&&nb==m)return kmp(n,m);
 int per=n;if(origK>256){int len=min(n,8192),p0=period(a,len);if(p0<=len/2&&p0<origK&&!memcmp(a,a+p0,n-p0))per=p0;}
 gper=per;gorig=origK;int K=min(per,origK),ns=(K+63)/64,nt=(m+K+62)/64;n=m+K-1;
 if(K<=24){int res=0;for(int i=0;i<K;i++)if(check(i,m))res+=(origK-1-i)/per+1;return res;}
 for(int c=1;c<=28;c++){ap[c].reserve(ct[c]);bp[c].reserve(cp[c]);}
 for(int i=0;i<n;i++)if(int c=a[i]){txt[c][i/64]|=1ull<<(i%64);txt[0][i/64]|=1ull<<(i%64);ap[c].push_back(i);}
 for(int i=0;i<m;i++)if(b[i])bp[b[i]].push_back(i);
 fill(cand,cand+ns,~0ull);if(K%64)cand[ns-1]=(1ull<<(K%64))-1;
 int ag[29],bg[29];U modB[29]{};for(int c=1;c<=28;c++){ag[c]=spacing(ap[c]);bg[c]=spacing(bp[c]);for(int x:bp[c])modB[c]|=1ull<<(x%64);}
 vector<int>cols;for(int c=1;c<=28;c++)if(cp[c]&&na>ct[c])cols.push_back(c);
 sort(cols.begin(),cols.end(),[&](int c,int d){return (long long)(na-ct[c])*cp[c]>(long long)(na-ct[d])*cp[d];});
 int total=K;long long work=0;
 auto clear=[&](int x){cand[x/64]&=~(1ull<<(x%64));};
 for(int c:cols){
  const auto &v=bp[c];int cnt=0,first=n,last=-1;U mr=0;
  for(int w=0;w<nt;w++){bad[w]=txt[0][w]^txt[c][w];mr|=bad[w];cnt+=__builtin_popcountll(bad[w]);}
  if(!cnt)continue;
  for(int d=1;d<=28;d++)if(d!=c&&!ap[d].empty()){first=min(first,ap[d].front());last=max(last,ap[d].back());}
  int left=max(0,first-v.back()),right=min(K-1,last-v.front());if(left>right)continue;
  if((long long)cnt*v.size()<=max(128,2*K)){
   vector<int>tp;tp.reserve(cnt);for(int w=0;w<nt;w++)for(U bits=bad[w];bits;bits&=bits-1)tp.push_back(64*w+__builtin_ctzll(bits));
   for(int j:v){auto it=lower_bound(tp.begin(),tp.end(),j);for(;it!=tp.end()&&*it<j+K;++it)clear(*it-j);}
  }else{
   U rv=0;for(U e=modB[c];e;e&=e-1){rv|=rotr(mr,__builtin_ctzll(e));if(rv==~0ull)break;}
   int g=bg[c];if(g!=1)for(int d=1;d<=28&&g!=1;d++)if(d!=c&&!ap[d].empty())g=gcd(g,gcd(ag[d],ap[d][0]-first));
   int st=0;if(g>1){st=(first-v[0])%g;if(st<0)st+=g;}
   int ni=0;
   for(int w=0;w<ns;w++){U mask=rv;int base=64*w;if(base>right||base+63<left)mask=0;else{
     if(left>base)mask&=~0ull<<(left-base);if(right<base+63)mask&=(1ull<<(right-base+1))-1;
     if(g>1&&64%g){U y=0;int x=st-base%g;if(x<0)x+=g;for(;x<64;x+=g)y|=1ull<<x;mask&=y;}
    }act[w]=cand[w]&mask;safe[w]=cand[w]^act[w];if(act[w])idx[ni++]=w;
   }
   bool flip=cnt<(int)v.size()/2;
   vector<int> tv;const vector<int>*pv=&v;const U *slots=bad;
   if(flip){tv=textpos(nt);for(int& x:tv)x=n-1-x;pv=&tv;
    fill(rotated,rotated+2*nt+2,0);for(int x:v){int z=n-1-x;rotated[z/64]|=1ull<<(z%64);}slots=rotated;
   }
   const auto &choices=*pv;unsigned step=1;while(step<choices.size())step*=2;int rounds=0;
   for(unsigned u=0;u<step&&ni;u++){unsigned h=(u*0x9e3779b1u)&(step-1);if(h>=choices.size())continue;int j=choices[h],shift=j%64,off=j/64,nj=0;work+=ni;
    if(work>13000000)return fourier(n,m,K,origK,per);
    for(int z=0;z<ni;z++){int w=idx[z];U e=slots[off+w]>>shift;if(shift)e|=slots[off+w+1]<<(64-shift);if((act[w]&=~e))idx[nj++]=w;}
    ni=nj;
    if(++rounds==96&&ni&&(long long)ni*(choices.size()-rounds)>1200000)reduceHard(v,ns,nt,m,K,ni);
   }
   for(int w=0;w<ns;w++)cand[w]=safe[w]|act[w];
  }
  total=0;for(int w=0;w<ns;w++)total+=__builtin_popcountll(cand[w]);
  if(!total)return bonus;
  if(total<=max(16,2000000/m)){int res=0;for(int w=0;w<ns;w++)for(U e=cand[w];e;e&=e-1){int s=64*w+__builtin_ctzll(e);if(check(s,m))res+=(origK-1-s)/per+1;}return res+bonus;}
 }
 if(K==origK)return total+bonus;int res=0;for(int w=0;w<ns;w++)for(U e=cand[w];e;e&=e-1){int s=64*w+__builtin_ctzll(e);res+=(origK-1-s)/per+1;}return res+bonus;
}
int main(){input();int n=num(),m=num();readmaps(n,m);printf("%d\n",solve(n,m));}
