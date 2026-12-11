#include <cstdio>
#include <cstdint>
#include <algorithm>
#include <numeric>
#include <bit>
#include <cstring>
#include <charconv>
using namespace std;
using U=uint64_t;
const int M=218;
static unsigned char ib[(1<<16)+8];static int pos,endp;
inline void refill(){int left=endp-pos;memmove(ib,ib+pos,left);pos=0;endp=left+fread(ib+left,1,(1<<16)-left,stdin);memset(ib+endp,0,8);}
inline void skip(){for(;;){if(pos==endp)refill();if(ib[pos]>32)break;pos++;}}
inline int number(){skip();int x=0;do{x=x*10+ib[pos++]-'0';if(pos==endp)refill();}while(ib[pos]>32);return x;}
inline const unsigned char *line(int w){skip();if(endp-pos<w)refill();const unsigned char*p=ib+pos;pos+=w;return p;}
static char ob[1<<17];static int op;
static void emit(int p,int q){int g=gcd(p,q);p/=g;q/=g;if(op+22>=int(sizeof ob)){fwrite(ob,1,op,stdout);op=0;}auto x=to_chars(ob+op,ob+op+12,p);*x.ptr++='/';auto y=to_chars(x.ptr,x.ptr+10,q);*y.ptr++='\n';op=y.ptr-ob;}
static int l[2][M],r[2][M],il[2][M],ir[2][M];
static int bestP,bestQ;
inline void record(int u,int v){
 int hi=max(u,v),lo=min(u,v);
 if(hi*bestQ>lo*bestP){bestP=hi;bestQ=lo;}
}
// Second differences of the overlap of two integer intervals.
inline void mark(unsigned *s,int a,int b,int c,int d,unsigned v){s[a-d]+=v;s[b+1-d]-=v;s[a+1-c]-=v;s[b+2-c]+=v;}
static void compare_rows(int a,int b,int h,int w,int h2,int w2){
 unsigned u[M*2+3];int width=w+w2-1;
 for(int dy=(a==b?0:1-h2);dy<h;dy++){
  memset(u,0,(width+2)*sizeof(unsigned));unsigned *p=u+w2-1;
  for(int j=max(0,-dy),z=min(h2,h-dy);j<z;j++){int i=j+dy;
   int A=l[a][i],B=r[a][i],C=l[b][j],D=r[b][j];
   int E=il[a][i],F=ir[a][i],G=il[b][j],H=ir[b][j];
   mark(p,A,B,C,D,65537);
   if(E<=F)mark(p,E,F,C,D,-1u);
   if(G<=H)mark(p,A,B,G,H,-65536u);
  }
  unsigned du=0,x=0;
  for(int j=0;j<width;j++){du+=u[j];x+=du;record(x&65535,x>>16);}
 }
}
U transpose8(U x){
 U a=(x^(x>>7))&0x00aa00aa00aa00aaULL;x^=a^(a<<7);a=(x^(x>>14))&0x0000cccc0000ccccULL;x^=a^(a<<14);a=(x^(x>>28))&0x00000000f0f0f0f0ULL;return x^a^(a<<28);
}
constexpr U col0=0x0101010101010101ULL;
inline U norm(U x){int c=countr_zero(x)/8; x>>=c*8;U t=x|(x>>32);t|=t>>16;t|=t>>8;return x>>countr_zero((unsigned char)t);}
inline U inside(U x){U t=x&((x>>1)&~(col0<<7))&((x<<1)&~col0);return t&(t>>8)&(t<<8);}
inline U rot(U x){return norm(__builtin_bswap64(transpose8(x)));}
static U keys[1<<17];
static unsigned val[1<<17];
// At most ten columns: an entire row-correlation is a product in base 128.
using V=__uint128_t;
static U g[11],body[2][11],border[2][11],rb[2][11],ri[2][11];
void prepPacked(int z,int h,int w){
 for(int i=0;i<h;i++){int a=l[z][i],b=r[z][i]+1,c=il[z][i],d=ir[z][i]+1;
  body[z][i]=g[b]-g[a];rb[z][i]=g[w-a]-g[w-b];border[z][i]=body[z][i]-(c<d?g[d]-g[c]:0);ri[z][i]=rb[z][i]-(c<d?g[w-c]-g[w-d]:0);
 }
}
// Compare four separated base-128 coefficients at once, in each parity.
inline void swarcheck(U x,U y){
 constexpr int B=7;
 constexpr U unit=U(1)+(U(1)<<(2*B))+(U(1)<<(4*B))+(U(1)<<(6*B));
 constexpr U mask=unit*((U(1)<<B)-1),flag=unit<<(2*B-1);
 for(int j=0;j<2;j++,x>>=B,y>>=B){
  U u=x&mask,v=y&mask;
  if(bestP>80){for(int i=0;i<4;i++){record((u>>(i*2*B))&127,(v>>(i*2*B))&127);}continue;}
  U m=((flag-unit+u*bestQ-v*bestP)|(flag-unit+v*bestQ-u*bestP))&flag;
  while(m){int i=countr_zero(m)-(2*B-1);record((u>>i)&((1<<B)-1),(v>>i)&((1<<B)-1));m&=m-1;}
 }
}
void mulcompare(int a,int b,int h,int w,int h2,int w2){
 for(int dy=(a==b?0:1-h2);dy<h;dy++){
  V x=0,y=0;for(int j=max(0,-dy),z=min(h2,h-dy);j<z;j++){int i=j+dy;
   x+=(V)border[a][i]*rb[b][j];y+=(V)body[a][i]*ri[b][j];}
  for(int s=0;s<w+w2-1;s+=8,x>>=56,y>>=56)swarcheck((U)x,(U)y);
 }
}
int main(){
 int T=number();for(int i=1;i<=10;i++)g[i]=(g[i-1]<<7)|1;
 while(T--){int H=number(),W=number(),h=0,w=0;U key=0;unsigned slot=0;bool sm=H<=8&&W<=8;
  bestP=bestQ=1;
  if(sm){
   int mask=(1u<<W)-1;U bits=0;for(int y=0;y<H;y++){U row;memcpy(&row,line(W),8);
    if constexpr(endian::native==endian::big)row=__builtin_bswap64(row);
    unsigned v=((row&col0)*0x0102040810204080ULL)>>56;bits|=U(v&mask)<<(8*y);}
   key=norm(bits);U i=inside(key);if(!i){emit(1,1);continue;}
   slot=(key*0x9e3779b97f4a7c15ULL)>>(64-17);
   for(int probe=0;probe<4&&keys[slot]&&keys[slot]!=key;probe++)slot=(slot+1)&131071;
   if(keys[slot]==key){emit(val[slot]>>16,val[slot]&65535);continue;}
   U b=rot(key);h=(bit_width(key)+7)/8;w=(bit_width(b)+7)/8;
   for(int z=0;z<2;z++){U m=z?b:key;for(int y=0;m;y++,m>>=8){unsigned k=m&255;l[z][y]=countr_zero(k);r[z][y]=bit_width(k)-1;}}
  }else{
   int x0=W,x1=-1,y0=H,y1=-1;
   for(int y=0;y<H;y++){const unsigned char *p=line(W);int a=0,b=W-1;while(a<W&&p[a]=='.')a++;
    if(a==W)continue;while(p[b]=='.')b--;l[0][y]=a;r[0][y]=b;x0=min(x0,a);x1=max(x1,b);y0=min(y,y0);y1=y;}
   h=y1-y0+1;w=x1-x0+1;if(h<3||w<3){emit(1,1);continue;}
   for(int y=0;y<h;y++){l[0][y]=l[0][y+y0]-x0;r[0][y]=r[0][y+y0]-x0;}
   for(int rev=0;rev<2;rev++){int lo=w,hi=-1;for(int i=0;i<h;i++){int y=rev?h-1-i:i,a=l[0][y],b=r[0][y];
    int *out=rev?l[1]:r[1];if(hi<lo){lo=a;hi=a-1;}while(lo>a)out[--lo]=h-1-y;while(hi<b)out[++hi]=h-1-y;}}
  }
  int any=0;for(int z=0;z<2;z++){int sz=z?w:h;
   for(int y=0;y<sz;y++){int L=1,R=0;if(y&&y+1<sz){L=1+max({l[z][y-1],l[z][y],l[z][y+1]});R=-1+min({r[z][y-1],r[z][y],r[z][y+1]});}il[z][y]=L;ir[z][y]=R;any|=L<=R;}}
  if(any){bool central=true,quarter=h==w;for(int y=0;y<h;y++){central&=l[0][y]+r[0][h-1-y]==w-1;if(quarter)quarter=l[0][y]==l[1][y]&&r[0][y]==r[1][y];}
   if(h<=10&&w<=10){prepPacked(0,h,w);prepPacked(1,w,h);
    if(!central)mulcompare(0,0,h,w,h,w);if(!quarter)mulcompare(0,1,h,w,w,h);
   }else{if(!central)compare_rows(0,0,h,w,h,w);if(!quarter)compare_rows(0,1,h,w,w,h);}
  }
  if(sm){keys[slot]=key;val[slot]=(bestP<<16)|bestQ;
  }emit(bestP,bestQ);
 }
 fwrite(ob,1,op,stdout);
}
