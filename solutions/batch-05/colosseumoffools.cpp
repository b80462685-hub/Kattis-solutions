#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <charconv>
#include <bit>
using namespace std;
using U=uint64_t;
constexpr int N=300010;
static unsigned char*p,*w[N];static int L[N],st[N],ids[N],order[N],tmp[N],b,c;
static U pref[N],sz[N];
// Dictionary words and contestant token lists are stored once. No probabilistic equality tests.
static inline U lexical(U x){if constexpr(endian::native==endian::little)return byteswap(x);else return x;}
static inline int firstByte(U x){if constexpr(endian::native==endian::little)return countr_zero(x)/8;else return countl_zero(x)/8;}
static void input(){size_t n=0,cap=4<<20;p=(unsigned char*)malloc(cap+64);for(;;){n+=fread(p+n,1,cap-n,stdin);if(n<cap)break;cap*=2;p=(unsigned char*)realloc(p,cap+64);}memset(p+n,0,64);}
static int num(){while(*p<=32)p++;int x=*p++-'0';while(*p>32)x=10*x+*p++-'0';return x;}
static bool fullLess(int u,int v){
 int i=st[u],j=st[v],ie=st[u+1],je=st[v+1],x=0,y=0;
 while(i<ie&&j<je){int a=ids[i],b=ids[j],n=min(L[a]-x,L[b]-y);
  if(a!=b||x!=y){int d=memcmp(w[a]+x,w[b]+y,n);if(d)return d<0;}
  x+=n;y+=n;if(x==L[a])++i,x=0;if(y==L[b])++j,y=0;
 }return i==ie&&(j!=je||u<v);
}
static void radix(int n){
 alignas(64) static int hist[8][256];U first=pref[0],change=0;for(int u=0;u<n;u++)change|=pref[u]^first;
 int *src=order,*dst=tmp;for(int d=0;d<8;d++)if((change>>(d*8))&255){
  int*t=hist[d];for(int j=0;j<n;j++)t[(pref[j]>>(d*8))&255]++;
  int x=0;for(int z=0;z<256;z++){int a=t[z];t[z]=x;x+=a;}
  for(int j=0;j<n;j++){int u=src[j];dst[t[(pref[u]>>(d*8))&255]++]=u;}swap(src,dst);
 }if(src!=order)memcpy(order,src,n*sizeof(int));
}
static bool nonsafe[N];static int wr[N],canon[N],wi[N],wi2[N],pc=0;static bool pf=true;
static void rankwords(int l,int r,int d){
 while(r-l>1){
  if(r-l<=20){sort(wi+l,wi+r,[&](int a,int b){int m=min(L[a],L[b])-d;int z=memcmp(w[a]+d,w[b]+d,m);return z?z<0:L[a]<L[b];});return;}
  int cnt[27]{},beg[28],ins[27];int mask=0;for(int j=l;j<r;j++){int a=wi[j],z=L[a]==d?0:w[a][d]-96;++cnt[z];mask|=1u<<z;}
  if(!(mask&(mask-1))){if(mask==1)return;++d;continue;}
  beg[0]=l;for(int z=0;z<27;z++)ins[z]=beg[z],beg[z+1]=beg[z]+cnt[z];
  for(int j=l;j<r;j++){int a=wi[j],z=L[a]==d?0:w[a][d]-96;wi2[ins[z]++]=a;}memcpy(wi+l,wi2+l,4*(r-l));
  for(int z=1;z<27;z++)if(cnt[z]>1)rankwords(beg[z],beg[z+1],d+1);return;
 }
}
static void names(){
 for(int i=1;i<=c;i++)wi[i-1]=i;rankwords(0,c,0);
 for(int j=0;j<c;j++){int a=wi[j],b=j?wi[j-1]:0;bool same=j&&L[b]<=L[a]&&!memcmp(w[a],w[b],L[b]);
  if(same&&L[a]==L[b]){wr[a]=wr[b];canon[a]=canon[b];}else{if(same)pf=false,nonsafe[canon[b]]=true;wr[a]=++pc;canon[a]=a;}
 }
}
static bool powers(){
 int a=1;static int pi[N];for(int i=1,k=0;i<L[a];i++){while(k&&w[a][i]!=w[a][k])k=pi[k-1];k+=w[a][i]==w[a][k];pi[i]=k;}
 int root=L[a]-pi[L[a]-1];if(L[a]%root)root=L[a];
 for(int i=1;i<=c;i++)if(canon[i]==i){if(L[i]%root||memcmp(w[a],w[i],root)||memcmp(w[i],w[i]+root,L[i]-root))return false;}
 return true;
}
// All tokens handled here belong to a prefix-free dictionary.
static void tokenorder(int l,int r,int d){
 while(r-l>1){
  if(r-l<32){sort(order+l,order+r,[&](int a,int b){int z=st[a]+d,y=st[b]+d,ae=st[a+1],be=st[b+1];while(z<ae&&y<be){int x=wr[ids[z++]],q=wr[ids[y++]];if(x!=q)return x<q;}return z==ae&&(y!=be||a<b);});return;}
  int fst=-1,mask=0;for(int j=l;j<r;j++){int a=order[j],p=st[a]+d;int z=p==st[a+1]?0:wr[ids[p]];pref[a]=z;if(fst<0)fst=z;else mask|=z^fst;}
  if(mask==0){if(!fst)return;++d;continue;}
  if(r-l>pc/8){static int hist[N];fill(hist,hist+pc+1,0);for(int j=l;j<r;j++)++hist[pref[order[j]]];int q=l;for(int z=0;z<=pc;z++){int a=hist[z];hist[z]=q;q+=a;}
   for(int j=l;j<r;j++)tmp[hist[pref[order[j]]]++]=order[j];memcpy(order+l,tmp+l,4*(r-l));}
  else {for(int shift=0;shift<18;shift+=9)if(mask&(511<<shift)){int h[512]{},q=l;for(int j=l;j<r;j++)h[(pref[order[j]]>>shift)&511]++;
   for(int&x:h){int z=x;x=q;q+=z;}for(int j=l;j<r;j++){int a=order[j];tmp[h[(pref[a]>>shift)&511]++]=a;}memcpy(order+l,tmp+l,4*(r-l));}}
  int from=l;while(from<r){int end=from+1;U v=pref[order[from]];while(end<r&&pref[order[end]]==v)end++;
   if(v&&end-from>1)tokenorder(from,end,d+1);from=end;}return;
 }
}
static int it[N],off[N];static U center;
static unsigned char* base;
static inline U word8(const unsigned char* s){U z;memcpy(&z,s,8);return z;}
static inline int lcp(const unsigned char*a,const unsigned char*b,int n){
 if(a==b)return n;U m=word8(a)^word8(b);if(m)return min(n,firstByte(m));
 if(n<=8)return n;
 if(n<=24){int x=8;for(;x<n;x+=8){m=word8(a+x)^word8(b+x);if(m)return min(n,x+firstByte(m));}return n;}
 static U keys[1<<16];static int vals[1<<16];
 unsigned x=a-base,y=b-base;if(x>y)swap(x,y);U k=(U(x)<<32)|y;
 unsigned h=((x*0x85ebca77u)^(y*0xc2b2ae3du))>>16;
 if(keys[h]==k)return vals[h];
 int s=8;if(!memcmp(a+s,b+s,n-s))s=n;
 else {for(;s+8<=n;s+=8){m=word8(a+s)^word8(b+s);if(m){s+=firstByte(m);break;}}
  while(s<n&&a[s]==b[s])s++;}
 keys[h]=k;return vals[h]=s;
}
static inline U advance8(int a){
 int i=it[a],x=off[a],end=st[a+1];
 if(i==end)return 0;int t=ids[i],s=L[t]-x;
 if(s>=8){U z=lexical(word8(w[t]+x));if(s==8)i++,x=0;else x+=8;it[a]=i;off[a]=x;return z;}
 U z=0;int h=0;
 while(i<end&&h<8){t=ids[i];s=min(8-h,L[t]-x);memcpy((unsigned char*)&z+h,w[t]+x,s);h+=s;x+=s;if(x==L[t])i++,x=0;}
 it[a]=i;off[a]=x;return lexical(z);
}
// Compare to one common pivot. LOW divergences sort by rising LCP, HIGH by falling LCP.
static U profile(int a,int v,int ii,int xx){
 int i=it[a],x=off[a],j=ii,y=xx,ie=st[a+1],je=st[v+1];U p=0;
 while(i<ie&&j<je){int s=ids[i],t=ids[j],n=min(L[s]-x,L[t]-y),h=lcp(w[s]+x,w[t]+y,n);
  p+=h;x+=h;y+=h;
  if(h<n){it[a]=i;off[a]=x;return w[s][x]<w[t][y]?p:2*center-p;}
  if(x==L[s])++i,x=0;if(y==L[t])++j,y=0;
 }
 it[a]=i;off[a]=x;return i==ie?(j==je?center:p):2*center-p;
}
static bool tailLess(int a,int v){
 int i=it[a],x=off[a],j=it[v],y=off[v],ie=st[a+1],je=st[v+1];
 while(i<ie&&j<je){int s=ids[i],t=ids[j],n=min(L[s]-x,L[t]-y),h=lcp(w[s]+x,w[t]+y,n);
  if(h<n)return w[s][x+h]<w[t][y+h];x+=n;y+=n;if(x==L[s])i++,x=0;if(y==L[t])j++,y=0;
 }return i==ie&&(j!=je||a<v);
}
static bool rangeRadix(int l,int r){
 U f=pref[order[l]],mask=0;for(int z=l+1;z<r;z++)mask|=pref[order[z]]^f;if(!mask)return false;
 int*src=order,*dst=tmp;for(int d=0;d<8;++d)if(mask&(U(255)<<(8*d))){int h[256]{},p=l;
  for(int z=l;z<r;z++)h[(pref[src[z]]>>(8*d))&255]++;
  for(int&v:h){int s=v;v=p;p+=s;}for(int z=l;z<r;z++){int a=src[z];dst[h[(pref[a]>>(8*d))&255]++]=a;}swap(src,dst);
 }if(src!=order)memcpy(order+l,tmp+l,4*(r-l));return true;
}
static void pivsort(int l,int r,bool usepivot){
 while(r-l>1){
  if(r-l<=28){sort(order+l,order+r,tailLess);return;}
  if(usepivot){int v=order[(l+r)/2];for(int i:{l,l+(r-l)/4,l+((r-l)*3)/4,r-1}){int u=order[i];if(st[u+1]-it[u]<st[v+1]-it[v])v=u;}
   int i=it[v],x=off[v];for(int z=l;z<r;z++){int a=order[z];pref[a]=profile(a,v,i,x);}
   if(!rangeRadix(l,r)&&pref[order[l]]==center)return;
  }else{
   for(int z=l;z<r;z++){int a=order[z];pref[a]=advance8(a);}
   if(!rangeRadix(l,r)){if(!(pref[order[l]]&255))return;usepivot=true;continue;}
  }
  int bl=0,br=0;for(int start=l;start<r;){int end=start+1;U v=pref[order[start]];while(end<r&&pref[order[end]]==v)end++;
   if(end-start>1&&(usepivot?v!=center:bool(v&255))){
    if(2*(end-start)>r-l)bl=start,br=end;else pivsort(start,end,!usepivot);}start=end;}
  l=bl;r=br;usepivot=!usepivot;
 }
}

static int wrfrom[N],evnum[N],vecsym[N],veccnt[N],lastcnt[N],rstart[N];static U rkey[800010];constexpr int capev=800000;
template<bool multi=false> static void rankevents(int l,int r,int d){
 while(r-l>1){
  if(r-l<=28){sort(order+l,order+r,[&](int a,int b){int x=rstart[a]+d,y=rstart[b]+d;for(;;){U j=rkey[x++],k=rkey[y++];if(j!=k)return j<k;if(multi?!j:!(j&63))return a<b;}});return;}
  for(int z=l;z<r;z++){int a=order[z];pref[a]=rkey[rstart[a]+d];}
  if(!rangeRadix(l,r)){if(multi?!pref[order[l]]:!(pref[order[l]]&63))return;++d;continue;}
  for(int s=l;s<r;){int e=s+1;U v=pref[order[s]];while(e<r&&pref[order[e]]==v)e++;
   if(e>s+1&&(multi?v!=0:bool(v&63)))rankevents<multi>(s,e,d+1);s=e;}return;
 }
}
// Encode a repeated word followed by exceptions, with symmetric order on the two sides.
static bool cyclic(int m){
 int rep=1;for(int a=2;a<=c;a++)if(L[a]>L[rep])rep=a;int n=min(128,L[rep]);if(n<16)return false;
 auto t=w[rep];int pi[128]{};for(int i=1,j=0;i<n;i++){while(j&&t[i]!=t[j])j=pi[j-1];j+=t[i]==t[j];pi[i]=j;}
 int k=n-pi[n-1];if(2*k>n)return false;
 int total=0,b0=t[0];for(int a=1;a<=c;a++)if(canon[a]==a){auto s=w[a];int j=0,e=0;wrfrom[a]=total;
  while(j<L[a]){if(s[j]!=b0){veccnt[total]=e;vecsym[total++]=s[j++];e=0;}
   else{if(k>L[a]-j||memcmp(s+j,t,k))return false;++e;j+=k;}}
  evnum[a]=total-wrfrom[a];lastcnt[a]=e;
 }
 int z=b;for(int h=0;h<m;h++){z+=evnum[ids[h]];if(z>capev)return false;}
 int p=0;for(int a=0;a<b;a++){rstart[a]=p;U e=0;
  for(int h=st[a];h<st[a+1];h++){int v=ids[h],j=wrfrom[v];for(int g=j;g<j+evnum[v];g++){
    e+=veccnt[g];int s=vecsym[g];rkey[p++]=(s<b0?e<<6:((2*center-e)<<6))|U(s-96);e=0;
   }e+=lastcnt[v];
  }rkey[p++]=e<<6;
 }rankevents(0,b,0);return true;
}

static int nxt[10000][26],nodes=1,leaves,partial[10000],after[N],efrom[N],endnode[N];static bool leafnode[10000];
static void completeTrie(int u){
 partial[u]=++leaves;
 for(int j=0;j<26;j++){int n=nxt[u][j];if(!n||leafnode[n])nxt[u][j]=-(++leaves);else completeTrie(n);}
}
// Complete a small prefix-code trie and run-length encode its output across word boundaries.
static bool multicycle(int m){
 if(c>18000)return false;
 int rep[64],per[64],weight[64]{},pri[64],ng=0;
 for(int a=1;a<=c;a++)if(canon[a]==a&&L[a]>=12){
  int n=min(800,L[a]/2);const auto s=w[a];int pi[800];pi[0]=0;
  for(int j=1,e=0;j<n;j++){while(e&&s[e]!=s[j])e=pi[e-1];e+=s[e]==s[j];pi[j]=e;}
  int k=n-pi[n-1];if(2*k>n)continue;int i=0;
  for(;i<ng;i++)if(k==per[i]&&!memcmp(w[rep[i]],s,k))break;
  if(i==ng){if(ng==64)continue;rep[i]=a;per[i]=k;pri[ng++]=i;}
  int j=n;while(j<L[a]&&s[j]==s[j-k])++j;weight[i]+=j;
 }
 sort(pri,pri+ng,[&](int a,int b){return weight[a]>weight[b];});
 int nbase=0;for(int i=0;i<ng&&nbase<24;i++){int q=pri[i],k=per[q],u=1,j=0;auto s=w[rep[q]];
  for(;j<k;j++){if(leafnode[u])break;int z=s[j]-97;if(!nxt[u][z])nxt[u][z]=++nodes;u=nxt[u][z];}
  if(j==k&&!leafnode[u]&&none_of(nxt[u],nxt[u]+26,[](int x){return x!=0;}))leafnode[u]=true,nbase++;
 }
 if(!nbase)return false;completeTrie(1);
 static int wordpos[N],saved[N],finish[N],step[N],token[N],rs[2*N],rn[2*N],rlen[2*N],rcnt[2*N],used=0;
 int packed=0;for(int v=1;v<=c;v++){wordpos[v]=packed;packed+=L[v];}
 auto prepend=[&](int sym,int head){int q=++used;rs[q]=sym;if(head&&sym==rs[head]){rcnt[q]=1+rcnt[head];rn[q]=rn[head];rlen[q]=rlen[head];}
   else{rcnt[q]=1;rn[q]=head;rlen[q]=rlen[head]+1;}return q;};
 auto suffix=[&](int v,int i,int&fin){int dep=0,head=0;auto s=w[v];int end=L[v],base=wordpos[v];fin=1;
  while(i<end){int x=base+i;if(saved[x]){fin=finish[x];head=saved[x]-1;break;}
   int u=1;while(i<end&&u>0)u=nxt[u][s[i++]-97];if(u>0){fin=u;finish[x]=u;saved[x]=1;break;}
   step[dep]=x;token[dep++]=-u;
  }
  while(dep>0){int x=step[--dep];head=prepend(token[dep],head);saved[x]=head+1;finish[x]=fin;}return head;
 };
 static int roothead[N],ckey[65536],cbeg[65536],cend[65536];
 int good=0,bad=0,rem=capev;for(int a=0;a<b;a++){
  int u=1,z=1,lim=max(28,(st[a+1]-st[a])*10);
  for(int j=st[a];j<st[a+1];j++){int v=ids[j],head;
   if(u==1){if(!roothead[v])roothead[v]=1+suffix(v,0,after[v]);head=roothead[v]-1;u=after[v];}
   else{unsigned key=v*10000u+u,slot=(key*0x85ebca77u)>>16;
    if(ckey[slot]!=int(key)){
     int i=0,end=L[v],y=u;while(i<end&&y>0)y=nxt[y][w[v][i++]-97];int h=0;
     if(y<0){int sym=-y;h=prepend(sym,suffix(v,i,y));}ckey[slot]=key;cbeg[slot]=h;cend[slot]=y;
    }
    head=cbeg[slot];u=cend[slot];
   }efrom[j]=head;z+=rlen[head];if(z>lim)break;
  }if(z>lim){wi2[bad++]=a;if(bad>b/8)return false;}
  else{wi[good++]=a;endnode[a]=u;if((rem-=z+(u!=1))<0)return false;}
 }
 int total=0;U stride=2*center+1;
 for(int q=0;q<good;q++){int a=wi[q],last=0;rstart[a]=total;U rep=0;auto flush=[&](int nx){if(last)rkey[total++]=U(last)*stride+(nx<last?rep:2*center-rep);};
  for(int j=st[a];j<st[a+1];j++)for(int e=efrom[j];e;e=rn[e]){int id=rs[e];if(id!=last){flush(id);last=id;rep=0;}rep+=rcnt[e];}
  if(endnode[a]!=1){int id=partial[endnode[a]];flush(id);last=id;rep=1;}
  flush(0);rkey[total++]=0;
 }memcpy(order,wi,4*good);if(good>1)rankevents<true>(0,good,0);
 if(bad){memcpy(order+good,wi2,4*bad);pivsort(good,b,false);
  int dst=0,lo=0;for(int j=good;j<b;j++){int h=order[j],p=lower_bound(order+lo,order+good,h,fullLess)-order;
   memcpy(tmp+dst,order+lo,4*(p-lo));dst+=p-lo;lo=p;tmp[dst++]=h;
  }memcpy(tmp+dst,order+lo,4*(good-lo));memcpy(order,tmp,4*b);
 }return true;
}

// If every possible token tuple fits a small direct table, sort one representative per observed tuple.
static int tupleid[N],firstid[N],occ[N],where[N];
static bool tuples(int maxk){
 if(pc<2)return false;int bound=1;for(int a=0;a<maxk;a++){if(bound>(b/8)/(pc+1))return false;bound*=pc+1;}
 int n=0;for(int a=0;a<b;a++){int h=0;for(int j=st[a];j<st[a+1];j++)h=h*(pc+1)+wr[ids[j]];
  if(!occ[h]){order[n++]=a;}tupleid[a]=h;++occ[h];}
 if(n>1)pivsort(0,n,false);
 int z=0;for(int j=0;j<n;){int e=j+1,g=order[j],total=occ[tupleid[g]];
  while(e<n){int v=order[e],i=st[g],jv=st[v],ie=st[g+1],ve=st[v+1],x=0,y=0;
   if(sz[v]!=sz[g])break;bool same=true;
   while(i<ie&&jv<ve){int aa=ids[i],bb=ids[jv],nn=min(L[aa]-x,L[bb]-y);
    if(lcp(w[aa]+x,w[bb]+y,nn)<nn){same=false;break;}x+=nn;y+=nn;if(x==L[aa])++i,x=0;if(y==L[bb])++jv,y=0;}
   if(!same)break;total+=occ[tupleid[v]];++e;
  }
  for(int q=j;q<e;q++)firstid[tupleid[order[q]]]=tupleid[g];where[tupleid[g]]=z;z+=total;j=e;
 }
 for(int a=0;a<b;a++)tmp[where[firstid[tupleid[a]]]++]=a;memcpy(order,tmp,b*sizeof(int));return true;
}
// Maximal dictionary names are prefix-free; merge rows that contain shorter names separately.
static bool mostlyfree(){
 int easy=0,hard=0;for(int a=0;a<b;a++){bool ok=true;for(int j=st[a];j<st[a+1];j++)ok&=!nonsafe[ids[j]];
  if(ok)++easy;else if(++hard>b/14)return false;}
 easy=hard=0;for(int a=0;a<b;a++){bool ok=true;for(int j=st[a];j<st[a+1];j++)ok&=!nonsafe[ids[j]];
  if(ok)order[easy++]=a;else wi[hard++]=a;}
 tokenorder(0,easy,0);memcpy(order+easy,wi,4*hard);pivsort(easy,b,false);
 int dst=0,lo=0;for(int j=easy;j<b;j++){int h=order[j],p=lower_bound(order+lo,order+easy,h,fullLess)-order;
  memcpy(tmp+dst,order+lo,4*(p-lo));dst+=p-lo;lo=p;tmp[dst++]=h;
 }memcpy(tmp+dst,order+lo,4*(easy-lo));memcpy(order,tmp,4*b);return true;
}
static int alf,lab[256],pw[9],flatoff[N];static unsigned short lut[65536];static unsigned char flat[8500100];
static inline int pack(const unsigned char*s,int k){
 int v=0;while(k>=2){unsigned short z;memcpy(&z,s,2);v=v*pw[2]+lut[z];s+=2;k-=2;}return k?v*alf+lab[*s]:v;
}
static void flatorder(int l,int r,int d){
 while(r-l>1){
  if(r-l<=28){sort(order+l,order+r,[&](int a,int b){int q=strcmp((char*)flat+flatoff[a]+d,(char*)flat+flatoff[b]+d);return q?q<0:a<b;});return;}
  int k=1;while(k<8&&pw[k+1]&&pw[k+1]<=min(32000,(r-l)*4))k++;
  int lim=pw[k];static int hist[32010];fill(hist,hist+lim,0);int f=-1,same=1;
  for(int z=l;z<r;z++){int a=order[z],v=pack(flat+flatoff[a]+d,k);pref[a]=v;++hist[v];if(f<0)f=v;else if(v!=f)same=0;}
  if(same){if(f%alf==0)return;d+=k;continue;}
  int q=l;for(int z=0;z<lim;z++){int h=hist[z];hist[z]=q;q+=h;}
  for(int z=l;z<r;z++){int a=order[z];tmp[hist[pref[a]]++]=a;}memcpy(order+l,tmp+l,4*(r-l));
  int bl=0,br=0;for(int start=l;start<r;){int e=start+1,f=pref[order[start]];while(e<r&&pref[order[e]]==U(f))e++;
   if(e-start>1&&f%alf){if(2*(e-start)>r-l)bl=start,br=e;else flatorder(start,e,d+k);}start=e;
  }l=bl;r=br;d+=k;
 }
}
// Literal expansion is used only when its full memory cost is bounded in advance.
static bool materialize(U total){
 if(total+8*b>8500000)return false;int mask=0;for(int a=1;a<=c;a++)for(int j=0;j<L[a];j++)mask|=1<<(w[a][j]-97);
 alf=1;for(int j=0;j<26;j++)if(mask&(1<<j))lab[97+j]=alf++;
 int letters[27]{},n=1;for(int j=0;j<26;j++)if(lab[j+97])letters[n++]=j+97;
 for(int i=0;i<n;i++)for(int j=0;j<n;j++){unsigned char in[2]={(unsigned char)letters[i],(unsigned char)letters[j]};unsigned short z;memcpy(&z,in,2);lut[z]=i*alf+j;}
 pw[0]=1;for(int k=1;k<=8&&pw[k-1]<=32000/alf;k++)pw[k]=alf*pw[k-1];
 int q=0;for(int a=0;a<b;a++){flatoff[a]=q;for(int j=st[a];j<st[a+1];j++){int v=ids[j];memcpy(flat+q,w[v],L[v]);q+=L[v];}q+=8;}
 flatorder(0,b,0);return true;
}

int main(){input();base=p;b=num();c=num();for(int i=1;i<=c;i++){while(*p<=32)p++;w[i]=p;while(*p>32)p++;L[i]=p-w[i];}
 names();bool power=powers();
 U totaltext=0;int m=0,maxk=0;for(int i=0;i<b;i++){st[i]=m;int k=num();maxk=max(k,maxk);it[i]=m;U z=0,total=0;int t=0;
  for(int h=0;h<k;h++){int v=ids[m++]=canon[num()];total+=L[v];if(t<8){int n=min(8-t,L[v]);memcpy((unsigned char*)&z+t,w[v],n);t+=n;}}
  pref[i]=lexical(z);sz[i]=total;totaltext+=total;center=max(center,total+1);order[i]=i;
 }st[b]=m;
 if(power){for(int i=0;i<b;i++)pref[i]=sz[i];radix(b);}
 else if(pf){tokenorder(0,b,0);}
 else if(!tuples(maxk)&&!mostlyfree()&&!materialize(totaltext)&&!cyclic(m)&&!multicycle(m)){
 radix(b);
 for(int i=0;i<b;){int j=i+1;U f=pref[order[i]];while(j<b&&pref[order[j]]==f)j++;
 if(j-i>1&&(f&255)){for(int q=i;q<j;q++){int u=order[q];it[u]=st[u];advance8(u);}pivsort(i,j,true);}i=j;}
 }
 char out[65536];int z=0;for(int i=0;i<b;i++){if(z+16>int(sizeof out)){fwrite(out,1,z,stdout);z=0;}z=to_chars(out+z,out+sizeof out,order[i]+1).ptr-out;out[z++]='\n';}fwrite(out,1,z,stdout);
}
