#include <cstdio>
#include <cstring>
#include <algorithm>
#include <bit>
#include <cstdint>
#include <cstdlib>
#ifdef __SSE2__
#include <immintrin.h>
#endif
using namespace std;
using U=uint64_t;
alignas(64) static unsigned char AA[1280];
static char line1[1100],line2[1100];
static inline U word8(const unsigned char*p){U z;memcpy(&z,p,8);if constexpr(endian::native==endian::big)z=byteswap(z);return z;}
static inline unsigned pack8(U a,U b){constexpr U hi=0x8080808080808080ull;U d=a-b,z=((~d&(d+0x0303030303030303ull))&hi)>>7;return (z*0x0102040810204080ull)>>56;}
static inline unsigned smallmask(const unsigned char *a,const unsigned char*b){
#if defined(__SSE2__) && !defined(SWAR)
 auto d=_mm_sub_epi8(_mm_loadu_si128((const __m128i*)a),_mm_loadu_si128((const __m128i*)b));
 return (unsigned)_mm_movemask_epi8(_mm_cmpgt_epi8(d,_mm_set1_epi8(124)));
#else
 return pack8(word8(a),word8(b))|(pack8(word8(a+8),word8(b+8))<<8);
#endif
}
#ifdef __x86_64__
__attribute__((target("avx512bw,avx512f"))) static U wide(const unsigned char*a,const unsigned char*b){
 auto d=_mm512_sub_epi8(_mm512_loadu_si512(a),_mm512_loadu_si512(b));
 return _mm512_cmpgt_epi8_mask(d,_mm512_set1_epi8(124));
}
#endif
static inline U portable(const unsigned char*a,const unsigned char*b){
 return U(smallmask(a,b))|(U(smallmask(a+16,b+16))<<16)|(U(smallmask(a+32,b+32))<<32)|(U(smallmask(a+48,b+48))<<48);
}
template<auto mask> static bool around(const unsigned char*a,const unsigned char*b,int n,int k,int j) {
 int h=n/2,l=min(h,j),r=min(n-h,n-j);
 if(l+r<k)return false;
 a+=h;b+=j;
 int x=0;
 // Guard bytes outside both physical strings need not match; clamp L/R to the overlap.
 while(x<l){
  U m=~mask(a-64-x,b-64-x);
  if(m){x+=countl_zero(m);break;}x+=64;
 }
 x=min(x,l);int need=k-x;
 if(need<=0)return true;
 if(need>r)return false;
 for(int y=0;y<need;y+=64){
  U v=~mask(a+y,b+y);if(v)return y+countr_zero(v)>=need;
 }
 return true;
}
#ifdef __x86_64__
__attribute__((target("avx512bw,avx512f"))) static U broadw(unsigned c,const unsigned char*p){auto d=_mm512_sub_epi8(_mm512_set1_epi8(c+126),_mm512_loadu_si512(p));return _mm512_cmpgt_epi8_mask(d,_mm512_set1_epi8(124));}
#endif
static inline U broadp(unsigned c,const unsigned char*p){
#if defined(__SSE2__) && !defined(SWAR)
 auto v=_mm_set1_epi8(c+126),t=_mm_set1_epi8(124);U m=0;
 for(int i=0;i<4;i++){auto d=_mm_sub_epi8(v,_mm_loadu_si128((const __m128i*)(p+16*i)));m|=U((unsigned)_mm_movemask_epi8(_mm_cmpgt_epi8(d,t)))<<(16*i);}
 return m;
#else
 U m=0,v=U(c+126)*0x0101010101010101ull;for(int i=0;i<64;i+=8)m|=U(pack8(v,word8(p+i)))<<i;return m;
#endif
}
static inline U between(int lo,int hi,int d){int a=max(lo-d,0),b=min(hi-d+1,64);return a>=b?0:(~U(0)<<a)&(~U(0)>>(64-b));}
alignas(64) static U bitmap[26][8][35];static const unsigned char *frow[1010],*srow[1010];
static inline U qw(const unsigned char*b){U v;memcpy(&v,b,8);return v;}
template<auto broad> static void bm(int c,const unsigned char*y,int n){
 U raw[18]={};int w=(n+63)/64;
 for(int i=0;i<w;i++)raw[i]=broad(c,y+64*i);
 auto &grid=bitmap[c-'a'];
 for(int j=0;j<8;j++)for(int i=-1;i<=w;i++)grid[j][9+i]=((i<0?0:raw[i])>>j)|((raw[i+1]<<(63-j))<<1);
}
template<auto mask,auto broad> static bool dense(const char*a,const char*b,int n,const unsigned char*x,unsigned char*y,U alive[],int groups){
 int k=(n+1)/2,h=n/2,nd=n-k;
 int cnt[2][4][28]={};
 for(int i=0;i<n;i++){cnt[0][i&3][a[i]-'a'+1]++;cnt[1][i&3][b[i]-'a'+1]++;}
 int freq[2][28]={},score[2][28]={},act[2]={};
 for(int t=0;t<2;t++)for(int c=1;c<=26;c++)for(int w=0;w<4;w++)freq[t][c]+=cnt[t][w][c];
 for(int t=0;t<2;t++)for(int c=1;c<=26;c++){auto fs=freq[t^1];int m=fs[c-1]+fs[c]+fs[c+1];score[t][c]=m;if(m<n)act[t]+=freq[t][c];}
 int low[2]={26,26},high[2]={-1,-1};
 for(int t=0;t<2;t++){
  unsigned rare=0;for(int c=1;c<=26;c++)if(freq[t][c]){
   if(score[t][c]<=min(32,n/12))rare|=1u<<(c-1);
   else{low[t]=min(low[t],c-1);high[t]=max(high[t],c-1);}
  }
  if(!rare)continue;
  const char*s=t?b:a,*z=t?a:b;int p=k-1;while(p>=0&&!(rare>>(s[p]-'a')&1))p--;
  if(p<0)continue;int q=p;if(p<nd){q=min(n-1,p+k);while(q>=nd&&!(rare>>(s[q]-'a')&1))q--;if(q<nd)continue;}
  // Every legal length-k interval contains p or q; witness offsets are differences of actual compatible occurrences.
  for(int i=0;i<2;i++){int c=i?q:p;if(i&&p==q)break;
   const unsigned char *zz=(const unsigned char*)z;unsigned char tail[64]={};
   for(int o=0;o<n;o+=64){const unsigned char*blk=zz+o;if(n-o<64){memcpy(tail,blk,n-o);blk=tail;}
    U hits=broad(s[c],blk);while(hits){int at=o+countr_zero(hits),d=(at-c)*(t?-1:1);hits&=hits-1;
     if(abs(d)<=nd&&around<mask>(x,y,n,k,h+d))return true;}
   }
  }return false;
 }
 // Neither side has a mandatory rare symbol, so both have a whole common-symbol window.
 if(high[0]-low[1]<=1&&high[1]-low[0]<=1)return true;
 int side=act[1]*3<act[0]*2;
 if(side){swap(a,b);for(int i=0;i<n;i++){AA[64+i]=unsigned(a[i])+126;y[i]=b[i];}x=AA+64;
  for(int g=0;g<groups;g++)alive[g]=between(-nd,nd,64*g-nd);}
 unsigned built=0;
 auto ptr=[&](int p){int c=a[p]-'a';if(!(built>>c&1)){bm<broad>(a[p],y,n);built|=1u<<c;}int u=p-nd;return (const unsigned char*)(bitmap[c][u&7]+9)+(u>>3);};
 int v[1002],len=0;bool exact=act[side]<=245;
 if(exact){for(int p=0;p<k;p++)if(score[side][a[p]-'a'+1]<n||(p+k<n&&score[side][a[p+k]-'a'+1]<n))v[len++]=p;}
 else{
  // Partition the residues and observe their most informative first/second symbols, retaining their order.
  for(int t=0;t<18;t++){int s=k*t/18,e=k*(t+1)/18;if(e==s)continue;int u=s,w=s,cu=n+1,cw=n+1;
   for(int p=s;p<e;p++){int ca=score[side][a[p]-'a'+1],cb=p+k<n?score[side][a[p+k]-'a'+1]:0;
    if(ca<cu){cu=ca;u=p;}if(cb<cw){cw=cb;w=p;}}
   if(u>w)swap(u,w);v[len++]=u;if(u!=w)v[len++]=w;}
 }
 for(int i=0;i<len;i++){int p=v[i];frow[i]=score[side][a[p]-'a'+1]==n?nullptr:ptr(p);
   srow[i]=p+k==n||score[side][a[p+k]-'a'+1]==n?nullptr:ptr(p+k);}
 for(int g=0;g<groups;g++)if(alive[g]){
  U pre=alive[g],cut=0;int d=64*g-nd,prev=-1;
  for(int i=0;i<len&&(pre|cut);i++){int p=v[i];cut|=pre&between(-p,nd-prev-1,d);if(frow[i])cut&=qw(frow[i]+8*g);
   if(srow[i])pre&=qw(srow[i]+8*g);prev=p;}
  U ok=cut|(prev<nd?(pre&between(-nd,nd-prev-1,d)):0);
  if(exact&&ok)return true;
  while(ok){int j=h+d+countr_zero(ok);ok&=ok-1;if(around<mask>(x,y,n,k,j))return true;}
 }
 return false;
}
static unsigned char store[2300];static int which[130];
alignas(64) static U rawrow[26][36],zero[36];static unsigned cached;
template<auto broad> static const U *rrow(int c,int n,const unsigned char*b){int t=c-'a';if(!(cached>>t&1)){
 cached|=1u<<t;int m=(n+63)/64;for(int w=0;w<m;w++)rawrow[t][9+w]=broad(c,b+64*w);
 rawrow[t][9+m]=0;}return rawrow[t]+9;}
template<auto broad> __attribute__((optimize("O3"))) static int stage(const char*a,const unsigned char*b,int n,const int*idx,int len,U *alive,int groups){
 int k=(n+1)/2,nd=n-k;alignas(64) U before[18],after[18]={};memcpy(before,alive,8*groups);
 for(int z=0;z<len;z++){int p=idx[z],s=(p-nd)&63,t=(p+k-nd)&63;
  auto A=rrow<broad>(a[p],n,b)+((p-nd)>>6);
  auto B=(p+k<n?rrow<broad>(a[p+k],n,b):zero+9)+((p+k-nd)>>6);
  for(int g=0;g<groups;g++){
   U f=(A[g]>>s)|((A[g+1]<<(63-s))<<1),h=(B[g]>>t)|((B[g+1]<<(63-t))<<1);
   after[g]=(after[g]|before[g])&f;before[g]&=h;
  }
  if((z&3)==3){U w=0;for(int g=0;g<groups;g++)w|=after[g]|before[g];if(!w){memset(alive,0,groups*8);return 0;}}
 }
 int sum=0;for(int g=0;g<groups;g++){alive[g]=after[g]|before[g];sum+=popcount(alive[g]);}return sum;
}
template<auto mask,auto broad> static bool solve(const char*a,const char*b,int n){
 int k=(n+1)/2,h=n/2;auto x=AA+64;auto y=store+600;
 for(int i=0;i<n;i++){x[i]=unsigned(a[i])+126;y[i]=b[i];}
 memset(AA,200,64);memset(x+n,200,64);memset(y+n,0,570);if(around<mask>(x,y,n,k,h))return true;
 if(n<=12){for(int j=0;j<=n;j++)if(j!=h&&around<mask>(x,y,n,k,j))return true;return false;}
 // A dominant universal letter needs no test at interior positions. Probe actual nontrivial residues first.
 if(n>=80){int bv=0,bc=0,swapit=0;
  for(int t=0;t<2;t++){auto s=t?b:a;int c0=s[h],c1=s[n/5],u=0,v=0;
   for(int z=0;z<16;z++){int c=s[((2*z+1)*n)>>5];u+=c==c0;v+=c==c1;}if(v>u){u=v;c0=c1;}if(u>bv){bv=u;bc=c0;swapit=t;}}
  if(bv>=12){const char *pat=swapit?b:a,*tar=swapit?a:b;bool all=true;
   for(int i=0;i<n;i+=64){int m=min(64,n-i);if((broad(bc,(const unsigned char*)tar+i)&(~U(0)>>(64-m)))!=(~U(0)>>(64-m))){all=false;break;}}
   if(all){int idx[516],z=0;
    for(int p=0;p<k;p++)if(pat[p]!=bc||(p+k<n&&pat[p+k]!=bc))idx[z++]=p;
    if(!z)return true;
    if(swapit)memcpy(y,a,n);
    cached=0;int nd=n-k,ng=(2*nd+64)/64;U live[18];for(int g=0;g<ng;g++)live[g]=between(-nd,nd,64*g-nd);
    int pr[24],ct=min(z,24);for(int i=0;i<ct;i++)pr[i]=idx[(2*i+1)*z/(2*ct)];
    int cnt=stage<broad>(pat,y,n,pr,ct,live,ng);if(cnt>72&&ct<z)cnt=stage<broad>(pat,y,n,idx,z,live,ng);
    if(!cnt)return false;
    if(swapit)memcpy(y,b,n);
    for(int g=0;g<ng;g++){U q=live[g];while(q){int d=64*g-nd+countr_zero(q);q&=q-1;if(around<mask>(x,y,n,k,h+(swapit?-d:d)))return true;}}
    return false;
   }
  }
 }
 // Even and odd n satisfy n<=2k. A length-k window uses exactly one representative of each residue.
 constexpr int BINS=16;int len=0;
 for(int v=0;v<BINS;v++){int p=(2*v+1)*k/(BINS*2);if(len==0||which[len-1]!=p)which[len++]=p;}
 U alive[18];int nd=n-k,groups=(2*nd+64)/64,sum=0;
 for(int g=0;g<groups;g++){int m=min(64,2*nd+1-64*g);alive[g]=~U(0)>>(64-m);}
 cached=0;sum=stage<broad>(a,y,n,which,len,alive,groups);
 if(!sum)return false;
 auto check=[&](){for(int g=0;g<groups;g++){U q=alive[g];while(q){int j=h+64*g-nd+countr_zero(q);q&=q-1;if(around<mask>(x,y,n,k,j))return true;}}return false;};
 if(sum<=64)return check();
 // Try geometric extremes: they certify a complete half, or can rule it out in one word.
 if(around<mask>(x,y,n,k,h-nd)||around<mask>(x,y,n,k,h+nd))return true;
 // Dense survivors: keep the most selective left and right observations in disjoint residue buckets.
 int hs[2][28]={},sc[2][28]={},sel[2][64],sz[2]={},val[2]={};
 for(int i=0;i<64;i++){int p=((2*i+1)*n)>>7;hs[0][a[p]-'a'+1]++;hs[1][b[p]-'a'+1]++;}
 int best=0,cc=0;for(int c=1;c<26;c++){int z=min(hs[0][c]+hs[0][c+1],hs[1][c]+hs[1][c+1]);if(z>best){best=z;cc=c+'a'-1;}}
 if(best>=56){
  int idx[2][516],zs[2]={},gap[2]={};
  for(int t=0;t<2;t++){auto s=t?b:a;int last=-1;for(int i=0;i<n;i++)if(unsigned(s[i]-cc)>1){gap[t]=max(gap[t],i-last-1);last=i;}gap[t]=max(gap[t],n-1-last);
   for(int p=0;p<k;p++)if(unsigned(s[p]-cc)>1||(p+k<n&&unsigned(s[p+k]-cc)>1))idx[t][zs[t]++]=p;}
  if(min(gap[0],gap[1])>=k)return true;
  for(int orient=0;orient<2;orient++)if(zs[orient]&&zs[orient]<=140){
   U live[18];const char *pat=orient?b:a,*tar=orient?a:b;
   if(orient){cached=0;memcpy(y,tar,n);for(int g=0;g<groups;g++)live[g]=between(-nd,nd,64*g-nd);}
   else memcpy(live,alive,8*groups);
   int cnt=stage<broad>(pat,y,n,idx[orient],zs[orient],live,groups);if(!cnt)return false;
   if(orient){cached=0;memcpy(y,b,n);U recon[18]={};
    for(int g=0;g<groups;g++){U q=live[g];while(q){int t=2*nd-64*g-countr_zero(q);q&=q-1;recon[t/64]|=U(1)<<(t&63);}}
    cnt=0;for(int g=0;g<groups;g++){alive[g]&=recon[g];cnt+=popcount(alive[g]);}
   }else memcpy(alive,live,8*groups);
   if(cnt<=96)return check();
  }
 }
 for(int t=0;t<2;t++)for(int c=1;c<=26;c++)sc[t][c]=hs[t^1][c-1]+hs[t^1][c]+hs[t^1][c+1];
 for(int t=0;t<2;t++){const char*s=t?b:a;
  for(int v=0;v<12;v++){int l=k*v/12,r=k*(v+1)/12;if(l==r)continue;
   int i0=l,i1=l,c0=65,c1=65;
   for(int q=0;q<7;q++){int p=l+(2*q+1)*(r-l)/14;int e=sc[t][s[p]-'a'+1],f=p+k<n?sc[t][s[p+k]-'a'+1]:0;
    if(e<c0){c0=e;i0=p;}if(f<c1){c1=f;i1=p;}}
   val[t]+=128-c0-c1;if(i0>i1)swap(i0,i1);sel[t][sz[t]++]=i0;if(i0!=i1)sel[t][sz[t]++]=i1;
  }
 }
 int t=val[1]>val[0];len=sz[t];memcpy(which,sel[t],len*sizeof(int));
 if(t){cached=0;swap(a,b);for(int i=0;i<n;i++){x[i]=unsigned(a[i])+126;y[i]=b[i];}
  for(int g=0;g<groups;g++)alive[g]=between(-nd,nd,64*g-nd);}
 sum=stage<broad>(a,y,n,which,len,alive,groups);
 if(!sum)return false;if(sum<=96)return check();
 if constexpr(endian::native==endian::big)return check();else return dense<mask,broad>(a,b,n,x,y,alive,groups);
}
#include <unistd.h>
static unsigned char ib[131072];static int ip=0,il=0;
static inline bool more(){if(ip<il)return true;ip=0;il=read(0,ib,sizeof(ib));return il>0;}
static inline void ws(){while(more()&&ib[ip]<=32)ip++;}
static inline int number(){ws();int n=0;while(more()&&ib[ip]>32)n=n*10+ib[ip++]-48;return n;}
static inline void word(char*s,int n){ws();while(n){if(!more())exit(1);int m=min(n,il-ip);memcpy(s,ib+ip,m);s+=m;ip+=m;n-=m;}}
int main(){
 int t=number();
#ifdef __x86_64__
 bool fast=__builtin_cpu_supports("avx512bw");
#ifdef PORTABLE
 fast=false;
#endif
#endif
 while(t--){int n=number();word(line1,n);word(line2,n);bool r;
#ifdef __x86_64__
 if(fast)r=solve<wide,broadw>(line1,line2,n);else
#endif
 r=solve<portable,broadp>(line1,line2,n);puts(r?"POSITIVE":"NEGATIVE");}
}
