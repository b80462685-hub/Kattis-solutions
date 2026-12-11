#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <unistd.h>
#include <sys/mman.h>
using U=uint32_t;using V=uint64_t;
constexpr U N=200005,M=300005;
static const unsigned char *p,*ep;
static void input(){
 auto z=lseek(0,0,SEEK_END);
 if(z>0){auto q=mmap(nullptr,z,PROT_READ,MAP_PRIVATE,0,0);if(q!=MAP_FAILED){p=(unsigned char*)q;ep=p+z;return;}lseek(0,0,SEEK_SET);}
 size_t cap=10u<<20,l=0;void *mem=mmap(nullptr,cap,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);bool mapped=mem!=MAP_FAILED;auto q=mapped?(unsigned char*)mem:(unsigned char*)malloc(cap);
#if defined(MADV_HUGEPAGE) && !defined(CC_PLAIN)
 if(mapped)madvise(q,cap,MADV_HUGEPAGE);
#endif
 for(;;){if(l==cap){auto x=(unsigned char*)malloc(cap*2);memcpy(x,q,cap);if(mapped)munmap(q,cap);else free(q);mapped=false;q=x;cap*=2;}
  auto n=read(0,q+l,cap-l);if(n<=0)break;l+=n;}
 p=q;ep=q+l;
}
static U num(){while(*p<=32)++p;U x=0;do{x=x*10+(*p++&15);}while(*p>32);return x;}
static unsigned char key[24][16];static U len[24],k;
static U nt[48][128],pos[48],nodes,root,byLength[11];static constexpr U NODE=1u<<31;
static U buildName(U ids){
 if(!(ids&(ids-1))){U i=__builtin_ctz(ids);return (len[i]<<24)|(1u<<i);}
 U mn=10;for(U f=ids;f;f&=f-1)mn=std::min(mn,len[__builtin_ctz(f)]);
 U bi=0,bscore=~0u;
 for(U j=0;j<=mn;j++){U sizes[128]={},score=0;
  for(U f=ids;f;f&=f-1){U i=__builtin_ctz(f);U h=key[i][j];score+=2*sizes[h]++;}
  if(score<bscore){bscore=score;bi=j;}
 }
 U node=nodes++,part[128]={};pos[node]=bi;
 for(U f=ids;f;f&=f-1){U i=__builtin_ctz(f);part[key[i][bi]]|=1u<<i;}
 for(U i=0;i<128;i++)if(part[i])nt[node][i]=buildName(part[i]);
 for(U i=1;i<=32;i++)nt[node][i]=nt[node][0];
 return NODE|node;
}
static bool hashed,lengthFirst;static U fixed,back,ending[128];static V salt,mul;static U nameHash[1024];
static inline V pick(const unsigned char *f,U n){V x=0;memcpy(&x,f,n);if constexpr(__BYTE_ORDER__!=__ORDER_LITTLE_ENDIAN__)x=__builtin_bswap64(x);return x;}
static inline V mixName(const unsigned char *f,U n){V x=pick(f,std::min(n,8u));V y=n>8?pick(f+8,n-8):0;return x^(y*salt);}
static V loMask[11],hiMask[11];
static inline V fastName(const unsigned char*f,U n){
 if(ep-f<10)return mixName(f,n);
 V x=pick(f,8),y=U(f[8])+(U(f[9])<<8);
 return (x&loMask[n])^((y&hiMask[n])*salt);
}
static void chooseNames(){
#ifdef CC_SIMPLE_NAMES
 return;
#endif
 for(U j=1;j<=10;j++){loMask[j]=j>=8?~V(0):((V(1)<<(8*j))-1);hiMask[j]=j<=8?0:j==9?255:65535;}
 U depth=0;for(U i=0;i<k;i++){U u=root,d=0;while(u&NODE){u&=~NODE;u=nt[u][key[i][pos[u]]];++d;}depth=std::max(depth,d);}
 if(depth<=1)return;
 U mn=10;fixed=len[0];for(U i=0;i<k;i++){mn=std::min(mn,len[i]);if(len[i]!=fixed)fixed=0;}
 for(U d=1;d<=mn;d++){bool ok=true,seen[128]={};
  for(U i=0;i<k;i++){U h=key[i][len[i]-d];if(seen[h]){ok=false;break;}seen[h]=true;ending[h]=1u<<i;}
  if(ok){back=d;return;}
 }
 if(depth<=3)return;
 U lengths[11]={};for(U i=0;i<k;i++)lengths[len[i]]|=1u<<i;
 depth=0;for(U l=1;l<=10;l++)if(lengths[l]){byLength[l]=buildName(lengths[l]);for(U f=lengths[l];f;f&=f-1){U i=__builtin_ctz(f),d=0,x=byLength[l];
  while(x&NODE){x&=~NODE;x=nt[x][key[i][pos[x]]];++d;}depth=std::max(depth,d);}}
 if(depth<=2){lengthFirst=true;return;}
 fixed=len[0];for(U i=1;i<k;i++)if(len[i]!=fixed)fixed=0;
 V seed=47229491;for(U round=0;round<128;round++){
  seed=seed*6364136223846793005ull+1;salt=seed|1;seed=seed*6364136223846793005ull+1;mul=seed|1;
  bool seen[1024]={};hashed=true;for(U i=0;i<k;i++){U h=(mixName(key[i],len[i])*mul)>>54;if(seen[h]){hashed=false;break;}seen[h]=true;nameHash[h]=1u<<i;}
  if(hashed)break;
 }
}
static U length(){auto s=p;while(p<ep&&*p>32)++p;return p-s;}
static inline U cable(){
 do ++p;while(*p<=32);
 if(hashed||lengthFirst||back){auto f=p;U l=fixed;
  if(!l){if(ep-p>=11){V w=pick(p,8),m=(w-0x2121212121212121ull)&~w&0x8080808080808080ull;
    l=m?(__builtin_ctzll(m)>>3):8+unsigned(p[8]>32)+unsigned(p[8]>32&&p[9]>32);
   }else{l=length();p=f;}}
  p+=l;if(back)return ending[p[-int(back)]];if(lengthFirst){U x=byLength[l];while(x&NODE){U u=x&~NODE;x=nt[u][f[pos[u]]];}return x&0xffffffu;}
  return nameHash[(fastName(f,l)*mul)>>54];
 }
 U x=root;
 while(x&NODE){U u=x&~NODE,j=pos[u];x=nt[u][p+j==ep?0:p[j]];}
 p+=x>>24;return x&0xffffffu;
}
static inline U eight(V x){x&=0xf0f0f0f0f0f0f0full;x=(x*10+(x>>8))&0x00ff00ff00ff00ffull;x=(x*100+(x>>16))&0x0000ffff0000ffffull;return unsigned(x*10000+(x>>32));}
static inline U coord(){
 do ++p;while(*p<=32);
 if(ep-p>=8){V x;memcpy(&x,p,8);if constexpr(__BYTE_ORDER__!=__ORDER_LITTLE_ENDIAN__)x=__builtin_bswap64(x);V m=~x&0x1010101010101010ull;
  if(m){U z=__builtin_ctzll(m)>>3;p+=z;return eight(x<<(8*(8-z)));}
  p+=8;U n=eight(x);while(*p>32)n=n*10+(*p++&15);return n;
 }
 U n=0;do{n=n*10+(*p++&15);}while(*p>32);return n;
}
constexpr U HM=(1u<<20)-1;
constexpr V TREE=1ull<<63;
static U conf[24],forced,used,cycles[M-N+12],colors,owner[N],charge[N],flow[M];
static V rec[M+2*N+128];static U offset[24],edges[24],vertices[24];
static inline V record(U a,U b,U id){return (V(a)<<40)|(V(b)<<20)|id;}
template<bool BASE> static inline void step(U j,U u,U v,U id,U bit,U &groups,U &next){
 auto r=[&](U x,U y){if constexpr(BASE)return (V(x)<<44)|(V(y)<<24)|bit;else return record(x,y,id);};
 U a=owner[u],b=owner[v];
 if(!a||!b){
  U g=a|b;if(!g)g=++groups;
  if(!a){owner[u]=g;if(!b)owner[v]=g;rec[j]=TREE|r(u,v);}
  else{owner[v]=g;rec[j]=TREE|r(v,u);}
 }else if(a==b){flow[id]=++colors;rec[j]=r(u,v);}
 else{rec[next++]=record(a-1,b-1,id);rec[j]=r(u,v);}
}
static void finish(){
 U cand=(1u<<k)-1-forced,vert[24],n=0;for(U i=0;i<k;i++)if(cand>>i&1)vert[n++]=i;
 U a=n/2,b=n-a,adj[24]={};for(U i=0;i<n;i++)for(U j=0;j<n;j++)if(conf[vert[i]]>>vert[j]&1)adj[i]|=1u<<j;
 U cnt[4096],best[4096],ban[4096],ok[4096];cnt[0]=1;best[0]=0;
 for(U s=1;s<(1u<<b);s++){U j=__builtin_ctz(s),u=s&(s-1),v=u&~(adj[a+j]>>a);cnt[s]=cnt[u]+cnt[v];best[s]=std::max(best[u],1+best[v]);}
 U full=(1u<<b)-1,ways=cnt[full],drop=best[full];ban[0]=0;ok[0]=1;
 for(U s=1;s<(1u<<a);s++){U j=__builtin_ctz(s),u=s&(s-1);ok[s]=ok[u]&&!(u&adj[j]);if(!ok[s])continue;ban[s]=ban[u]|(adj[j]>>a);U v=full&~ban[s];
  ways+=cnt[v];drop=std::max(drop,U(__builtin_popcount(s))+best[v]);}
 printf("%u\n%u\n",k-drop,ways);
}
int main(){
 input();U n=num(),m=num();k=num();
 for(U i=0;i<k;i++){while(*p<=32)++p;auto b=p;len[i]=length();memcpy(key[i],b,len[i]);}
 if(k==1){printf("%u\n%u\n",unsigned(n>1),n>1?1u:2u);return 0;}
 root=buildName((1u<<k)-1);chooseNames();
 bool tree=m==n-1;U groups=0,next=m;edges[0]=m;vertices[0]=n;
 for(U i=0;i<m;i++){U u=coord()-1,v=coord()-1,b=cable();used|=b;
  if(tree){if(used==(1u<<k)-1)break;continue;}
  step<true>(i,u,v,i,b,groups,next);
 }
 if(tree){forced=used;finish();return 0;}
 U layers=1;
 while(next>offset[layers-1]+edges[layers-1]){
  U i=layers,at=offset[i-1]+edges[i-1];offset[i]=at;edges[i]=next-at;vertices[i]=groups;
  memset(owner,0,groups*sizeof(U));groups=0;U end=next;
  for(U j=at;j<end;j++){V e=rec[j];step<false>(j,e>>40,(e>>20)&HM,e&HM,0,groups,next);}++layers;
 }
 for(U lv=layers-1;lv;--lv){memset(charge,0,vertices[lv]*sizeof(U));U begin=offset[lv],end=begin+edges[lv];
  for(U j=end;j-->begin;){V e=rec[j];U u=(e>>40)&HM,v=(e>>20)&HM,id=e&HM;
   U x=charge[u],h=(e&TREE)?x:flow[id];charge[u]=x^h;charge[v]^=h;flow[id]=h;
  }
 }
 memset(charge,0,n*sizeof(U));cycles[0]=~0u;
 for(U j=m;j-->0;){V e=rec[j];U u=(e>>44)&0x3ffff,v=(e>>24)&0x3ffff,b=e&0xffffffu;
  U x=charge[u],h=(e&TREE)?x:flow[j];charge[u]=x^h;charge[v]^=h;
  forced|=cycles[h]&b;cycles[h]|=b;
 }
 for(U h=1;h<=colors;h++){U s=cycles[h]&~forced;for(U f=s;f;f&=f-1){U bit=f&-f;conf[__builtin_ctz(f)]|=s^bit;}}
 finish();return 0;
}
