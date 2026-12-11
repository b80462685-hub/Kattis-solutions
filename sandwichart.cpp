#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <sys/mman.h>
#include <unistd.h>
using namespace std;
const int U=1000000;
unsigned state[U],work[U],old[U/2+1]; // two low flags and encoded outgoing list
int items[U],endg[U],dest[U/2+1];
char raw[8<<20],*p,*last;
void input(){
 off_t z=lseek(0,0,SEEK_END);
 if(z>0){void*f=mmap(nullptr,z,PROT_READ,MAP_PRIVATE,0,0);
  if(f!=MAP_FAILED){p=(char*)f;last=p+z;return;}lseek(0,0,SEEK_SET);}
 p=raw;size_t cap=sizeof raw,n=0;
 for(;;){if(n==cap){char*f=(char*)malloc(cap*2);if(!f)exit(1);memcpy(f,p,n);if(p!=raw)free(p);p=f;cap*=2;}
 ssize_t k=read(0,p+n,cap-n);if(k<0)exit(1);if(k==0)break;n+=k;}last=p+n;
}
inline unsigned num(){
 while(p<last&&(unsigned char)*p<=32)++p;if(*p=='+')++p;
#ifndef SIMPLE
 if(last-p>=7&&p[5]>='0'&&p[5]<='9'&&(unsigned char)p[6]<=32&&p[1]>='0'&&p[2]>='0'&&p[3]>='0'&&p[4]>='0'){
  unsigned w;memcpy(&w,p,4);
#if __BYTE_ORDER__!=__ORDER_LITTLE_ENDIAN__
  w=__builtin_bswap32(w);
#endif
  w=(w&0x0f0f0f0fU)*2561u>>8;
  unsigned v=((w&255)*100+(w>>16&255))*100+(p[4]-'0')*10+(p[5]-'0');p+=7;return v;}
#endif
 unsigned v=0;while(p<last&&unsigned(*p-'0')<=9)v=v*10+*p++-'0';return v;
}
bool solve(){
 int n=num(),g=num(),d=num(),m=num(),ng=0,sz=0,largest=0;
 if(n>m)return false;
 for(int i=0;i<n;++i){int a=num();state[a]=1;}
 for(int i=0;i<g;++i){
  int k=num(),cnt=0;
  for(int j=0;j<k;++j){int a=num();items[sz+j]=a;cnt+=state[a]&1;}
  if(cnt!=n)continue;
  for(int j=sz;j<sz+k;++j)state[items[j]]|=2;
  sz+=k;endg[++ng]=sz;largest=max(largest,k);
 }
 if(!ng)return false;
 m=min(m,largest);int ne=0,qn=0,top=0;bool closed=true;constexpr unsigned many=1u<<31;
 for(int i=0;i<d;++i){
  int a=num(),b=num();unsigned s=state[a],t=state[b];
  if(!(s&2)||(t&1))continue;
  if(!(t&2))closed=false;
  if(s&1){if(!(t&2)||++qn>m-n)return false;state[b]=t|1;if(t>=4)work[top++]=t&~3u;}
  else if(s<4)state[a]=s+(b*4);
  else {++ne;dest[ne]=b;old[ne]=s&~3u;state[a]=many+(ne*4)+(s&3);}
 }
 if(!qn||(ng==1&&closed&&largest<=m))return true;
 while(top){unsigned h=work[--top];while(h){
  int b;if(h&many){unsigned e=(h^many)/4;b=dest[e];work[top++]=old[e];}
  else b=h/4;
  unsigned t=state[b];if(t&1)break;if(!(t&2)||++qn>m-n)return false;
  state[b]=t|1;h=t&~3u;
 }}
 if(ng==1)return true;
 for(int h=0;h<ng;++h)if(endg[h+1]-endg[h]>=n+qn){int cnt=0;
  for(int j=endg[h];j<endg[h+1];++j)cnt+=state[items[j]]&1;
  if(cnt==n+qn)return true;}
 return false;
}
int main(){input();puts(solve()?"masterpiece":"disaster");}
