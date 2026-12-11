#include <algorithm>
#include <bit>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <sys/mman.h>
#include <unistd.h>
#if defined(__x86_64__) && !defined(IJ_PLAIN)
#include <immintrin.h>
#endif
using namespace std;
using U=uint64_t;
constexpr int N=100001,M=100001;
static char storage[(1<<18)+64],output[620016],*wr=output;static const char *cur,*last;
static int Q[N],order[N];
static U words[N];static unsigned char len[N];static int prepared;
static bool stream,ended;
// Keep a small reusable pipe window. The mapped-file route never needs a refill.
void refill(){size_t remain=last-cur;memmove(storage+16,cur,remain);memset(storage,' ',16);size_t avail=(1u<<18)-remain,got=fread(storage+16+remain,1,avail,stdin);ended=got<avail;cur=storage+16;last=cur+remain+got;}
int num(){for(;;){while(cur<last&&*cur<=32)cur++;if(last-cur>=8)break;
 if(stream&&!ended){refill();continue;}int v=0;while(cur<last&&*cur>32)v=v*10+(*cur++&15);return v;}
 U s;memcpy(&s,cur,8);if constexpr(endian::native==endian::big)s=__builtin_bswap64(s);
 int n=countr_zero(~s & 0x1010101010101010ull)/8;
 if(n>6){int v=0;for(;;){while(cur<last&&*cur>32)v=v*10+(*cur++&15);if(cur<last||!stream||ended)return v;refill();}}cur+=n+1;
 s=(s<<(8*(8-n)))&0x0f0f0f0f0f0f0f0full;
 s=(s*10+(s>>8))&0x00ff00ff00ff00ffull;s=(s*100+(s>>16))&0x0000ffff0000ffffull;return unsigned(s*10000+(s>>32));
}
void prep(int n){for(int i=prepared+1;i<=n;i++){char b[8]={};char*e=to_chars(b,b+7,i).ptr;*e++=' ';len[i]=e-b;memcpy(words+i,b,8);if constexpr(endian::native==endian::little)words[i]|=U(len[i])<<56;}prepared=max(n,prepared);}
void status(bool cycle){const char*s=cycle?"recheck hints\n":"missing hints\n";memcpy(wr,s,14);wr+=14;}
void emit(int n,int mode=0){prep(n);for(int i=0;i<n;i++){int v=mode==0?order[i]:mode==1?i+1:n-i;U z=words[v];memcpy(wr,&z,8);if constexpr(endian::native==endian::little)wr+=z>>56;else wr+=len[v];}wr[-1]='\n';}
alignas(64) static int arc[2*M+32],suc[N],pre[N],degree[N],offset[N+1],dst[M],work[M*2+32],src2[N];
static unsigned char has1[N],has2[N],alive[N];
static U digitmask[8];
inline int digits(const char *end,int n){U s;memcpy(&s,end-8,8);if constexpr(endian::native==endian::big)s=__builtin_bswap64(s);s&=digitmask[n];
 s=(s*10+(s>>8))&0x00ff00ff00ff00ffull;s=(s*100+(s>>16))&0x0000ffff0000ffffull;return unsigned(s*10000+(s>>32));
}
#if defined(__x86_64__) && !defined(IJ_PLAIN)
alignas(32) static unsigned char shufflekey[65536][32],saved[65536],quantity[65536];
void key(int mask){
 unsigned char*d=shufflekey[mask];memset(d,128,32);int j=0;
 for(int k=8;k<16;k++)if((mask>>k&1)&&!(mask>>(k-1)&1)){int p=k-1;while(p>=0&&!(mask>>p&1))p--;
  int first=max(p+1,k-6);for(int i=first;i<k;i++)d[8*j+8-(k-i)]=i;j++;}
 quantity[mask]=j;saved[mask]=1;
}
__attribute__((target("avx2"))) inline __m128i packdigits(__m256i s,__m256i k){auto v=_mm256_shuffle_epi8(s,k);v=_mm256_and_si256(v,_mm256_set1_epi8(15));
 auto a=_mm256_maddubs_epi16(v,_mm256_set1_epi16(266)),b=_mm256_madd_epi16(a,_mm256_set1_epi32(65636));
 return _mm_madd_epi16(_mm_packs_epi32(_mm256_castsi256_si128(b),_mm256_extracti128_si256(b,1)),_mm_set1_epi32(75536));}
__attribute__((target("avx2"))) void decode(int m){
 if(!m)return;int n=2*m,i=0;while(i<min(8,n))arc[i++]=num();
 while(i+16<=n){
  while(cur<last&&*cur<=32)cur++;if(last-cur<24&&stream&&!ended)refill();
  while(cur<last&&*cur<=32)cur++;const char *old=cur-1;
  while(i+16<=n&&last-cur>=24){
   auto raw=_mm256_loadu_si256((const __m256i*)(cur-8));unsigned bits=_mm256_movemask_epi8(_mm256_cmpgt_epi8(_mm256_set1_epi8(33),raw));
   if(!(bits&0xffff00u)){cur=old+1;while(i<n)arc[i++]=num();return;}
   int m0=bits&65535,m1=(bits>>8)&65535;if(!saved[m0])key(m0);if(!saved[m1])key(m1);
   int q0=quantity[m0],q1=quantity[m1];auto s=_mm256_permute4x64_epi64(raw,0x94);
   if(q0<=2&&q1<=2){auto k=_mm256_inserti128_si256(_mm256_castsi128_si256(_mm_load_si128((const __m128i*)shufflekey[m0])),_mm_load_si128((const __m128i*)shufflekey[m1]),1);
    auto z=packdigits(s,k);_mm_storel_epi64((__m128i*)(arc+i),z);i+=q0;_mm_storel_epi64((__m128i*)(arc+i),_mm_srli_si128(z,8));i+=q1;
   }else{auto l=_mm256_broadcastsi128_si256(_mm256_castsi256_si128(s)),r=_mm256_broadcastsi128_si256(_mm256_extracti128_si256(s,1));
    _mm_storeu_si128((__m128i*)(arc+i),packdigits(l,_mm256_load_si256((const __m256i*)shufflekey[m0])));i+=q0;
    _mm_storeu_si128((__m128i*)(arc+i),packdigits(r,_mm256_load_si256((const __m256i*)shufflekey[m1])));i+=q1;}
   if(bits&0xffff00u)old=cur+23-countl_zero(bits&0xffff00u);cur+=16;
  }
  cur=old+1;if(!stream||ended||i+16>n)break;refill();
 }
 while(i<n)arc[i++]=num();
}
#endif
void readedges(int m){
#if defined(__x86_64__) && !defined(IJ_PLAIN)
 if(__builtin_cpu_supports("avx2")){decode(m);return;}
#endif
 if(!m)return;int n=2*m,i=0;while(i<min(8,n))arc[i++]=num();
 while(i+8<=n){while(cur<last&&*cur<=32)cur++;if(last-cur<8&&stream&&!ended)refill();
  while(cur<last&&*cur<=32)cur++;const char *old=cur-1;
  while(i+8<=n&&last-cur>=8){U x;memcpy(&x,cur,8);if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);U mask=(~x)&0x1010101010101010ull;
   if(!mask){cur=old+1;while(i<n)arc[i++]=num();return;}
   while(mask){int k=countr_zero(mask)/8;mask&=mask-1;const char*e=cur+k;int w=e-old-1;if(w)arc[i++]=digits(e,min(w,6));old=e;}cur+=8;}
  cur=old+1;if(!stream||ended||i+8>n)break;refill();}
 while(i<n)arc[i++]=num();
}
void general(int n,int m,const int*A,bool need){
 memset(offset,0,4*(n+1));memset(degree,0,4*(n+1));
 for(int i=0;i<2*m;i+=2){++offset[A[i]];++degree[A[i+1]];}
 int sum=0;for(int u=1;u<=n;u++){sum+=offset[u];offset[u]=sum;}
 for(int i=0;i<2*m;i+=2)dst[--offset[A[i]]]=A[i+1];offset[n+1]=m;
 int end=0;for(int u=1;u<=n;u++){Q[end]=u;end+=!degree[u];}
 bool many=end>1;
 for(int k=0;k<end;k++){int u=Q[k],prev=end;for(int e=offset[u];e<offset[u+1];e++){
   int v=dst[e];Q[end]=v;end+=!--degree[v];}many|=(end-prev)>1;}
 if(end<n)status(true);else if(!need||many)status(false);else{memcpy(order,Q,n*4);emit(n);}
}
// Remove edges that cannot be in a directed cycle: both endpoints must be both a head and a tail.
void cycleonly(int n,int m){
 int *A=arc;for(int round=0;round<12;round++){
  if(round){memset(has1,0,n+1);memset(has2,0,n+1);for(int i=0;i<2*m;i+=2){has1[A[i]]=1;has2[A[i+1]]=1;}
   for(int v=1;v<=n;v++)alive[v]=has1[v]&has2[v];
  }
  int j=0;for(int i=0;i<2*m;i+=2){int a=A[i],b=A[i+1];work[2*j]=a;work[2*j+1]=b;j+=alive[a]&alive[b];}
  if(!j){status(false);return;}if(j==m){status(true);return;}A=work;
  if(j*5>m*4){general(n,j,A,false);return;}m=j;
 }
 general(n,m,A,false);
}
void path(int n,int start,int finish,int a=0,int b=0){
 int u=start,v=finish,l=0,r=n-1;while(u!=v&&suc[u]!=v){order[l++]=u;order[r--]=v;u=suc[u];v=pre[v];}
 order[l++]=u;if(u!=v)order[r--]=v;
 if(l!=r+1){status(true);return;}if(a){int i=0;while(order[i]!=a&&order[i]!=b)i++;if(order[i]!=a){status(true);return;}}
 emit(n);
}
static int nxt[N],inv[N],rankv[N];
// Unary successor links bypass queue traffic between real branching events.
static int indeg[N],od[N],jump[N],baseoff[N+1],list[M];
void joinkahn(int n,int m,int head){
 memset(indeg,0,4*(n+1));memset(od,0,4*(n+1));
 for(int i=0;i<2*m;i+=2){++od[arc[i]];++indeg[arc[i+1]];}
 int sum=0;for(int u=1;u<=n;u++){
  int v=suc[u];if(od[u]>1){sum+=od[u];baseoff[u]=sum;jump[u]=-N;}
  else jump[u]=indeg[v]==1?v:-v;
 }
 for(int i=0;i<2*m;i+=2){int u=arc[i];if(od[u]>1){int v=arc[i+1];list[--baseoff[u]]=indeg[v]==1?v:-v;}}
 int k=0,top=0,u=head;bool many=false;
 while(u){
  order[k++]=u;int op=jump[u];if(op>0){u=op;continue;}
  if(op!=-N){u=-op;if(u&&--indeg[u])u=0;}
  else{
   int v=0;for(int i=baseoff[u],end=i+od[u];i<end;i++){int w=list[i];if(w<0){w=-w;if(--indeg[w])continue;}
    if(v){Q[top++]=w;many=true;}else v=w;}u=v;
  }
  if(!u&&top)u=Q[--top];
 }
 if(k<n)status(true);else if(many)status(false);else emit(n);
}

static U state[N],extra[M];static int lastin[N],other[M+1],linkrow[M+1],switched[N];
// In a hypothetical unique order every tail except the sink has a distinct successor.
 // A row with one available neighbor forces its match. Only a verified spanning directed
 // path can produce an answer; an incomplete match hands the intact graph back to Kahn.
bool leaves(int n,int m,int head,int sink){
 constexpr U unit=1ull<<35,mask=unit-1;
 memset(state,0,8*(n+1));memset(lastin,0,4*(n+1));
 int count=0;for(int e=0;e<2*m;e+=2){unsigned a=arc[e],b=arc[e+1];extra[count]=(U(a)<<32)|b;count+=pre[b]!=int(a);}
 for(int b=1;b<=n;b++)if(pre[b])state[pre[b]]+=unit+b;
 for(int k=0;k<count;k++){int a=extra[k]>>32,b=unsigned(extra[k]);state[a]+=unit+b;other[k+1]=a;linkrow[k+1]=lastin[b];lastin[b]=k+1;}
 int end=0,moved=0,used=0;for(int a=1;a<=n;a++){Q[end]=a;end+=(state[a]>>35)==1;}
 for(int j=0;j<end;j++){
  int a=Q[j];U s=state[a];if((s>>35)!=1)return false;int b=s&mask;nxt[a]=b;inv[b]=a;used++;
  int r=pre[b];if(r!=a){switched[moved++]=b;U z=state[r]-=unit+b;Q[end]=r;end+=(z>>35)==1;}
  for(int e=lastin[b];e;e=linkrow[e]){r=other[e];if(r!=a){U z=state[r]-=unit+b;Q[end]=r;end+=(z>>35)==1;}}
 }
 if(used!=n-1)return false;nxt[sink]=0;inv[head]=0;
 int l=0,r=n-1,u=head,v=sink;while(u!=v&&nxt[u]!=v){order[l++]=u;order[r--]=v;u=nxt[u];v=inv[v];}order[l++]=u;if(u!=v)order[r--]=v;
 if(l!=r+1){status(true);return true;}
 for(int i=0;i<n;i++)rankv[order[i]]=i;int back=0;for(int e=0;e<count;e++){int a=extra[e]>>32,b=unsigned(extra[e]);back|=rankv[b]-rankv[a];}
 for(int e=0;e<moved;e++){int b=switched[e];back|=rankv[b]-rankv[pre[b]];}
 if(back<0)status(true);else emit(n);return true;
}

static int repr[N],branches[N],stk[N];static unsigned char blk[N];
// Off the branching vertices, following the single successor either escapes, reaches
 // a branch, or encounters a real cycle. Only branches survive in the cycle quotient.
void kernel(int n,int m,bool reverse){
 const int *next=reverse?pre:suc;int diff=0;memset(blk,0,n+1);
 for(int i=0;i<2*m;i+=2){int a=arc[i+reverse],b=arc[i+!reverse];if(next[a]!=b){extra[diff++]=(U(a)<<32)|unsigned(b);blk[a]=1;}}
 int K=0;for(int u=1;u<=n;u++){
  if(blk[u]){branches[++K]=u;repr[u]=K;}else repr[u]=next[u]?0:-1;
 }
 for(int u=1;u<=n;u++)if(!repr[u]){int k=0,v=u;while(!repr[v]){repr[v]=-2;stk[k++]=v;v=next[v];}
  int r=repr[v];if(r==-2){status(true);return;}for(int i=0;i<k;i++)repr[stk[i]]=r;
 }
 int z=0;for(int a=1;a<=K;a++){int b=repr[next[branches[a]]];if(b==a){status(true);return;}if(b>0){work[z++]=a;work[z++]=b;}}
 for(int i=0;i<diff;i++){int a=repr[extra[i]>>32],b=repr[unsigned(extra[i])];if(a==b){status(true);return;}if(b>0){work[z++]=a;work[z++]=b;}}
 if(!z)status(false);else general(K,z/2,work,false);
}

static int alt[N],pick[N];
// Delete a hint only if TWO retained primary arcs already witness the same precedence.
int shorten(int n,int m){
 memset(alt,0,4*(n+1));
 for(int i=0;i<2*m;){int bad=0,e=min(2*m,i+2048);for(;i<e;i+=2){int u=arc[i],v=arc[i+1],b=alt[u],dif=suc[u]!=v;
   bad|=dif&&b&&b!=v;alt[u]=dif?v:b;}if(bad)return m;}
 for(int u=1;u<=n;u++){int a=suc[u],b=alt[u];pick[u]=b&&(suc[b]==a||alt[b]==a)?b:a;}
 int size=0;for(int u=1;u<=n;u++){int a=pick[u],b=suc[u]^alt[u]^a;size+=bool(a)+(b&&pick[a]!=b);}
 if(size*5>4*m)return m;
 int k=0;for(int u=1;u<=n;u++){int a=pick[u],b=suc[u]^alt[u]^a;if(!a)continue;arc[k++]=u;arc[k++]=a;pre[a]=u;suc[u]=a;
  if(b&&pick[a]!=b){arc[k++]=u;arc[k++]=b;pre[b]=u;suc[u]=b;}}
 return k/2;
}

void run(int n,int m){
 readedges(m);int up=0,down=0;for(int i=0;i<2*m;i+=2){int d=arc[i+1]-arc[i];up|=d;down|=-d;}
 if(up>=0||down>=0){
  if(m<n-1){status(false);return;}int s=(up>=0?1:-1);memset(alive,0,n+1);int seen=0;
  for(int i=0;i<2*m;i+=2)if(arc[i+1]-arc[i]==s){int u=arc[i];seen+=!alive[u];alive[u]=1;}
  if(seen==n-1)emit(n,s);else status(false);return;
 }
 memset(suc,0,4*(n+1));memset(pre,0,4*(n+1));
 for(int i=0;i<2*m;i+=2){int a=arc[i],b=arc[i+1];suc[a]=b;pre[b]=a;}
 int ns=0,nt=0,head=0,sink=0;for(int v=1;v<=n;v++){int i=pre[v]==0,j=suc[v]==0;ns+=i;nt+=j;head^=v&-i;sink^=v&-j;alive[v]=1^(i|j);}
 if(!ns||!nt){status(true);return;}if(m*10>=17*n&&m*10<=21*n&&ns<=6&&nt<=6){int good=0,both=0,k=0;for(int e=0;e<m;e+=max(1,m/256)){
   int a=arc[2*e],b=arc[2*e+1];good+=(suc[suc[a]]==b||pre[pre[b]]==a);both+=(suc[a]==b&&pre[b]==a);k++;}
  if(32*good>k||5*both>4*k)m=shorten(n,m);}
 if(ns!=1||nt!=1){
  if(m==n-ns||m==n-nt){int* next=m==n-nt?suc:pre;memset(src2,0,4*(n+1));
   for(int v=1;v<=n;v++){int u=v;while(u&&!src2[u]){src2[u]=v;u=next[u];}if(u&&src2[u]==v){status(true);return;}}
   status(false);return;}
  if(m-n+min(ns,nt)<n/5){kernel(n,m,ns<nt);return;}
  cycleonly(n,m);return;}
 if(m==n-1){path(n,head,sink);return;}
 if(m==n){
  unsigned sa=0,sb=0;for(int i=0;i<2*m;i+=2){sa+=arc[i];sb+=arc[i+1];}
  unsigned sum=U(n)*(n+1)/2;int a=sa+sink-sum,b=sb+head-sum;bool chord=false;int x=0,y=0;
  for(int i=0;i<2*m;i+=2){int u=arc[i],v=arc[i+1];if(u==a&&v==b&&!chord){chord=true;continue;}if(u==a)x=v;if(v==b)y=u;}
  if(chord){suc[a]=x;pre[b]=y;path(n,head,sink,a,b);return;}
 }
 if(m<=3*n&&leaves(n,m,head,sink))return;
 if(m>n+n/3)general(n,m,arc,true);else joinkahn(n,m,head);
}

int main(){off_t sz=lseek(0,0,SEEK_END);if(sz>0){void* m=mmap(nullptr,sz,PROT_READ,MAP_PRIVATE,0,0);if(m!=MAP_FAILED){cur=(const char*)m;last=cur+sz;}else lseek(0,0,SEEK_SET);}
 if(!cur){stream=true;cur=last=storage+16;refill();}
 for(int i=1;i<=6;i++)digitmask[i]=0x0f0f0f0f0f0f0f0full<<(8*(8-i));int C=num();while(C--){int n=num(),h=num();run(n,h);fwrite(output,1,wr-output,stdout);wr=output;}
}
