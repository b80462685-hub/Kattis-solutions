#include <cstdio>
#include <cstdint>
#include <algorithm>
#include <bit>
#include <cstring>
#include <unistd.h>
#include <sys/mman.h>
using namespace std;
using U=uint32_t;using V=uint64_t;constexpr int N=200005,S=3200;
static unsigned char ib[3800064],*p;
static void input(){
 auto at=lseek(0,0,SEEK_CUR);if(at>=0){auto e=lseek(0,0,SEEK_END);if(e>at){size_t page=sysconf(_SC_PAGESIZE),n=e,z=(n+page-1)/page*page;auto q=mmap(0,z+page,PROT_READ,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);if(q!=MAP_FAILED){if(mmap(q,n,PROT_READ,MAP_PRIVATE|MAP_FIXED,0,0)!=MAP_FAILED){p=(unsigned char*)q+at;return;}munmap(q,z+page);}}lseek(0,at,SEEK_SET);}
 size_t cap=sizeof ib-64,n=0;p=ib;
 for(;;){if(n==cap){auto q=new unsigned char[cap*2+64];memcpy(q,p,n);if(p!=ib)delete[]p;p=q;cap*=2;}auto r=read(0,p+n,cap-n);if(r<=0)break;n+=r;}memset(p+n,0,64);
}
inline U digits(V v){v=(v&0x0f0f0f0f0f0f0f0full)*2561>>8;v=(v&0x00ff00ff00ff00ffull)*6553601>>16;return ((v&0xffff0000ffffull)*42949672960001ull)>>32;}
inline U num(){while(*p<=32)++p;p+=*p=='+';
#ifdef SCALAR
 constexpr bool simple=true;
#else
 constexpr bool simple=endian::native!=endian::little;
#endif
 if constexpr(simple){U x=0;while(*p>32)x=x*10+*p++-'0';return x;}
 V v;memcpy(&v,p,8);V w=(~v)&0x1010101010101010ull;U x;
 if(w){int k=countr_zero(w)/8;x=digits(v<<((8-k)*8));p+=k;}else{x=digits(v);p+=8;while(*p>32)x=x*10+*p++-'0';}return x;}
constexpr int MAX=210100;
static U val[N],P[MAX],sz[MAX],stub[MAX],macro[MAX],above[MAX],component[MAX],supply[MAX],offset[MAX],used[MAX],who[MAX],back[MAX],joint[MAX],tot[MAX];
static V bit[MAX],path[MAX],spine[MAX],live[MAX];
static V ord[N],tmp[N];static U cnt[3][1024];
// Remove size-64 pivots and branch LCAs of pivots. Every remaining
// component fits a word, and supports at most one upward connector spine.
static void layout(int first,int last){
 while(true){int end=last;
  for(int i=last;i>=first;--i){int j=P[i];++sz[i];if(sz[i]>=64||stub[i]>=2)macro[i]=1;
   if(j){if(!macro[i])sz[j]+=sz[i];stub[j]+=macro[i]||stub[i];}}
  for(int i=first;i<=last;++i)if(macro[i]){macro[i]=++end;back[end]=i;}
  for(int i=first;i<=last;++i){int j=P[i];U h=macro[j]?macro[j]:above[j];above[i]=h;
   if(macro[i]){P[macro[i]]=h;component[i]=i;bit[i]=path[i]=1;used[i]=1;supply[i]=macro[i];spine[i]=1;
    if(j&&!macro[j]){U c=component[j];supply[c]=macro[i];spine[c]=path[j];joint[macro[i]]=j;}}
   else{U c=component[i]=(!j||macro[j])?i:component[j];bit[i]=V(1)<<used[c]++;path[i]=bit[i]|(c==U(i)?0:path[j]);}}
  if(first>1){int off=first;for(int i=first;i<=last;++i)if(used[i]){offset[i]=off;off+=used[i];}
   for(int i=first;i<=last;++i)who[offset[component[i]]+countr_zero(bit[i])]=i;}
  if(end==last)break;
  first=last+1;last=end;
 }
}
static inline void add(U i){while(i){U c=component[i];V b=bit[i];live[c]|=b;
 if(!(spine[c]&b))break;
 i=supply[c];if(tot[i]++)break;}}
static inline void removeBit(U c,V b){while(true){live[c]^=b;if(!(spine[c]&b))break;
 U i=supply[c];if(--tot[i])break;c=component[i];b=bit[i];}}
// A marked macro represents its own mark, if any, otherwise the deepest
// marked vertex on the interior of its connector to its macro parent.
static inline int take(U j,int n){
 while(j){U c=component[j];V z=path[j]&live[c];if(!z){j=macro[j]?macro[j]:above[j];continue;}
  int h=63-countl_zero(z);if(j<=U(n)){removeBit(c,V(1)<<h);return 1;}
  U k=who[offset[c]+h];
  for(;;){U x=back[k];c=component[x];V b=bit[x];
   if(!(live[c]&b)){x=joint[k];c=component[x];z=path[x]&live[c];h=63-countl_zero(z);b=V(1)<<h;if(x>U(n))x=who[offset[c]+h];}
   if(x<=U(n)){removeBit(c,b);return 1;}k=x;
  }
 }return 0;
}
static V *order(int n){V *a=ord,*b=tmp;for(int j=0;j<3;++j){U k=0;int distinct=0;for(U &c:cnt[j]){U v=c;c=k;k+=v;distinct+=v!=0;}if(distinct<2)continue;
 for(int i=0;i<n;++i){V z=a[i];b[cnt[j][(z>>(20+10*j))&1023]++]=z;}swap(a,b);}return a;}
static V line[S],summary[64],top;
inline void flip(U t){int w=t>>6,s=w>>6;V q=line[w];line[w]^=1ull<<(t&63);
 if(!q||!line[w]){V u=summary[s];summary[s]^=1ull<<(w&63);if(!u||!summary[s])top^=1ull<<s;}}
inline int hi(V x){return 63-countl_zero(x);}
inline V below(int k){return (V(1)<<k)-1;}
// Last marked position <= t, or -1, in fixed-depth word hierarchy.
inline int pred(U t){int w=t>>6,s=w>>6;V x=line[w]&(~V(0)>>(63-(t&63)));if(x)return w*64+hi(x);
 x=summary[s]&below(w&63);if(!x){x=top&below(s);if(!x)return -1;s=hi(x);x=summary[s];}w=s*64+hi(x);return w*64+hi(line[w]);}
static U rawp[N],smallest[N],greatest[N],nearest[N],start[N],dep[N],score[N],ds[N];
static inline U findleft(U x){while(ds[x]!=x)x=ds[x]=ds[ds[x]];return x;}
int main(){input();int n=num(),leaves=n;bool down=true,up=true;smallest[0]=~0u;
 for(int i=1;i<=n;++i){U v=num(),j=num();val[i]=v;rawp[i]=j;smallest[i]=min(v,smallest[j]);if(j){leaves-=!greatest[j];greatest[j]=max(greatest[j],v+1);down&=val[j]>v;up&=val[j]<=v;}}
#ifndef FORCE_GENERAL
 if(down||up||leaves==n-1){printf("%d\n",down?n:leaves);return 0;}
#endif
 for(int i=n;i>1;--i)greatest[rawp[i]]=max(greatest[rawp[i]],greatest[i]);
 // Discard vertices that cannot be left endpoints. Emit stable, value-keyed
 // events: 0=query, 1=activate, 2=query parent and then activate.
 int k=0,m=0;bool linear=true;U maxDepth=0;
 for(int i=1;i<=n;++i){U v=val[i],j=rawp[i],x=nearest[j],op=0;bool query=smallest[j]<=v;
  if(greatest[i]>v){U y=++k;P[y]=x;linear&=(!x||x+1==y);start[y]=x?start[x]:y;dep[y]=dep[x]+1;maxDepth=max(maxDepth,dep[y]);score[y]=v;ds[y]=y;
   x=y;op=1+query;}
  nearest[i]=x;if(op||query){ord[m++]=(V(v)<<20)|(op<<18)|x;for(int d=0;d<3;++d){++cnt[d][v&1023];v>>=10;}}}
 V *b=order(m);int ans=n;
#ifndef FORCE_GENERAL
 if(linear){for(int j=0;j<m;++j){U z=b[j],op=(z>>18)&3,x=z&262143;
   if(op!=1){U t=op==2?P[x]:x;int at=pred(t);if(at>=int(start[t])&&t)flip(at),--ans;}
   if(op)flip(x);}
  printf("%d\n",ans);return 0;}
 if(maxDepth<=32){for(int j=0;j<m;++j){U z=b[j],op=(z>>18)&3,x=z&262143;
   if(op!=1){U t=findleft(op==2?P[x]:x),v=b[j]>>20;while(t&&score[t]>v)t=findleft(P[t]);if(t){ds[t]=findleft(P[t]);--ans;}}}
  printf("%d\n",ans);return 0;}
#endif
 layout(1,k);for(int j=0;j<m;++j){U z=b[j],op=(z>>18)&3,x=z&262143;
  if(op!=1)ans-=take(op==2?P[x]:x,k);
  if(op)add(x);}
 printf("%d\n",ans);return 0;
}
