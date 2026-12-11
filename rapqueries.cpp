#include <cstdio>
#include <sys/mman.h>
#include <unistd.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <vector>
#include <charconv>
using namespace std;
constexpr int N=200005;
static unsigned char *p,*word[N];static int len[N],n,q,maxdepth;
static int off[N],sz[N],used[N],ids[N],nodeid[N];
static int L[N],ans[N],qc[N];
static int ht[1<<19],hval[1<<19],nodes;
static int ncdepth[N],pos[N],rankoff[N],keys[N];
static int f[N],fr[N],beg[N],cur[N],occ[N],at[N],lo[N],indexc[N];
static void input(){off_t bytes=lseek(0,0,SEEK_END);if(bytes>0){
 lseek(0,0,SEEK_SET);long pg=sysconf(_SC_PAGESIZE);void *z=mmap(nullptr,bytes,PROT_READ,MAP_PRIVATE,0,0);
 if(z!=MAP_FAILED){auto data=(unsigned char*)z;if(data[bytes-1]<=32||(pg>0&&bytes%pg>0&&bytes%pg<=pg-64)){p=data;return;}munmap(z,bytes);}
 }
 size_t cap=8<<20,u=0;p=(unsigned char*)malloc(cap+64);for(;;){u+=fread(p+u,1,cap-u,stdin);if(u<cap)break;cap*=2;p=(unsigned char*)realloc(p,cap+64);}memset(p+u,0,64);}
static int num(){while(*p<=32)p++;int x=*p++-'0';while(*p>32)x=10*x+*p++-'0';return x;}
static inline int endpoint(){while(*p<=32)++p;unsigned z;memcpy(&z,p,4);
 int x;
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
 if((z&0xf0f0f0f0U)==0x30303030U){z=10*(z&0x000f000fU)+((z>>8)&0x000f000fU);x=100*(z&255)+(z>>16);p+=4;}
 else
#endif
 x=*p++-'0';
 while(*p>32)x=x*10+*p++-'0';return x;}
static int child(int v,int ch){int k=v*32+ch-'a'+1;unsigned h=(unsigned(k)*2654435761u)>>(32-19);while(ht[h]&&ht[h]!=k)h=(h+1)&((1<<19)-1);if(!ht[h]){ht[h]=k;hval[h]=++nodes;}return hval[h];}
static int recval[N],recindex[N],nrecord[N];
static int qbase[N+1],qins[N],Vlight[N],lowerq[N];static uint64_t Qdata[N];
template<typename A>static inline int bestrow(const A *x,const A*y,int w){
 typedef A V __attribute__((vector_size(16),may_alias));
 V z{};for(int i=0;i<w/int(16/sizeof(A));i++){V v=((const V*)y)[i]-((const V*)x)[i];z=v>z?v:z;}A a=0;
 for(unsigned i=0;i<16/sizeof(A);i++)a=max(a,z[i]);return a;
}
template<typename A>static void rows(vector<A>&v,int w,int nb,int b,int *id,int n,int code){
 if(!w)return;v.resize((nb+1)*w);
 for(int z=0;z<nb;z++){A *dst=v.data()+(z+1)*w;memcpy(dst,dst-w,w*sizeof(A));for(int j=z*b;j<min((z+1)*b,n);j++){int a=indexc[id[j]];if((a>>20)==code)++dst[a&((1<<20)-1)];}}
}
template<typename A,int W>static void fixedrows(int t){
 int n=sz[t],po=off[t],*id=ids+po;
 A* v=(A*)malloc((n+1)*W*sizeof(A));memset(v,0,W*sizeof(A));
 typedef A V __attribute__((vector_size(16),may_alias));
 alignas(16) A one[W][W]{};for(int j=0;j<W;j++)one[j][j]=1;
 constexpr int m=W*sizeof(A)/16; V acc[m]{};
 for(int i=1;i<=n;i++){V* row=(V*)(v+i*W);const V*x=(const V*)one[id[i-1]];for(int j=0;j<m;j++)row[j]=acc[j]+=x[j];}
 for(int r=1;r<=n;r++){const A *y=v+r*W;
  for(int j=qbase[po+r-1];j<qbase[po+r];j++){
   uint64_t e=Qdata[j];const A*x=v+(e>>32)*W;ans[(unsigned)e]=bestrow(x,y,W);
  }
 }
 free(v);
}
template<typename A>static void fixed(int t,int nc){
 if(nc<=16/int(sizeof(A)))fixedrows<A,16/sizeof(A)>(t);
 else if(nc<=32/int(sizeof(A)))fixedrows<A,32/sizeof(A)>(t);
 else if(nc<=64/int(sizeof(A)))fixedrows<A,64/sizeof(A)>(t);
 else fixedrows<A,128/sizeof(A)>(t);
}
void solve(int t){
 int n=sz[t],*id=ids+off[t],nc=ncdepth[t];
 fill(f,f+nc,0);for(int i=0;i<n;++i)++f[id[i]];
 int mx=*max_element(f,f+nc);
 // Small palettes need only two SIMD prefix rows per query.
 if(nc<=32){if(mx<=127)fixed<signed char>(t,nc);else if(mx<=32767)fixed<short>(t,nc);else fixed<int>(t,nc);return;}
 int F=min(2048,mx),h=0,n8=0,n16=0,n32=0;
 fill(fr,fr+F+1,0);for(int j=0;j<nc;j++){if(f[j]<=F)fr[f[j]]++;if(f[j]<=255)n8++;else if(f[j]<=65535)n16++;else n32++;}
 int nextfreq[2049],nxt=1<<25;for(int j=0;j<nc;j++)if(f[j]>F)nxt=min(nxt,f[j]);
 for(int k=F;k>=1;k--){nextfreq[k]=nxt;if(fr[k])nxt=k;}
 long long work=0;double bestcost=1e100;
 for(int k=0;k<=F;k++){
  if(k){if(!fr[k])continue;work+=(long long)fr[k]*k*(k+1)/2;if(k<=255)n8-=fr[k];else n16-=fr[k];}
  if(k&&25LL*nextfreq[k]<28LL*k)continue;
  double cost=0.1*work+qc[t]*(n8/16.0+n16/8.0+n32/4.0+(k?1.5:0));
  if(cost<bestcost){bestcost=cost;h=k;}
 }
 int nb=0,ns=0,nw=0;beg[0]=0;
 for(int j=0;j<nc;j++){beg[j+1]=beg[j]+f[j];cur[j]=beg[j+1];indexc[j]=f[j]<=h?-1:f[j]<=255?nb++:f[j]<=65535?(1<<20)+ns++:(2<<20)+nw++;}
 for(int j=0;j<n;j++){int c=id[j];lo[j]=beg[c];at[j]=--cur[c];occ[at[j]]=j+1;}
 nb=(nb+15)&~15;ns=(ns+7)&~7;nw=(nw+3)&~3;
 int shift=0;while(((long long)n*(nb+2*ns+4*nw)>>shift)>3500000)++shift;
 int B=1<<shift,blocks=(n+B-1)/B;
 vector<unsigned char> hb,cb(nb);vector<uint16_t> hs,cs(ns);vector<unsigned> hw,cw(nw);
 rows(hb,nb,blocks,B,id,n,0);rows(hs,ns,blocks,B,id,n,1);rows(hw,nw,blocks,B,id,n,2);
 // For a light color, record high values of A_i-i, where A_i counts prior anchors.
 int anchor=max_element(f,f+nc)-f,anchorSeen=0,active=0;bool clip=h&&h<mx;
 if(clip)fill(nrecord,nrecord+nc,0);
 fill(Vlight,Vlight+h+2,0);
 for(int r=0;r<=n;r++){
  if(r){int c=id[r-1],v=indexc[c];anchorSeen+=c==anchor;if(v<0){
    int *x=occ+at[r-1],*y=Vlight+1,F=beg[c+1]-at[r-1],k=0;
    // Earlier occurrences before the first record >= d cannot beat the anchor.
    if(clip){int ord=F-1,d=anchorSeen-ord,base=beg[c],cnt=nrecord[c];
     if(!cnt||recval[base+cnt-1]<d){recval[base+cnt]=d;recindex[base+cnt]=ord;++nrecord[c];F=1;}
     else{int a=base+cnt-1;
      if(a>base&&recval[a-1]>=d){--a;if(a>base&&recval[a-1]>=d)a=lower_bound(recval+base,recval+a,d)-recval;}
      F=ord-recindex[a]+1;
     }
    }
    active=max(active,F);
    using V=int __attribute__((vector_size(16),aligned(1),may_alias));
    constexpr int G=8;
    for(;k+G<=F;k+=G)if(x[k]>y[k+G-1]){
     for(int d=0;d<G;d+=4){V a=*(const V*)(x+k+d),b=*(const V*)(y+k+d);*(V*)(y+k+d)=a>b?a:b;}
    }
    for(;k<F;k++)y[k]=max(y[k],x[k]);
   }else if(v>>20==0)++cb[v];else if(v>>20==1)++cs[v&((1<<20)-1)];else ++cw[v&((1<<20)-1)];}
  // A rounded-up left endpoint at an earlier sweep row gives a safe lower bound.
  if(h&&!(r&127)){int k=active;for(int l=0;l<=r+128;l+=128){while(k>0&&Vlight[k]<=l)--k;lowerq[l>>7]=k;}}
  if(!r)continue;
  for(int j=qbase[off[t]+r-1];j<qbase[off[t]+r];j++){uint64_t entry=Qdata[j];int l=entry>>32,u=unsigned(entry),a=(l+B-1)>>shift,best=0;

   if(a*B<=r){
    if(nb)best=max(best,bestrow(hb.data()+a*nb,cb.data(),nb));
    if(ns)best=max(best,bestrow(hs.data()+a*ns,cs.data(),ns));
    if(nw)best=max(best,bestrow(hw.data()+a*nw,cw.data(),nw));
   }
   if(best<active&&Vlight[best+1]>l){int k=max(best+1,lowerq[(l>>7)+1]);
    for(int z=0;z<3&&k<active&&Vlight[k+1]>l;z++)++k;
    if(k<active&&Vlight[k+1]>l){int hi=active+1;while(k+1<hi){int m=(k+hi)/2;if(Vlight[m]>l)k=m;else hi=m;}}
    best=k;
   }
   if(shift)for(int z=l;z<min(a*B,r);z++){int k=at[z]-best;while(k>=lo[z]&&occ[k]<=r){k--;best++;}}
   ans[u]=best;
  }
 }
}
static uint64_t *bits[N];static int visits[N],wb;
static void rankprep(int t){auto a=(uint64_t*)calloc(wb,12);bits[t]=a;auto b=(int*)(a+wb);
 for(int j=off[t];j<off[t+1];j++){int x=pos[j];a[x>>6]|=1ULL<<(x&63);}
 int v=0;for(int z=0;z<wb;z++){b[z]=v;v+=__builtin_popcountll(a[z]);}
}
static inline int rankat(const uint64_t *a,int x){int k=x>>6;return ((const int*)(a+wb))[k]+__builtin_popcountll(a[k]&((1ULL<<(x&63))-1));}
int main(){input();n=num();for(int i=0;i<n;i++){while(*p<=32)p++;word[i]=p;while(*p>32)p++;len[i]=p-word[i];maxdepth=max(maxdepth,len[i]);sz[len[i]]++;}
 for(int t=maxdepth;t;t--)sz[t]+=sz[t+1];
 for(int t=1;t<=maxdepth;t++)off[t+1]=off[t]+sz[t];
 int total=off[maxdepth+1],dr=0;
 for(int t=1;t<=maxdepth;t++)if(sz[t]!=n&&n>=32&&8LL*sz[t]>=n){rankoff[t]=dr+1;dr+=n+1;}
 vector<int> prefix(dr);
 static int shallow[26+676+17576];constexpr int start[]={0,0,26,702};
 for(int i=0;i<n;i++){int d=len[i],code=0,t=1;
  for(;t<=min(d,3);t++){code=26*code+word[i][d-t]-'a';int &a=shallow[start[t]+code];if(!a)a=++ncdepth[t];int j=off[t]+used[t]++;ids[j]=a-1;if(sz[t]!=n)pos[j]=i;}
  int v=200001+code;
  for(;t<=d;t++){v=child(v,word[i][d-t]);if(!nodeid[v])nodeid[v]=++ncdepth[t];int j=off[t]+used[t]++;ids[j]=nodeid[v]-1;if(sz[t]!=n)pos[j]=i;}
 }
 // Turn the dense eligibility layers into rank dictionaries.
 for(int t=1;t<=maxdepth;t++)if(rankoff[t]){int *a=prefix.data()+rankoff[t]-1;for(int j=off[t];j<off[t+1];j++)a[pos[j]+1]=1;for(int i=0;i<n;i++)a[i+1]+=a[i];}
 q=num();wb=n/64+1;
 for(int u=0;u<q;u++){int l=endpoint()-1,r=endpoint(),t=num();if(t>maxdepth)continue;
  if(sz[t]!=n){
   if(rankoff[t]){const int *a=&prefix[rankoff[t]-1];l=a[l];r=a[r];}
   else if(bits[t]||sz[t]>=max(32,n/256)||++visits[t]>=max(32,n/512)){
    if(!bits[t])rankprep(t);l=rankat(bits[t],l);r=rankat(bits[t],r);
   }else{const int *a=pos+off[t];l=lower_bound(a,a+sz[t],l)-a;r=lower_bound(a+l,a+sz[t],r)-a;}
  }
  if(l==r||ncdepth[t]==1||ncdepth[t]==sz[t]){ans[u]=ncdepth[t]==1?r-l:int(r>l);continue;}
  int k=off[t]+r-1;keys[u]=k+1;L[u]=l;++qbase[k+1];++qc[t];
 }
 for(int k=0;k<total;k++){qbase[k+1]+=qbase[k];qins[k]=qbase[k];}
 for(int i=0;i<q;i++)if(keys[i])Qdata[qins[keys[i]-1]++]=(uint64_t(L[i])<<32)|unsigned(i);
 for(int t=1;t<=maxdepth;t++)if(qc[t])solve(t);
 static uint64_t small[4096];static unsigned char bytes[4096];
 if(q>=4096)for(int j=0;j<4096;j++){char *b=(char*)(small+j),*e=to_chars(b,b+6,j).ptr;*e++='\n';bytes[j]=e-b;}
 char out[65536];int z=0;for(int u=0;u<q;u++){if(z+16>int(sizeof out)){fwrite(out,1,z,stdout);z=0;}
  if(q>=4096&&ans[u]<4096){memcpy(out+z,small+ans[u],8);z+=bytes[ans[u]];}
  else{z=to_chars(out+z,out+sizeof out,ans[u]).ptr-out;out[z++]='\n';}
 }fwrite(out,1,z,stdout);
}
