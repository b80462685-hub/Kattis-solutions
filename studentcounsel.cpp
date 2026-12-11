#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <unistd.h>
#include <sys/mman.h>
using namespace std;
constexpr int N=200000;
int L[2][N+1],R[2][N+1],n[2],sumlen[2];
alignas(64) char input0[262144],output[120000],pairs2[200],quad[40016];
char *p,*endin,*op;bool closed;
void more(){
 size_t u=endin-p;if(u)memmove(input0,p,u);ssize_t a=read(0,input0+u,sizeof(input0)-u);if(a<0)exit(1);closed=!a;p=input0;endin=p+u+a;
}
void input(){
 off_t length=lseek(0,0,SEEK_END);
 if(length>0){void *a=mmap(0,length,PROT_READ,MAP_PRIVATE,0,0);
  if(a!=MAP_FAILED){p=(char*)a;endin=p+length;closed=true;return;}
  if(lseek(0,0,SEEK_SET)<0)exit(1);}
 p=endin=input0;more();
}
inline uint64_t little(const char*s){uint64_t w;memcpy(&w,s,8);
#if __BYTE_ORDER__!=__ORDER_LITTLE_ENDIAN__
 w=__builtin_bswap64(w);
#endif
 return w;
}
inline unsigned readnum(){
 if(endin-p<32&&!closed)more();
 for(;;){while(p!=endin&&(*p<'0'||*p>'9'))++p;if(p!=endin||closed)break;more();}
 unsigned x=0;
#ifndef SCALAR
 if(endin-p>=8){uint64_t w=little(p);uint64_t mark=((w-0x3030303030303030ULL)|(w+0x4646464646464646ULL))&0x8080808080808080ULL;
  int len=mark?__builtin_ctzll(mark)/8:8;if(len<8)w<<=8*(8-len);
  w=(w&0x0f0f0f0f0f0f0f0fULL)*0xa01>>8;w=(w&0x00ff00ff00ff00ffULL)*0x640001>>16;
  x=unsigned((w&0xffff0000ffffULL)*0x271000000001ULL>>32);p+=len;if(len<8)return x;}
#endif
 for(;;){while(p!=endin&&*p>='0'&&*p<='9')x=10*x+*p++-'0';if(p!=endin||closed)break;more();}return x;
}
inline char* digits(char *q,unsigned v){
 char *t=q;
 auto lead=[&](unsigned u){if(u>=100){if(u>=1000){memcpy(t,quad+4*u,4);t+=4;}else{*t++=48+u/100;memcpy(t,pairs2+2*(u%100),2);t+=2;}}else if(u>=10){memcpy(t,pairs2+2*u,2);t+=2;}else *t++=48+u;};
 if(v>=100000000){unsigned a=v/100000000,b=v%100000000;lead(a);memcpy(t,quad+4*(b/10000),4);memcpy(t+4,quad+4*(b%10000),4);return t+8;}
 if(v>=10000){lead(v/10000);memcpy(t,quad+4*(v%10000),4);return t+4;}lead(v);return t;

}
unsigned stride=0,plen=0;uint64_t prefixword;
inline void endpoint(int u,char sep){unsigned x=u>>1;
 if(x>=10000){if(x-stride>=10000){unsigned d=x/10000;stride=d*10000;char tmp[16]={};plen=digits(tmp,d)-tmp;memcpy(&prefixword,tmp,8);}
  memcpy(op,&prefixword,8);memcpy(op+plen,quad+4*(x-stride),4);op+=plen+4;
 }else op=digits(op,x);if(u&1){*op++='.';*op++='5';}*op++=sep;}
inline bool writeall(char*q,size_t z){while(z){ssize_t a=write(1,q,z);if(a<=0)return false;q+=a;z-=a;}return true;}
int ot[1600004],nt;
void render(int lo,int hi){
 op=output;
 for(int i=lo;i<hi;){int e=min(i+128,hi);unsigned a=ot[i]>>1,b=ot[e-1]>>1,q=a/10000;
  if(op-output>112000){if(!writeall(output,op-output))exit(1);op=output;}
  int parity=0;for(int j=i;j<e;++j)parity|=ot[j];
  if(a>=10000&&b/10000==q&&!(parity&1)){
   char tmp[16]={};int len=digits(tmp,q)-tmp;uint64_t w;memcpy(&w,tmp,8);int base=10000*q;
   for(int j=i;j<e;j+=2){
    int l=(ot[j]>>1)-base,r=(ot[j+1]>>1)-base;
    memcpy(op,&w,8);memcpy(op+len,quad+4*l,4);op[len+4]=' ';op+=len+5;
    memcpy(op,&w,8);memcpy(op+len,quad+4*r,4);op[len+4]='\n';op+=len+5;
   }
  }else if(a>=10000&&b<100000000&&!(parity&1)){
   char tmp[16];int len=digits(tmp,a)-tmp;
   if(digits(tmp,b)-tmp==len){
    for(int j=i;j<e;++j){unsigned x=ot[j]>>1;memcpy(op,quad+4*(x/10000)+(8-len),4);memcpy(op+len-4,quad+4*(x%10000),4);op[len]=j&1?'\n':' ';op+=len+1;}
   }else for(int j=i;j<e;++j)endpoint(ot[j],j&1?'\n':' ');
  }else if(a>=100000000&&b<1000000000&&!(parity&1)){
   for(int j=i;j<e;++j){unsigned x=ot[j]>>1;*op=48+x/100000000;memcpy(op+1,quad+4*((x/10000)%10000),4);memcpy(op+5,quad+4*(x%10000),4);op[9]=j&1?'\n':' ';op+=10;}
  }else for(int j=i;j<e;++j)endpoint(ot[j],j&1?'\n':' ');i=e;
 }
 if(!writeall(output,op-output))exit(1);
}
#ifndef SCALAR
template<int W> inline unsigned fixed_digits(const char*s,uint64_t &bad){
 constexpr int d=W<8?W:8;uint64_t w=little(s+(W-d));
 uint64_t test=(w-0x3030303030303030ULL)|(w+0x4646464646464646ULL);
 if constexpr(d<8){bad|=(test<<((8-d)*8));w<<=(8-d)*8;}else bad|=test;
 w=(w&0x0f0f0f0f0f0f0f0fULL)*0xa01>>8;w=(w&0x00ff00ff00ff00ffULL)*0x640001>>16;
 unsigned v=unsigned((w&0xffff0000ffffULL)*0x271000000001ULL>>32);
 if constexpr(W>=9){unsigned a=unsigned(s[0]-'0');if(a>=10)bad|=128;v+=a*(W==9?100000000U:1000000000U);}
 if constexpr(W==10){unsigned b=unsigned(s[1]-'0');if(b>=10)bad|=128;v+=100000000*b;}return v;
}
template<int W> inline bool fixed_group(int k,int i){
 constexpr int C=16;char*q=p;while(q<endin&&(unsigned char)*q<=32)++q;
 if(endin-q<C*(2*W+3)+8)return false;int nl=(q[2*W+1]=='\r'&&q[2*W+2]=='\n')?2:1,step=2*W+1+nl;
 uint64_t bad=0;unsigned other=0,len=0;
 for(int j=0;j<C;++j,q+=step){
  unsigned a=fixed_digits<W>(q,bad),b=fixed_digits<W>(q+W+1,bad);
  other|=((unsigned char)q[W]>32)|((unsigned char)q[2*W+1]>32);
  if(nl==2)other|=(q[2*W+2]!='\n');
  L[k][i+j]=int(2*a);R[k][i+j]=int(2*b);len+=2*(b-a);
 }
 if((bad&0x8080808080808080ULL)||other)return false;p=q;sumlen[k]+=int(len);return true;
}
#endif

int main(){
 input();n[0]=readnum();n[1]=readnum();for(int i=0;i<100;++i)pairs2[2*i]=48+i/10,pairs2[2*i+1]=48+i%10;
 for(int i=0;i<10000;++i){memcpy(quad+4*i,pairs2+2*(i/100),2);memcpy(quad+4*i+2,pairs2+2*(i%100),2);}
 for(int k=0;k<2;++k){int width=1,next=1;
  for(int j=0;j<n[k];){
#ifndef SCALAR
   if(j>=next&&j+16<=n[k]){if(endin-p<385&&!closed)more();bool ok=false;
    switch(width){case 5:ok=fixed_group<5>(k,j);break;case 6:ok=fixed_group<6>(k,j);break;
     case 7:ok=fixed_group<7>(k,j);break;case 8:ok=fixed_group<8>(k,j);break;case 9:ok=fixed_group<9>(k,j);break;}
    if(ok){j+=16;continue;}next=j+32;
   }
#endif
   int l=2*readnum(),r=2*readnum();L[k][j]=l;R[k][j]=r;sumlen[k]+=r-l;++j;
   unsigned x=r>>1;width=x<10000?4:x<100000?5:x<1000000?6:x<10000000?7:x<100000000?8:x<1000000000?9:10;
  }
 }
 int overlap=0,cps=1,pa[1600]={},pb[1600]={},ps[1600]={};
 auto intersect=[&](int need){int z=need?int(lower_bound(ps,ps+cps,need)-ps-1):0,c=ps[z],steps=0,a=pa[z],b=pb[z];
   while(a<n[0]&&b<n[1]){int l=max(L[0][a],L[1][b]),r=min(R[0][a],R[1][b]),d=max(0,r-l);
    if(need&&d>=need-c)return l+(need-c);c+=d;int x=R[0][a],y=R[1][b];a+=x<=y;b+=y<=x;
    if(!need&&++steps==256){pa[cps]=a;pb[cps]=b;ps[cps++]=c;steps=0;}
   }return c;};
 overlap=intersect(0);
 int T=min({sumlen[0],sumlen[1],int(((long long)sumlen[0]+sumlen[1]-overlap)/2)});
 int take=max(0,T-(sumlen[0]-overlap)),cut=(take==0?0:take==overlap?2000000001:intersect(take));
 op=output+32;int counts[2]={};
 for(int k=0;k<2;++k){
  int o=1-k,b=0,remaining=T;
  auto keep=[&](int l,int r){if(l>=r||!remaining)return;int v=min(remaining,r-l);remaining-=v;ot[nt++]=l;ot[nt++]=l+v;++counts[k];};
  for(int i=0;i<n[k]&&remaining;++i){int l=L[k][i],r=R[k][i],bl=k?0:cut,br=k?cut:2000000001;
   if(r<=bl||l>=br){keep(l,r);continue;}
   while(b<n[o]&&R[o][b]<=l)++b;
   for(int j=b;j<n[o]&&L[o][j]<r&&L[o][j]<br&&l<r&&remaining;++j){int a=max(bl,L[o][j]),v=min(br,R[o][j]);if(v<=l||a>=r||v<=a)continue;keep(l,min(r,a));l=max(l,v);}
   keep(l,r);
  }
 }
 char header[32],*q=digits(header,counts[0]);*q++=' ';q=digits(q,counts[1]);*q++='\n';if(!writeall(header,q-header))return 1;render(0,counts[0]*2);render(counts[0]*2,nt);return 0;
}
