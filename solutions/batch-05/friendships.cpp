#include <algorithm>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstring>
using namespace std;
using U=uint64_t;
constexpr int N=400001;
static char buf[(1<<18)+16],*p=buf,*ep=p;static bool ended;
void refill(){int left=ep-p;memmove(buf,p,left);int cap=(1<<18)-left,got=fread(buf+left,1,cap,stdin);ended=got<cap;p=buf;ep=p+got+left;memset(ep,' ',8);}
void skip(){for(;;){while(p<ep&&*p<=32)p++;if(p<ep||ended)return;refill();}}
int slow(){skip();if(ep-p<8&&!ended)refill();U x;memcpy(&x,p,8);if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);int k=countr_zero(~x&0x1010101010101010ull)/8;
 if(k>6){int v=0;for(;;){while(p<ep&&*p>32)v=10*v+(*p++&15);if(p<ep||ended)return v;refill();}}
 p+=k;if(p<ep)++p;x=(x<<(8*(8-k)))&0x0f0f0f0f0f0f0f0full;x=(10*x+(x>>8))&0x00ff00ff00ff00ffull;x=(100*x+(x>>16))&0x0000ffff0000ffffull;return unsigned(10000*x+(x>>32));}
inline int number(){
#ifdef FRIEND_PLAIN
 skip();int v=0;for(;;){while(p<ep&&*p>32)v=10*v+(*p++&15);if(p<ep||ended)return v;refill();}
#else
 if(ep-p>=9){const char*q=p+(*p<=32);if(*q>32){U x;memcpy(&x,q,8);if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);int k=countr_zero(~x&0x1010101010101010ull)/8;
   if(k<=6){p=(char*)q+k+1;x=(x<<(8*(8-k)))&0x0f0f0f0f0f0f0f0full;x=(10*x+(x>>8))&0x00ff00ff00ff00ffull;x=(100*x+(x>>16))&0x0000ffff0000ffffull;return unsigned(10000*x+(x>>32));}}}
 return slow();
#endif
}
#ifndef FRIEND_TOP
#define FRIEND_TOP 8
#endif
// Only the first B arrivals at each threshold can ever enter the maintained top B.
constexpr int B=FRIEND_TOP;
static int a[N+32],b[N+32],deg[N],nq[N],clockq[N],ids[N],expiry[N],active[N],belong[N],ends[N+1],qends[N+1];
static int to[2*N],timef[2*N],qtBefore[2*N],att[N],who[N],levels[53],cursor[53],access[N],when[N],goff[N],gpos[N],fpos[N];
static unsigned char typ[N],score[N],gmax[N];static signed char ans[N];
static int earn[N],priority[N],tail[53],champ[N],tv[B],ts[B];static U banned[50*B+1][(N+63)/64];static char out[3*N+8];
inline void top(int u,int s){if(s<=ts[B-1])return;u=champ[u];int i=0;while(i<B-1&&tv[i]!=u)i++;while(i&&ts[i-1]<s){tv[i]=tv[i-1];ts[i]=ts[i-1];--i;}tv[i]=u;ts[i]=s;}
void output(int Q){char*w=out;for(int j=0;j<Q;j++){int v=ans[j];if(v<0){*w++='-';*w++='1';}else if(v<10)*w++=char(48+v);else{*w++=char(48+v/10);*w++=char(48+v%10);}*w++='\n';}fwrite(out,1,w-out,stdout);}
constexpr int GRID=1<<23,WORDS=(N+63)/64;static U blocked[GRID],qual[51][WORDS];
static int words[51][WORDS],nw[51],width[51],live[51],tagrow[N],rankv[N],timesHigh[53],memoT[N];static unsigned char memor[N];
static unsigned char focusTag[N],focusEpoch;static int floorScore,rowdeg[N],swallowed[N],cutoff,whoLow[3*N+8],nextLow[3*N+8],headLow[N],nLow,low[N][9];
inline void attachLow(int v,int row,int now){int z=min<int>(score[v],cutoff);if(!z)return;
 for(int k=1;k<=min(z,now);k++)low[row][k]++;if(z>now){whoLow[++nLow]=row;nextLow[nLow]=headLow[v];headLow[v]=nLow;}}
inline int lowbest(int row){for(int k=cutoff;k;k--)if(live[k]>low[row][k])return k;return 0;}
static int heavy[N],costv[N],watch[N],whow[3*N+8],linkw[3*N+8],usedWatch,hH[12000][51],nh;static unsigned char present[N];static int invrank[N];
inline void subscribe(int u,int h){whow[++usedWatch]=h;linkw[usedWatch]=watch[u];watch[u]=usedWatch;if(present[u])++hH[h][present[u]];}
static unsigned char tinyMask[N];
void tiny(int n,int q,int groups){int hist[4][51]={},id=0;U occupied[4]={};
 for(int g=0;g<groups;g++){hist[g][0]=n-1;occupied[g]=n>1;}
 for(int u=1;u<=n;u++)if(tagrow[u])tinyMask[u]=1u<<(tagrow[u]-1);
 auto take=[&](int g,int s){if(!--hist[g][s])occupied[g]&=~(1ull<<s);};
 for(int t=1;t<=q;t++){int u=a[t],s=typ[t];if(!s){int v=b[t],x=tagrow[u]-1,y=tagrow[v]-1;
  if(x>=0){tinyMask[v]|=1u<<x;take(x,present[v]);}if(y>=0){tinyMask[u]|=1u<<y;take(y,present[u]);}}
  else if(s<51){present[u]=s;unsigned z=((1u<<groups)-1)&~tinyMask[u];while(z){int g=countr_zero(z);z&=z-1;take(g,s-1);if(!hist[g][s]++)occupied[g]|=1ull<<s;}}
  else ans[id++]=63-countl_zero(occupied[tagrow[u]-1]);}return output(id);}
inline bool possible(const U* x,int k,int d,int row,int &ticks){if(k<=cutoff)return live[k]>low[row][k];if(k<=floorScore||live[k]>d+1)return true;int n=nw[k],w=width[k];const U*y=qual[k];
 if(n*2>=w){for(int j=0;j<w;j++)if(y[j]&~x[j]){ticks+=j+1;return true;}ticks+=w;}
 else{for(int i=0;i<n;i++){int j=words[k][i];if(y[j]&~x[j]){ticks+=i+1;return true;}}ticks+=n;}return false;}
void dense(int n,int q,int nt,int kept,int hi,int nask,bool only,bool focus){
 int counts[52]={},end[52]={};for(int i=0;i<nt;i++)if(score[earn[i]]>cutoff&&(!focus||focusTag[earn[i]]==focusEpoch))counts[score[earn[i]]]++;
 for(int k=hi;k;k--){end[k]=end[k+1]+counts[k];width[k]=(end[k]+63)/64;}
 for(int i=0;i<nt;i++){int v=earn[i];if(score[v]<=cutoff||(focus&&focusTag[v]!=focusEpoch))continue;rankv[v]=--end[score[v]]+1;invrank[rankv[v]-1]=v;}
 int stride=(kept+63)/64;
 if(cutoff)for(int i=0;i<nt;i++){int v=earn[i];if(tagrow[v])attachLow(v,tagrow[v],0);}
 for(int u=1;u<=n;u++)if(tagrow[u]&&rankv[u]){int i=rankv[u]-1;blocked[(tagrow[u]-1)*stride+(i>>6)]|=1ull<<(i&63);swallowed[tagrow[u]]++;}
 // Every threshold is a prefix of final earners, with bits for its live members.
 int h=0,id=0;fill(deg+1,deg+n+1,0);for(int t=1;t<=q;t++){int u=a[t],s=typ[t];if(!s){int v=b[t],x=tagrow[u],y=tagrow[v],i=rankv[u]-1,j=rankv[v]-1;
    if(x){if(cutoff)attachLow(v,x,present[v]);rowdeg[x]++;if(heavy[u]&&j>=0)subscribe(v,heavy[u]);memoT[x]=0;if(j>=0){blocked[(x-1)*stride+(j>>6)]|=1ull<<(j&63);swallowed[x]++;}}if(y){if(cutoff)attachLow(u,y,present[u]);rowdeg[y]++;if(heavy[v]&&i>=0)subscribe(u,heavy[v]);memoT[y]=0;if(i>=0){blocked[(y-1)*stride+(i>>6)]|=1ull<<(i&63);swallowed[y]++;}}}
  else if(s<51){if(s<=cutoff)for(int e=headLow[u];e;e=nextLow[e])++low[whoLow[e]][s];present[u]=s;for(int e=watch[u];e;e=linkw[e]){int k=whow[e];++hH[k][s];if(s>1)--hH[k][s-1];}int i=rankv[u]-1;if(i>=0){int j=i>>6;if(!qual[s][j])words[s][nw[s]++]=j;qual[s][j]|=1ull<<(i&63);}else if(s>cutoff)floorScore=max(floorScore,s);live[s]++;h=max(h,s);fill(timesHigh+1,timesHigh+s+1,t);}
  else{int outid=only?(s==51?b[t]:-1):id++;if(outid<0)continue;int row=tagrow[u],d=rowdeg[row];if(d==n-1){ans[outid]=-1;continue;}
   if(swallowed[row]==kept){ans[outid]=max(floorScore,lowbest(row));continue;}if(memoT[row]&&timesHigh[memor[row]+1]<=memoT[row]){ans[outid]=memor[row];continue;}
   const U*x=blocked+(tagrow[u]-1)*stride;int k=h;
   if(heavy[u]){const int *e=hH[heavy[u]];while(k>cutoff&&e[k]==live[k]-(k<50?live[k+1]:0))--k;if(k<=cutoff)k=lowbest(row);}
   else{int steps=0;if(k&&!possible(x,k,d,row,steps)){if(k==1||!possible(x,1,d,row,steps))k=0;else{int l=1,r=k;while(r-l>1){int m=(l+r)/2;if(possible(x,m,d,row,steps))l=m;else r=m;}k=l;}}
    if((costv[u]+=steps)>4*(d+min(64,stride)+16)&&d>=8&&nh<11998){int z=heavy[u]=++nh;for(int j=0;j<stride;j++){U w=x[j];while(w){int s=countr_zero(w);w&=w-1;subscribe(invrank[j*64+s],z);}}}}

   ans[outid]=memor[row]=k;memoT[row]=t;}}
}
// Anyone who cannot be excluded from any requested row contributes one shared
// floor and need not occupy a bitmap column. Otherwise choose the exact interval pass.
bool choose(int n,int q,int nt,int hi,int nask,bool only){
 int budget=only?GRID:1<<20,kept=nt;long long extent=(long long)nask*((nt+63)/64);bool focus=false;cutoff=0;
 if(extent>4096){int self=0;for(int i=0;i<nt;i++)self+=tagrow[earn[i]]!=0;
  if((long long)nask*((self+63)/64)<=budget&&(extent>budget||4*self<nt)){
   ++focusEpoch;for(int i=0;i<nt;i++){int v=earn[i];if(tagrow[v])focusTag[v]=focusEpoch;}
   for(int t=1;t<=q;t++)if(!typ[t]){int u=a[t],v=b[t];if(tagrow[u])focusTag[v]=focusEpoch;if(tagrow[v])focusTag[u]=focusEpoch;}
   kept=0;for(int i=0;i<nt;i++)kept+=focusTag[earn[i]]==focusEpoch;focus=true;}}

 extent=(long long)nask*((kept+63)/64);
 if(extent>65536&&(only||nask<=16000)){int pop[51]={};for(int i=0;i<nt;i++){int v=earn[i];if(!focus||focusTag[v]==focusEpoch)pop[score[v]]++;}
  int cnt=kept;for(int k=1;k<=min(8,hi);k++){cnt-=pop[k];long long cells=(long long)nask*((cnt+63)/64);
   if(cells<=min<long long>(65536,budget)&&cells*8<extent){cutoff=k;kept=cnt;break;}}}
#ifdef FRIEND_FALLBACK
 return false;
#endif
 if((long long)nask*((kept+63)/64)>budget)return false;dense(n,q,nt,kept,hi,nask,only,focus);return true;}
int main(){refill();int n=number(),q=number(),nask=0,Q=0,hi=0,ac=0,nt=0,A=0,F=0,pQ=0,C=0;
 for(int t=1;t<=q;t++){skip();char cmd=*p++;int u=number();a[t]=u;
  if(cmd=='F'){b[t]=number();F++;}
  else if(cmd=='A'){int s=++score[u];typ[t]=s;A++;hi=max(hi,s);if(s==1)earn[nt++]=u;
   if(++levels[s]<=B&&!champ[u]){champ[u]=++C;banned[C][u>>6]|=1ull<<(u&63);}}
  else{typ[t]=52;pQ++;if(!tagrow[u])tagrow[u]=++nask;}}
 if(!pQ)return 0;
 bool degrees=F>=n-1;
 if(!A){for(int t=1;t<=q;t++){int u=a[t];if(!typ[t]){if(degrees){deg[u]++;deg[b[t]]++;}}else ans[Q++]=degrees&&deg[u]==n-1?-1:0;}output(Q);return 0;}
 int stride=(nt+63)/64;
 if(nask<=4){tiny(n,q,nask);return 0;}
 if(!F){for(int t=1;t<=q;t++){int u=a[t],s=typ[t];if(s<51)top(u,s);else ans[Q++]=n==1?-1:ts[tv[0]==champ[u]];}output(Q);return 0;}
 if(choose(n,q,nt,hi,nask,false)){output(pQ);return 0;}
 int positive=0;
 for(int t=1;t<=q;t++){int u=a[t],s=typ[t];if(!s){int v=b[t],x=champ[u],y=champ[v];if(degrees){deg[u]++;deg[v]++;}
   if(x)banned[x][v>>6]|=1ull<<(v&63);if(y)banned[y][u>>6]|=1ull<<(u&63);}
  else if(s<51){top(u,s);positive+=s==1;}
  else{int id=Q++;if(degrees&&deg[u]==n-1){ans[id]=-1;continue;}
   U bit=1ull<<(u&63);int word=u>>6,j=0;for(;j<B;j++)if(!(banned[tv[j]][word]&bit)){ans[id]=ts[j];break;}
   if(j<B||positive<=B)continue;typ[t]=51;b[t]=id;if(!nq[u]++){active[ac]=u;belong[u]=++ac;}gmax[id]=ts[B-1];clockq[id]=t;
  }}
 if(!ac){output(Q);return 0;}
 memset(tagrow,0,4*(n+1));for(int j=0;j<ac;j++)tagrow[active[j]]=j+1;if(choose(n,q,nt,hi,ac,true)){output(Q);return 0;}
 if(!degrees)for(int t=1;t<=q;t++)if(!typ[t]){int u=a[t],v=b[t];deg[u]++;deg[v]++;}
 for(int j=0;j<ac;j++){int u=active[j];ends[j+1]=ends[j]+deg[u];qends[j+1]=qends[j]+nq[u];fpos[u]=ends[j];nq[u]=qends[j];}
 int total=0;for(int k=1;k<=hi;k++){int c=levels[k];cursor[k]=levels[k]=total;total+=c;}levels[hi+1]=total;
 total=0;for(int i=0;i<nt;i++){int u=earn[i];goff[u]=gpos[u]=total;total+=score[u];tail[score[u]]++;}
 for(int s=hi-1;s;s--)tail[s]+=tail[s+1];for(int i=0;i<nt;i++){int u=earn[i];priority[--tail[score[u]]]=u;}
 for(int t=1;t<=q;t++){int u=a[t],s=typ[t];if(!s){int v=b[t];if(belong[u]){int i=fpos[u]++;to[i]=v;timef[i]=t;qtBefore[i]=access[u];}if(belong[v]){int i=fpos[v]++;to[i]=u;timef[i]=t;qtBefore[i]=access[v];}}
  else if(s==51){ids[nq[u]++]=b[t];access[u]=t;}
  else if(s!=52){int i=cursor[s]++;att[i]=t;who[i]=u;when[gpos[u]++]=t;}
 }
 for(int j=0;j<ac;j++){int u=active[j],lo=qends[j],end=qends[j+1],L=ends[j],R=ends[j+1],limit=0;
  for(int m=L;m<R;m++)expiry[to[m]]=timef[m];expiry[u]=-1;
  for(int i=0;i<nt;i++){int v=priority[i];if(!expiry[v]){limit=score[v];break;}}
  for(int m=L;m<R&&limit<gmax[ids[end-1]];m++){int v=to[m],t=qtBefore[m],s=score[v];if(s<=limit||!t)continue;
   const int*w=when+goff[v];if(w[limit]>t)continue;
   limit=w[s-1]<=t?s:upper_bound(w+limit+1,w+s,t)-w;}
  int remaining=end;for(int k=min<int>(limit,gmax[ids[remaining-1]]);k>0&&remaining>lo;){
   int l=levels[k],r=levels[k+1],start=att[l];int i=lo;while(i<remaining&&clockq[ids[i]]<start)++i;int keep=i,until=-1;
   for(;i<remaining;i++){int id=ids[i],t=clockq[id];while(until<=t&&l<r&&att[l]<=t){int stop=expiry[who[l++]];until=max(until,stop?stop:q+1);}
    if(t<until)ans[id]=k;else ids[keep++]=id;
   }
   remaining=keep;if(keep>lo)k=min<int>(k-1,gmax[ids[keep-1]]);
  }
  for(int m=L;m<R;m++)expiry[to[m]]=0;expiry[u]=0;
 }output(Q);
}
