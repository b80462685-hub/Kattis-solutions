#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include <charconv>
#include <cstring>
using namespace std;
using U=uint64_t;
constexpr int N=200005,S=15,D=1<<12;
constexpr U MAX=10000000000ULL;
static U key[N],tmp[N],endp[N],gr[N+1],answer[N];
constexpr U CUT=1ULL<<31;constexpr unsigned BS=(1u<<18)-(1u<<16),NB=(MAX>>S)+BS+3;
static unsigned st[NB],hist[D];
static inline unsigned bucket(U x){return x<CUT?x>>13:BS+(x>>S);}
constexpr U ten[]={1,10,100,1000,10000,100000,1000000,10000000,100000000,1000000000,10000000000ULL,100000000000ULL};static U mx;
static int q,ne;
static unsigned char *p;static char ob[1<<16];static int op;
static void input(){size_t cap=4u<<20,used=0;p=(unsigned char*)malloc(cap+64);
 while(true){used+=fread(p+used,1,cap-used,stdin);if(used<cap)break;cap*=2;p=(unsigned char*)realloc(p,cap+64);}memset(p+used,0,64);}
static U num(){while(*p<=32)p++;U x=0;while(*p>32)x=x*10+*p++-'0';return x;}
static void emit(U x){if(op+24>int(sizeof ob)){fwrite(ob,1,op,stdout);op=0;}op=to_chars(ob+op,ob+sizeof ob,x).ptr-ob;ob[op++]='\n';}
static void radix(){U *a=key,*b=tmp;for(int z=18;z<54;z+=12){
 memset(hist,0,sizeof hist);for(int i=0;i<ne;i++)hist[(a[i]>>z)&(D-1)]++;
 unsigned s=0;for(auto& x:hist){unsigned v=x;x=s;s+=v;}
 for(int i=0;i<ne;i++){U x=a[i];b[hist[(x>>z)&(D-1)]++]=x;}swap(a,b);}
 if(a!=key)memcpy(key,a,ne*sizeof(U));
}
static unsigned shortflag;static unsigned smallwt[4100000];static U bigwt[4100000],bins[NB];
static unsigned off[11],lg[100001],hiidx[100000],loidx[11][100000];
static void tables(){
 unsigned end=0;
 for(unsigned i=1;i<=100000;i++)lg[i]=lg[i/10]+1;
 for(int d=1;d<=10;d++){
  int k=(d+1)/2;unsigned w[11],stride=1;
  for(int a=k-1;a>=0;a--){w[a]=w[d-1-a]=stride;stride*=((a==d/2&&d%2)?10:19);}
  off[d]=end;end+=stride;
  unsigned part[2][10]{};
  for(int h=0;h<2;h++)for(int a=0;a<5&&a+5*h<d;a++)part[h][a]=w[a+5*h];
  unsigned upto=d<5?ten[d]:100000;
  unsigned shortpart[100];for(unsigned z=0;z<100;z++)shortpart[z]=(z%10)*part[0][0]+(z/10)*part[0][1];
  for(unsigned i=0;i<upto;i+=100){unsigned h=i/100,base=(h%10)*part[0][2]+(h/10%10)*part[0][3]+(h/100)*part[0][4];
   for(unsigned z=0;z<min(100u,upto-i);z++)loidx[d][i+z]=base+shortpart[z];}
  if(d>5){
   unsigned hi=ten[d-5];for(unsigned z=0;z<100;z++)shortpart[z]=(z%10)*part[1][0]+(z/10)*part[1][1];
   for(unsigned i=(ten[d-6]/100)*100;i<hi;i+=100){unsigned h=i/100,base=off[d]+(h%10)*part[1][2]+(h/10%10)*part[1][3]+(h/100)*part[1][4];
    for(unsigned z=max(0,int(ten[d-6])-int(i));z<min(100u,hi-i);z++)hiidx[i+z]=base+shortpart[z];}
  }
 }
}
template<bool Big>static inline auto getwt(){if constexpr(Big)return bigwt;else return smallwt;}
template<int L,bool Stop,bool Big> __attribute__((always_inline)) static inline void node(U x,unsigned w,unsigned id){
 auto wt=getwt<Big>();unsigned bucketid=L<=9?unsigned(x>>13):bucket(x);U f=U(w)+wt[id],z=bins[bucketid];unsigned l0=x&32767,i=(z>>45)&262143;
 unsigned u=(unsigned(z)&32767)<l0;u+=((z>>15)&32767)<l0;u+=((z>>30)&32767)<l0;
 i+=u;if(z>>63&&u==3){unsigned e=st[bucketid];while(i<e){unsigned m=(i+e)/2;if(endp[m]<x)i=m+1;else e=m;}}
 gr[i]+=f;
 if constexpr(!Stop){
  unsigned h=x/100000,l=x-h*100000ULL,idx;
  if constexpr(L>=6)idx=hiidx[h]+loidx[L==10?10:(L+(x>=ten[L]))][l];
  else idx=h?hiidx[h]+loidx[5+lg[h]][l]:off[lg[l]]+loidx[lg[l]][l];
  if constexpr(Big)wt[idx]+=f;else{U s=wt[idx]+f;wt[idx]=s;if(s>>32)shortflag=1;}
 }
}
template<int L,int I,bool Stop,bool Big> void gen(U v,unsigned w,unsigned id){
 if constexpr(I==L/2){if constexpr(L%2){U a=2*ten[I];unsigned end=v+9*a<=mx?10:1+(mx-v)/a;
 #pragma GCC unroll 4
 for(unsigned c=(L==1);c<end;c++)node<L,Stop,Big>(v+c*a,w,off[L]+id*10+c);}
 else node<L,Stop,Big>(v,w,off[L]+id);}
 else{U a=ten[L-1-I]+ten[I];int t=(I==0),end=v+18*a<=mx?19:1+(mx-v)/a;U x=v+t*a;for(;t<end;t++,x+=a){unsigned f=(t<10?t+(I!=0):19-t);if constexpr(L==10&&I==0){if(t>=5){gen<L,I+1,true,Big>(x,w*f,id*19+t);continue;}}gen<L,I+1,Stop,Big>(x,w*f,id*19+t);}}
}
template<int L,bool Big>void lengths(){gen<L,0,false,Big>(0,1,0);if constexpr(L<10)lengths<L+1,Big>();}
int main(){input();q=num();ne=2*q;for(int i=0;i<ne;i++){U x=num()-(i%2==0);key[i]=x<<18|i;mx=max(mx,x);}
 radix();for(int i=0;i<ne;i++)endp[i]=key[i]>>18;
 unsigned j=0,last=0;
 while(j<unsigned(ne)){
  unsigned b=bucket(endp[j]),i=j;
  fill(bins+last,bins+b,(U(i)<<45)|((1ULL<<45)-1));
  U upper=(b<(1u<<18))?(U(b+1)<<13):(U(b-BS+1)<<S);
  while(j<unsigned(ne)&&endp[j]<upper)j++;
  U z=U(i)<<45;for(unsigned k=0;k<3;k++)z|=U(i+k<j?(endp[i+k]&32767):32767)<<(15*k);
  if(j-i>3){z|=1ULL<<63;st[b]=j;}bins[b]=z;last=b+1;
 }

 tables();
#ifdef SAN_FORCE_WIDE
 lengths<1,true>();
#else
 lengths<1,false>();if(shortflag){memset(gr,0,sizeof gr);lengths<1,true>();}
#endif
 U sum=0;for(int i=0;i<ne;i++){sum+=gr[i];answer[key[i]&((1<<18)-1)]=sum+endp[i];}
 for(int i=0;i<ne;i+=2)emit(answer[i+1]-answer[i]);fwrite(ob,1,op,stdout);
}
