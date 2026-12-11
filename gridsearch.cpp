#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include <utility>
#include <sys/mman.h>
#include <unistd.h>
#if defined(__SSE2__) && !defined(GS_SCALAR)
#include <emmintrin.h>
#endif
using namespace std;
using U=uint64_t;
constexpr int N=2000,B=32;
char inbuf[8300000],obuf[N*(N+1)],whole[N+64];
char *P[N],*G[N],*cur;
int h,w,H,W,Y,X,K;
U hit[N][B],raw[N][B+1],suf[N][B],temp[N][B];
vector<array<int,7>> ops;
int num(){while(*cur<=32)++cur;int a=0;while(*cur>32)a=a*10+*cur++-'0';return a;}
char* word(int n){while(*cur<=32)++cur; char *s=cur;cur+=n;return s;}
inline U low(int s){return s>=64?~0ull:s<=0?0:(1ull<<s)-1;}
inline U compare64(const char*a,const char*b,int ch,int n){
 U v=0;
#if defined(__SSE2__) && !defined(GS_SCALAR)
 auto c=_mm_set1_epi8(ch);int i=0;
 for(;i+16<=n;i+=16){auto x=_mm_loadu_si128((const __m128i*)(a+i));auto y=b?_mm_loadu_si128((const __m128i*)(b+i)):c;
 v|=(U)(unsigned)_mm_movemask_epi8(_mm_cmpeq_epi8(x,y))<<i;}
 for(;i<n;i++)v|=U(a[i]==(b?b[i]:ch))<<i;
#else
 constexpr U F=0x7f7f7f7f7f7f7f7full, hi=~F,mul=0x0002040810204081ull;
 int i=0;const U repeated=0x0101010101010101ull*(unsigned char)ch;
 for(;i+8<=n;i+=8){U x,y=repeated;memcpy(&x,a+i,8);if(b)memcpy(&y,b+i,8);U z=x^y;
  U m=(~(((z&F)+F)|z)&hi);if constexpr(endian::native==endian::big)m=__builtin_bswap64(m);v|=U((m*mul)>>56)<<i;}
 for(;i<n;i++)v|=U(a[i]==(b?b[i]:ch))<<i;
#endif
 return v;
}
int nonzero(){int z=0;for(int y=0;y<Y;y++)for(int j=0;j<K;j++)z+=popcount(hit[y][j]);return z;}
// Does every character pair (or each fixed character) agree throughout the shifted rectangle?
// The bits in one machine word are 64 distinct possible horizontal origins.
void rect(int r,int c,int a,int b,int dy,int dx,int ch){
 int L=X+b-1,T=Y+a-1,J=(L+63)/64;
 for(int y=0;y<T;y++){
  U *q=raw[y];for(int j=0;j<J;j++){int k=min(64,L-64*j);
   q[j]=compare64(G[y+r]+c+64*j,ch<0?G[y+r+dy]+c+dx+64*j:nullptr,ch,k);
  }q[J]=0;
  if(b<64){
   for(int j=0;j<K;j++){__uint128_t s=q[j]|(__uint128_t(q[j+1])<<64),z=s;int p=1;
    while(p*2<=b){z&=z>>p;p*=2;}if(p<b)z&=z>>(b-p);temp[y][j]=U(z);}
  }else{
   int nx[B+1],next=L;nx[J]=L;
   for(int j=J-1;j>=0;j--){U v=~q[j];if(v)next=min(L,j*64+countr_zero(v));nx[j]=next;}
   for(int j=0;j<K;j++){int f=j*64+63; U v=~q[j]&low(63);
    int left=64-countl_zero(v), bad=((q[j]>>63)&1)?nx[j+1]:f;
    temp[y][j]=low(bad-j*64-b+1)&~low(left);}
  }
 }
 // Block prefix/suffix AND answers each fixed-height range using two blocks.
 if(a==1){for(int y=0;y<Y;y++)for(int j=0;j<K;j++)hit[y][j]&=temp[y][j];return;}
 for(int y=T-1;y>=0;y--){if(y==T-1||((y+1)%a)==0)memcpy(suf[y],temp[y],K*8);
  else for(int j=0;j<K;j++)suf[y][j]=suf[y+1][j]&temp[y][j];}
 U pre[B];for(int y=0;y<T;y++){
  if(y%a==0)memcpy(pre,temp[y],K*8);else for(int j=0;j<K;j++)pre[j]&=temp[y][j];
  if(y>=a-1)for(int j=0;j<K;j++)hit[y-a+1][j]&=suf[y-a+1][j]&pre[j];
 }
}
void cell(int r,int c,int ch){for(int y=0;y<Y;y++)for(int j=0;j<K;j++)if(hit[y][j])hit[y][j]&=compare64(G[y+r]+c+64*j,nullptr,ch,min(64,X-64*j));}
unsigned seed=331924;unsigned rr(){seed^=seed<<13;seed^=seed>>17;return seed^=seed<<5;}
int per(const char*s,int n,int stride=1){int k[N]={};for(int i=1;i<n;i++){int j=k[i-1];while(j&&s[j*stride]!=s[i*stride])j=k[j-1];k[i]=j+(s[j*stride]==s[i*stride]);}return n-k[n-1];}
bool period(int r,int c,int a,int b,int dy,int dx){
 for(int i=0;i<a-dy;i++)if(memcmp(P[r+i]+c+max(0,-dx),P[r+i+dy]+c+max(0,dx),b-abs(dx)))return false;return true;
}
// Factor a key rectangle by a true translation, leaving just the two entrance strips.
bool plan(int r,int c,int a,int b,int depth){
 if(!a||!b)return true;if(depth>10||ops.size()>18)return false;
 auto emit=[&](int R,int C,int A,int V,int dy,int dx,int k){ops.push_back({R,C,A,V,dy,dx,k});};
 int ch=P[r][c];bool alike=true;for(int i=0;i<32&&alike;i++)alike=P[r+rr()%a][c+rr()%b]==ch;
 if(alike){memset(whole,ch,b);int i=0;while(i<a&&!memcmp(whole,P[r+i]+c,b))i++;if(i==a){emit(r,c,a,b,0,0,ch);return true;}}
 if(a*b<=12){for(int i=0;i<a;i++)for(int j=0;j<b;j++)emit(r+i,c+j,1,1,0,0,P[r+i][c+j]);return true;}
 vector<pair<int,int>> D;auto add=[&](int dy,int dx){if(dy<a&&abs(dx)<b&&(dy||dx)&&
   (a-dy)*(b-abs(dx))*2>=a*b)D.emplace_back(dy,dx);};
 for(int i: {0,a/2,a-1})add(0,per(P[r+i]+c,b));
 char col[N];for(int j:{0,b/2,b-1}){for(int i=0;i<a;i++)col[i]=P[r+i][c+j];add(per(col,a),0);}
 for(int dy=1;dy<=min(6,a-1);dy++)for(int dx=-8;dx<=8;dx++)add(dy,dx);
 // The overlap of an arbitrary diagonal period gives a row occurrence at its horizontal displacement.
 if(a>=2&&b>=16){int m=min(12,b/3);
  for(int dy:{1,2,3,4,5,7,8,11,13,16,19,23,31,32,47,63,64})if(dy*2<=a){
   for(int t=0;t<2;t++){int off=(b-m)/2;const char *v=P[r+(t?dy:0)]+c+off,*s=P[r+(t?0:dy)]+c;
    int seen=0;for(int j=0;j<=b-m&&seen<4;j++)if(!memcmp(v,s+j,m)){add(dy,t?off-j:j-off);seen++;}}
  }}
 sort(D.begin(),D.end());D.erase(unique(D.begin(),D.end()),D.end());
 auto area=[&](auto v){return (a-v.first)*(b-abs(v.second));};stable_sort(D.begin(),D.end(),[&](auto v,auto u){return area(v)>area(u);});
 for(auto[dy,dx]:D){bool eq=true;for(int k=0;k<12&&eq;k++){int i=rr()%(a-dy),j=max(0,-dx)+rr()%(b-abs(dx));eq=P[r+i][c+j]==P[r+i+dy][c+j+dx];}
  if(!eq||!period(r,c,a,b,dy,dx))continue;
  emit(r,c+max(0,-dx),a-dy,b-abs(dx),dy,dx,-1);
  return plan(r,c,dy,b,depth+1)&&plan(r+dy,c+(dx<0?b+dx:0),a-dy,abs(dx),depth+1);}
 if(a==1||b==1){emit(r,c,a,b,0,0,-2);return true;}
 // A sparse departure from a constant background: peel one distinguishing row.
 if(alike){memset(whole,ch,b);int i=0;while(i<a&&!memcmp(whole,P[r+i]+c,b))i++;
  if(i<a)return plan(r,c,i,b,depth+1)&&plan(r+i,c,1,b,depth+1)&&plan(r+i+1,c,a-i-1,b,depth+1);}
 emit(r,c,a,b,0,0,-3);return true;
}
void linepat(int r,int c,int a,int b){
 int n=max(a,b),k[N]={};char s[N];for(int i=0;i<n;i++)s[i]=P[r+(b==1?i:0)][c+(a==1?i:0)];
 for(int i=1;i<n;i++){int j=k[i-1];while(j&&s[j]!=s[i])j=k[j-1];k[i]=j+(s[j]==s[i]);}
 memset(temp,0,sizeof temp);
 if(a==1){for(int y=0;y<Y;y++){int z=0;const char *t=G[y+r]+c;for(int i=0;i<X+b-1;i++){while(z&&s[z]!=t[i])z=k[z-1];z+=s[z]==t[i];if(z==n){int x=i-n+1;temp[y][x/64]|=1ull<<(x%64);z=k[z-1];}}}}
 else{int zs[N]={};for(int y=0;y<Y+a-1;y++)for(int x=0;x<X;x++){char t=G[y+r][x+c];int z=zs[x];while(z&&s[z]!=t)z=k[z-1];z+=s[z]==t;if(z==n){temp[y-n+1][x/64]|=1ull<<(x%64);z=k[z-1];}zs[x]=z;}}
 for(int y=0;y<Y;y++)for(int j=0;j<K;j++)hit[y][j]&=temp[y][j];
}
// Exact dictionary fallback. Trie edges stay sparse, bounded by the alphabet.
void baker(){
 vector<int> head(1,-1),sib(1),lk(1),tag(1,-1),ids(h),fail(h);vector<unsigned char>chr(1);
 auto edge=[&](int v,unsigned char ch){for(int t=head[v];t!=-1;t=sib[t])if(chr[t]==ch)return t;return 0;};
 int root[256]={};
 for(int i=0;i<h;i++){int v=0;for(int j=0;j<w;j++){unsigned char ch=P[i][j];int u=edge(v,ch);if(!u){u=head.size();sib.push_back(head[v]);head[v]=u;head.push_back(-1);lk.push_back(0);tag.push_back(-1);chr.push_back(ch);}v=u;}
  if(tag[v]<0)tag[v]=i;ids[i]=tag[v];}
 vector<int>q;for(int t=head[0];t!=-1;t=sib[t]){root[chr[t]]=t;q.push_back(t);}
 auto go=[&](int v,unsigned char ch){int u;while(v&&!(u=edge(v,ch)))v=lk[v];return v?u:root[ch];};
 for(size_t p=0;p<q.size();p++){int v=q[p];for(int t=head[v];t!=-1;t=sib[t]){lk[t]=go(lk[v],chr[t]);q.push_back(t);}}
 for(int i=1;i<h;i++){int j=fail[i-1];while(j&&ids[j]!=ids[i])j=fail[j-1];fail[i]=j+(ids[j]==ids[i]);}
 int z[N]={};memset(hit,0,sizeof hit);
 for(int y=0;y<H;y++){int state=0;for(int i=0;i<W;i++){state=go(state,G[y][i]);if(i+1<w)continue;int x=i+1-w,k=z[x],id=tag[state];
   while(k&&ids[k]!=id)k=fail[k-1];k+=(ids[k]==id);if(k==h){hit[y-h+1][x/64]|=1ull<<(x%64);k=fail[k-1];}z[x]=k;}}
}
bool direct(int &br,int &bc,long long budget){
 for(int y=0;y<Y;y++)for(int j=0;j<K;j++){U bits=hit[y][j];while(bits){int s=countr_zero(bits),x=64*j+s;bits&=bits-1;
   int i=0;for(;i<h;i++)if(memcmp(P[i],G[y+i]+x,w))break;
   if(i<h){hit[y][j]&=~(1ull<<s);br=i;bc=0;while(P[i][bc]==G[y+i][x+bc])bc++;}
   budget-=(i+1)*(w+36);if(budget<0)return false;}}return true;
}
// Exact links between equal haystack windows; restore origins in topological order.
static U links[4][N][B];static int ny[4],nx[4],nl;
U shifted(const U*arr,int j,int dx){
 int x=64*j-dx,b=(x>=0?x/64:-((-x+63)/64)),s=x-64*b;
 U a=b>=0&&b<K?arr[b]:0,z=s&&b+1>=0&&b+1<K?arr[b+1]:0;return s?(a>>s)|(z<<(64-s)):a;
}
void restore(){
 for(int l=nl-1;l>=0;l--){int dy=ny[l],dx=nx[l];
  for(int y=dy;y<Y;y++)for(int j=0;j<K;j++){U mask=links[l][y][j];if(!mask)continue;
   U z=hit[y][j]|(mask&shifted(hit[y-dy],j,dx));if(!dy&&dx<64)
    for(int s=dx;s<64;s*=2){z|=mask&(z<<s);mask&=mask<<s;}
   hit[y][j]=z;
  }
 }
}
vector<pair<int,int>> displacements(){
 vector<pair<int,int>> ds;auto add=[&](int dy,int dx){if(dy<Y&&abs(dx)<X&&(dy>0||dx>0))ds.emplace_back(dy,dx);};
 for(int i:{0,H/2,H-1})add(0,per(G[i],W));
 char col[N];for(int c:{0,W/2,W-1}){for(int i=0;i<H;i++)col[i]=G[i][c];add(per(col,H),0);}
 for(int dy=1;dy<=4;dy++)for(int dx=-8;dx<=8;dx++)add(dy,dx);
 if(W>=16){int m=min(10,W/3),off=(W-m)/2;
 for(int y:{0,H/3})for(int dy=1;dy<=min({130,H-y-1,Y-1});dy++){
  const char*s=G[y+dy],*p=G[y]+off;int a=0;
  // Closest matching anchors to the same column in each direction.
  for(int j=off;j<=W-m&&a<2;j++)if(!memcmp(p,s+j,m)){add(dy,j-off);a++;}
  a=0;for(int j=off-1;j>=0&&a<2;j--)if(!memcmp(p,s+j,m)){add(dy,j-off);a++;}
 }}
 sort(ds.begin(),ds.end());ds.erase(unique(ds.begin(),ds.end()),ds.end());
 auto covered=[&](auto v){return (Y-v.first)*(X-abs(v.second));};stable_sort(ds.begin(),ds.end(),[&](auto a,auto b){return covered(a)>covered(b);});return ds;
}
// At each origin row, wordwise binary counters mark every defect-shadow rectangle.
void shadow(const vector<pair<int,int>>&bad,int r,int c,int a,int b,bool kill){
 vector<array<int,3>> ev[N+1];
 for(auto [y,x]:bad){int i=max(0,y-r-a+1),ii=min(Y-1,y-r),j=max(0,x-c-b+1),jj=min(X-1,x-c);if(i>ii||j>jj)continue;
  ev[i].push_back({j,jj+1,1});ev[ii+1].push_back({j,jj+1,-1});}
 U planes[B][12]={},clear[B]={};fill_n(clear,K,~0ull);
 for(int y=0;y<Y;y++){if(ev[y].size()){
   for(auto [l,u,sg]:ev[y])for(int j=l/64;j<=(u-1)/64;j++){U mask=low(u-64*j)&~low(l-64*j),carry=mask;
    if(sg>0){for(int k=0;carry;k++){U v=planes[j][k];planes[j][k]^=carry;carry&=v;}clear[j]&=~mask;}
    else{for(int k=0;carry;k++){U v=planes[j][k];planes[j][k]^=carry;carry&=~v;}U any=0;for(U v:planes[j])any|=v;clear[j]|=mask&~any;}}
  }if(kill){for(int j=0;j<K;j++)hit[y][j]&=clear[j];}else memcpy(temp[y],clear,K*8);
 }
}

void orbits(int &cnt){
 int tried=0,last=-1,near=0;vector<pair<int,int>> live;
 for(auto[dy,dx]:displacements()){
  if(nl>=3||cnt<80||tried>=10)break;
  // Count usable links at a small deterministic sample of candidate-mask words.
  if(last!=nl){live.clear();for(int y=0;y<Y;y++)for(int j=0;j<K;j++)if(hit[y][j])live.emplace_back(y,j);last=nl;}
  int gain=0,old=0;for(int i=0;i<100;i++){auto[y,j]=live[rr()%live.size()];U a=hit[y][j];old+=popcount(a);if(y>=dy)gain+=popcount(a&shifted(hit[y-dy],j,dx));}
  if(old&&gain*5<old)continue;
  bool eq=true;for(int i=0;i<70&&eq;i++){int y=rr()%(H-dy),x=max(0,-dx)+rr()%(W-abs(dx));eq=G[y][x]==G[y+dy][x+dx];}if(!eq)continue;
  int i=0;for(;i<H-dy;i++)if(memcmp(G[i]+max(0,-dx),G[i+dy]+max(0,dx),W-abs(dx)))break;
  bool exact=(i==H-dy);
  if(!exact){
   if(near>=6)continue;near++;vector<pair<int,int>> bad;int m=W-abs(dx);
   for(int y=i;y<H-dy&&bad.size()<2200;y++){
    const char*A=G[y]+max(0,-dx),*C=G[y+dy]+max(0,dx);if(!memcmp(A,C,m))continue;
    for(int x=0;x<m&&bad.size()<2200;x+=64){int k=min(64,m-x);U u=low(k)&~compare64(A+x,C+x,0,k);
     while(u){int j=countr_zero(u);u&=u-1;bad.emplace_back(y+dy,x+max(0,dx)+j);}}
   }if(bad.size()>=2200)continue;
   if(dy<h&&abs(dx)<w&&period(0,0,h,w,dy,dx)){shadow(bad,dy,max(dx,0),h-dy,w-abs(dx),true);cnt=nonzero();if(cnt<80)break;last=-1;}
   shadow(bad,0,0,h,w,false);
  }
  tried++;int n=0;for(int y=Y-1;y>=dy;y--)for(int j=0;j<K;j++){U u=hit[y][j]&shifted(hit[y-dy],j,dx);if(!exact)u&=temp[y][j];links[nl][y][j]=u;n+=popcount(u);}
  if(n*5<cnt)continue;
  for(int y=dy;y<Y;y++)for(int j=0;j<K;j++)hit[y][j]&=~links[nl][y][j];
  cnt-=n;ny[nl]=dy;nx[nl++]=dx;
 }
}

// Sixteen-byte fingerprints give conservative 1D skips only; every reported hit is exact.
void one(){
 bool vertical=(w==1);int n=vertical?h:w,L=vertical?H:W;char s[N];for(int i=0;i<n;i++)s[i]=vertical?P[i][0]:P[0][i];
 int fail[N]={};for(int i=1;i<n;i++){int j=fail[i-1];while(j&&s[j]!=s[i])j=fail[j-1];fail[i]=j+(s[j]==s[i]);}
 auto hash16=[](const char*a){U x,y;memcpy(&x,a,8);memcpy(&y,a+8,8);return (unsigned)(((x*0x85ebca77c2b2ae63ull)^rotl(y*0x9e3779b97f4a7c15ull,23))>>48);};
 static uint16_t skip[65536];fill_n(skip,65536,n-15);for(int i=0;i<n-16;i++)skip[hash16(s+i)]=n-16-i;
 int key=hash16(s+n-16),after=skip[key];skip[key]=0;int q=n-fail[n-1];
 auto line=[&](const char*t,int id){
  if(t[0]==t[L/2]&&t[0]==t[L-1]&&!memcmp(t,t+1,L-1))return; // the key here is nonconstant
  auto mark=[&](int pos){int y=vertical?pos:id,x=vertical?id:pos;hit[y][x/64]|=1ull<<(x%64);};
  int budget=12*L,x=0,pref=0;
  while(x<=L-n){int d=skip[hash16(t+x+n-16)];if(d){x+=d;pref=0;continue;}
   int k=n-pref;budget-=k;if(!memcmp(s+pref,t+x+pref,k)){mark(x);x+=q;pref=n-q;}else{x+=after;pref=0;}
   if(budget<0&&x<=L-n){int j=0;for(int z=x;z<L;z++){while(j&&s[j]!=t[z])j=fail[j-1];j+=s[j]==t[z];if(j==n){mark(z-n+1);j=fail[j-1];}}break;}
  }
 };
 if(!vertical){for(int y=0;y<H;y++)line(G[y],y);return;}
 alignas(16) static char T[16][N];for(int x=0;x<W;x+=16){int m=min(16,W-x),y=0;
#if defined(__SSE2__) && !defined(GS_SCALAR)
  if(m==16)for(;y+8<=H;y+=8){__m128i a[8],b[8],c[8];
   for(int k=0;k<8;k++)a[k]=_mm_loadu_si128((const __m128i*)(G[y+k]+x));
   for(int k=0;k<4;k++){b[k]=_mm_unpacklo_epi8(a[2*k],a[2*k+1]);b[k+4]=_mm_unpackhi_epi8(a[2*k],a[2*k+1]);}
   for(int k=0;k<2;k++)for(int l=0;l<2;l++){int j=4*k+2*l;c[j]=_mm_unpacklo_epi16(b[4*k+l*2],b[4*k+l*2+1]);c[j+1]=_mm_unpackhi_epi16(b[4*k+l*2],b[4*k+l*2+1]);}
   for(int k=0;k<2;k++)for(int l=0;l<2;l++){int j=4*k+l;auto a0=_mm_unpacklo_epi32(c[j],c[j+2]),a1=_mm_unpackhi_epi32(c[j],c[j+2]);
    int o=k*8+l*4;_mm_storel_epi64((__m128i*)(T[o]+y),a0);_mm_storel_epi64((__m128i*)(T[o+1]+y),_mm_srli_si128(a0,8));_mm_storel_epi64((__m128i*)(T[o+2]+y),a1);_mm_storel_epi64((__m128i*)(T[o+3]+y),_mm_srli_si128(a1,8));}}
#else
  if(m==16)for(;y+8<=H;y+=8)for(int half=0;half<16;half+=8){
   U v[8];for(int i=0;i<8;i++){memcpy(v+i,G[y+i]+x+half,8);if constexpr(endian::native==endian::big)v[i]=__builtin_bswap64(v[i]);}
   auto swap=[&](int i,int d,U mask){U a=((v[i]>>(8*d))^v[i+d])&mask;v[i]^=a<<(8*d);v[i+d]^=a;};
   for(int i:{0,2,4,6})swap(i,1,0x00ff00ff00ff00ffull);
   for(int i:{0,1,4,5})swap(i,2,0x0000ffff0000ffffull);
   for(int i=0;i<4;i++)swap(i,4,0xffffffffull);
   for(int i=0;i<8;i++){if constexpr(endian::native==endian::big)v[i]=__builtin_bswap64(v[i]);memcpy(T[half+i]+y,v+i,8);}
  }
#endif
  for(;y<H;y++)for(int j=0;j<m;j++)T[j][y]=G[y][x+j];for(int j=0;j<m;j++)line(T[j],x+j);
 }
}

// Observed witnesses choose useful cells; no decision depends on a sample alone.
void refine(int &cnt){
 for(int round=0;round<7&&cnt>96;round++){
  int ys[56],xs[56],num=0;
  for(int t=0;t<27000&&num<56;t++){int y=rr()%Y,j=rr()%K;U a=hit[y][j];if(!a)continue;int s=rr()%64,k=(countr_zero(rotr(a,s))+s)&63;ys[num]=y;xs[num++]=j*64+k;}
  if(num<16)break;int best=num,br=0,bc=0;auto offer=[&](int r,int c){
   char ch=P[r][c];int k=0;for(int u=0;u<num&&k<best;u++)k+=G[ys[u]+r][xs[u]+c]==ch;if(k<best){best=k;br=r;bc=c;}};
  for(int t=0;t<50;t++)offer(rr()%h,rr()%w);
  long long rem=1000000;for(int s=0;s<8&&rem>0;s++){int y=ys[s],x=xs[s],r=0;for(;r<h;r++)if(memcmp(P[r],G[y+r]+x,w))break;
   rem-=(r+1)*(w+32);if(r!=h){int c=0;while(P[r][c]==G[y+r][x+c])c++;offer(r,c);}}
  if(best*8>num*7)break;cell(br,bc,P[br][bc]);cnt=nonzero();if(cnt*1ll*h<240000&&cnt*1ll*h*(w+36)<65000000)break;
 }
}

void solve(){
#ifndef GS_BAKER
 if((h==1||w==1)&&max(h,w)>=16){bool d=false;for(int k=1;k<max(h,w);k++)if(P[w==1?k:0][h==1?k:0]!=P[0][0]){d=true;break;}if(d){one();return;}}
#endif
 for(int y=0;y<Y;y++){fill_n(hit[y],K,~0ull);hit[y][K-1]=low(X-64*(K-1));}
#ifdef GS_BAKER
 baker();return;
#endif
 // A few selective probes; all retained placements still undergo exact checks.
 int hist[256]={};for(int y=0;y<H;y+=7)for(int x=(y*13)%17;x<W;x+=17)hist[(unsigned char)G[y][x]]++;
 vector<pair<int,int>> cells;for(int i=0;i<48;i++){int y=rr()%h,x=rr()%w;cells.emplace_back(y,x);}
 for(int i:{0,h/2,h-1})for(int j:{0,w/2,w-1})cells.emplace_back(i,j);
 if((long long)X*Y*h*w>16000000){
   char base=P[h/2][w/2];bool common=true;for(int u=0;u<20;u++)common&=P[rr()%h][rr()%w]==base;
   if(common){memset(whole,base,w);int nn=0;for(int y=0;y<h&&nn<8;y++)if(memcmp(P[y],whole,w))for(int x=0;x<w&&nn<8;x++)if(P[y][x]!=base){cells.emplace(cells.begin(),y,x);nn++;}}}
 stable_sort(cells.begin(),cells.end(),[&](auto p,auto q){return hist[(unsigned char)P[p.first][p.second]]<hist[(unsigned char)P[q.first][q.second]];});
 int cnt=X*Y,old=cnt,probes=0;for(auto [y,x]:cells){
  if(probes&&cnt*1ll*h*(w+36)<2200000)break;cell(y,x,P[y][x]);probes++;cnt=nonzero();if(!cnt)return;
  if(probes>=3&&cnt*8>old*7)break;if(probes>=16)break;old=cnt;
 }
 int br=-1,bc=0;
 if(cnt*1ll*h<260000&&cnt*1ll*h*(w+36)<70000000){if(direct(br,bc,80000000))return;}
 if(cnt>250&&cnt*1ll*h*(w+36)>9000000)refine(cnt);
 if(cnt*1ll*h<260000&&cnt*1ll*h*(w+36)<70000000){if(direct(br,bc,80000000))return;}
 if(cnt*1ll*h*(w+36)<6000000){if(direct(br,bc,12000000))return;}
 else if(cnt<=12000&&direct(br,bc,6000000))return;
 if(cnt>128&&h*w>64){int first=(unsigned char)G[H/2][W/2];bool various=false;
  for(int i=0;i<64;i++)if(G[rr()%H][rr()%W]!=first)various=true;
  if(various){orbits(cnt);if(nl&&(cnt<12||cnt*1ll*h*(w+36)<6000000)&&direct(br,bc,8500000))return;}}
 bool planned=plan(0,0,h,w,0);
 if(planned&&ops.size()<=26){
  stable_sort(ops.begin(),ops.end(),[](auto p,auto q){return (p[2]*p[3]==1)>(q[2]*q[3]==1);});
  bool complete=true;
  for(auto [r,c,a,b,dy,dx,ch]:ops){if(a*b==1)cell(r,c,ch);
   else if(ch==-3||(ch==-2&&cnt*1ll*a*(b+24)<7000000)){
    long long budget=10000000;
    for(int y=0;y<Y&&budget>0;y++)for(int j=0;j<K&&budget>0;j++){U u=hit[y][j];while(u&&budget>0){int k=countr_zero(u),x=64*j+k;u&=u-1;int i=0;
     for(;i<a;i++)if(memcmp(P[r+i]+c,G[y+r+i]+x+c,b))break;
     if(i<a)hit[y][j]&=~(1ull<<k);budget-=(i+1)*(b+24);}}
    if(budget<=0){complete=false;continue;}
   }else if(ch==-2)linepat(r,c,a,b);else rect(r,c,a,b,dy,dx,ch);
   cnt=nonzero();if(!cnt)return;if(cnt*1ll*h*(w+36)<2200000&&direct(br,bc,4000000))return;}if(complete)return;
 }
 for(int t=0;t<9;t++){if(direct(br,bc,3400000))return;if(br>=0){cell(br,bc,P[br][bc]);br=-1;}}
 nl=0;baker();
}
void output(){
 // An origin rectangle covers the OR of h rows of masks, followed by horizontal dilation.
 int J=(W+63)/64;U lut[256]={};for(int m=0;m<256;m++)for(int k=0;k<8;k++)if(m>>k&1)lut[m]|=255ull<<(8*k);
 for(int y=Y-1;y>=0;y--){if(y==Y-1||(y+1)%h==0)memcpy(suf[y],hit[y],K*8);else for(int j=0;j<K;j++)suf[y][j]=suf[y+1][j]|hit[y][j];}
 U pre[B]={};for(int i=0;i<H;i++){if(i%h==0)fill_n(pre,K,0);if(i<Y)for(int j=0;j<K;j++)pre[j]|=hit[i][j];
  U q[B+1]={};for(int j=0;j<K;j++)q[j]=pre[j]|(i>=h&&i-h+1<Y?suf[i-h+1][j]:0);
  char *dst=obuf+i*(W+1);memset(dst,'.',W);dst[W]='\n';
  // Each nonempty origin word has at most one covered interval for width >=64.
  if(w>=64){int l=0,u=0;for(int j=0;j<K;j++)if(q[j]){int a=j*64+countr_zero(q[j]),b=j*64+64-countl_zero(q[j])+w-1;if(a>u){if(u>l)memcpy(dst+l,G[i]+l,u-l);l=a;}u=b;}if(u>l)memcpy(dst+l,G[i]+l,u-l);}
  else{U carry=0;for(int j=0;j<J;j++){__uint128_t s=q[j];int p=1;while(p*2<=w){s|=s<<p;p*=2;}if(p<w)s|=s<<(w-p);U z=U(s)|carry;carry=s>>64;
   int k=min(64,W-64*j);if(!z)continue;if((z&low(k))==low(k)){memcpy(dst+64*j,G[i]+64*j,k);continue;}
   int b=0;for(;b+8<=k;b+=8){U a;memcpy(&a,G[i]+64*j+b,8);U mask=lut[(z>>b)&255];if constexpr(endian::native==endian::big)mask=__builtin_bswap64(mask);
    a=((a^0x2e2e2e2e2e2e2e2eull)&mask)^0x2e2e2e2e2e2e2e2eull;memcpy(dst+64*j+b,&a,8);}
   for(;b<k;b++)if(z>>b&1)dst[64*j+b]=G[i][64*j+b];}}
 }
 fwrite(obuf,1,H*(W+1),stdout);
}
int main(){
 char *mem=nullptr;off_t len=lseek(0,0,SEEK_END);if(len>0){void *p=mmap(nullptr,len,PROT_READ,MAP_PRIVATE,0,0);if(p!=MAP_FAILED)mem=(char*)p;else lseek(0,0,SEEK_SET);}
 vector<char> big;
 if(!mem){size_t n=fread(inbuf,1,sizeof(inbuf),stdin);if(!n)return 0;mem=inbuf;
  if(n==sizeof(inbuf)){big.assign(inbuf,inbuf+n);char b[65536];while((n=fread(b,1,sizeof(b),stdin)))big.insert(big.end(),b,b+n);mem=big.data();}}
 cur=mem;h=num();w=num();for(int y=0;y<h;y++)P[y]=word(w);H=num();W=num();for(int y=0;y<H;y++)G[y]=word(W);
 Y=H-h+1;X=W-w+1;K=(X+63)/64;solve();restore();output();
}
