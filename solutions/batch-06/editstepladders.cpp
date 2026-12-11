#include <cstdio>
#include <cstring>
#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>
using namespace std;
using u64=uint64_t;
constexpr int N=50002;
u64 p[N],q[N],rp[N],rq[N];int n,L[N],o[N],scratch[N];
unsigned char word[N][16];unsigned mask[17][16],global;int counts[17];
int pre[N],previous[N*33],ids[N][33],cnt[N],dp[N];
int uid,freq[26],cword[N],keyid[1<<17],xd[N],xe[N*16],xn[N*16],ec;unsigned letterset[N];unsigned short allbin[13][1<<17];auto &d2=allbin[0];
vector<int> F[17],R[17];
template<int bits> void grouped(const vector<int>&vocab,unsigned alphabet){
 int n=vocab.size();for(int k=0;k<=16;k++){F[k].clear();R[k].clear();}
 int rank[26]={};for(int c=0,k=1;c<26;c++)if(alphabet>>c&1)rank[c]=k++;
 for(int u:vocab){
  int l=L[u];
  if constexpr(bits==5){
   int a=min(l,12);u64 x=0,y=0;for(int j=0;j<a;j++){x=x*32+(word[u][j]+1);y=y*32+(word[u][l-1-j]+1);}
   p[u]=x<<(64-5*a);rp[u]=y<<(64-5*a);x=y=0;
   for(int j=12;j<l;j++){x=x*32+(word[u][j]+1);y=y*32+(word[u][l-1-j]+1);}
   if(l>12){q[u]=x<<(64-5*(l-12));rq[u]=y<<(64-5*(l-12));}
  }else{
   u64 x=0,y=0;for(int j=0;j<l;j++){u64 v=rank[word[u][j]];x=(x<<bits)|v;y|=v<<(bits*j);}p[u]=x<<(64-bits*l);rp[u]=y<<(64-bits*l);
  }
  F[l].push_back(u);F[l-1].push_back(u);
 }
 copy(vocab.begin(),vocab.end(),o);
 if constexpr(bits<=4){
  static int count[4096];int* a=o,*b=scratch;
  for(int z=64-bits*16;z<64;z+=12){
   fill(count,count+4096,0);for(int j=0;j<n;j++)count[(rp[a[j]]>>z)&4095]++;
   int sum=0;for(int j=0;j<4096;j++){int old=count[j];count[j]=sum;sum+=old;}
   for(int j=0;j<n;j++){int u=a[j];b[count[(rp[u]>>z)&4095]++]=u;}swap(a,b);
  }if(a!=o)copy(a,a+n,o);
 }else{
  auto less=[](int a,int b){return rp[a]!=rp[b]?rp[a]<rp[b]:rq[a]<rq[b];};
  if(n<1800)sort(o,o+n,less);else{
   static unsigned key[N];static int hist[1<<14];int *a=o,*b=scratch;
   for(int u:vocab)key[u]=rp[u]>>34;
   for(int z:{0,14,28}){int w=z==28?4:16384;fill(hist,hist+w,0);for(int j=0;j<n;j++)hist[key[a[j]]>>z&(w-1)]++;
    int sum=0;for(int j=0;j<w;j++){int t=hist[j];hist[j]=sum;sum+=t;}for(int j=0;j<n;j++){int u=a[j];b[hist[key[u]>>z&(w-1)]++]=u;}swap(a,b);}
   if(a!=o)copy(a,a+n,o);for(int j=0;j<n;){int k=j+1;while(k<n&&key[o[k]]==key[o[j]])k++;if(k>j+1)sort(o+j,o+k,less);j=k;}
  }
 }
 auto pref=[](int a,int b){if constexpr(bits==5){u64 d=p[a]^p[b];return d?countl_zero(d)/5:12+countl_zero(q[a]^q[b])/5;}else return countl_zero(p[a]^p[b])/bits;};
 auto suff=[](int a,int b){if constexpr(bits==5){u64 d=rp[a]^rp[b];return d?countl_zero(d)/5:12+countl_zero(rq[a]^rq[b])/5;}else return countl_zero(rp[a]^rp[b])/bits;};
 for(int j=0;j<n;j++){int u=o[j];R[L[u]].push_back(u);R[L[u]-1].push_back(u);}

 for(int h=0;h<=15;h++){
  auto &f=F[h],&r=R[h];int m=f.size();if(m<2||!counts[h+1])continue;
  for(int j=0,z=0;j<m;j++){int t=j+1<m?pref(f[j],f[j+1]):0;pre[f[j]]=max(z,t);z=t;}
  int start[17]={};start[0]=++uid;
  for(int j=0,z=0;j<m;j++){
   int u=r[j],t=j+1<m?suff(u,r[j+1]):0;int lo=max(0,h-pre[u]),hi=min(h,max(z,t));
   for(int k=z+1;k<=min(h,t);k++)start[k]=++uid;
   for(int k=lo;k<=hi;k++)ids[u][cnt[u]++]=start[k] | (((h-k)*bits+(bits==5&&h-k>12?4:0))<<21);z=t;
  }
 }
}
void prep(const vector<int>&v,unsigned m){int a=popcount(m);if(v.size()<2)return;
 if(a<=3)grouped<2>(v,m);else if(a<=7)grouped<3>(v,m);else if(a<=15)grouped<4>(v,m);else grouped<5>(v,m);
}
int code2(const unsigned char*w,int l,int b){int k=1<<l;for(int j=0;j<l;j++)k|=(w[j]==b)<<j;return k;}
int calc2(int k,int l,const unsigned short*d2){unsigned short x=0;for(int j=0;j<=l;j++){int t=1<<j,low=k&(t-1),high=k-low;if(j<l){x=max(x,d2[k^t]);x=max(x,d2[low|((k>>(j+1))<<j)]);}if(l<16){int b=low+high*2;x=max(x,max(d2[b],d2[b+t]));}}return x;}
int pool[1<<17];bool hashed;
int hslot(const unsigned char*w,int l){u64 a,b;memcpy(&a,w,8);memcpy(&b,w+8,8);a^=rotl(b,27)^u64(l)*0x9e3779b97f4a7c15ULL;a^=a>>29;a*=0xbf58476d1ce4e5b9ULL;a^=a>>31;int t=a&131071;while(pool[t]&&(L[pool[t]]!=l||memcmp(word[pool[t]],w,16)))t=(t+1)&131071;return t;}
int lookup(const vector<int>&v,const unsigned char*w,int l){
 if(hashed)return pool[hslot(w,l)];
 int a=0,b=v.size();while(a<b){int j=(a+b)/2,u=v[j];int cmp=memcmp(word[u],w,min(L[u],l));if(!cmp)cmp=L[u]-l;if(cmp<0)a=j+1;else if(cmp>0)b=j;else return u;}return 0;
}
void edge(int u,int v){if(!v)return;if(u>v)swap(u,v);++ec;xe[ec]=v;xn[ec]=xd[u];xd[u]=ec;}
int solve(int alph){
 int order[26];for(int c=0;c<26;c++)order[c]=c;sort(order,order+26,[](int a,int b){return freq[a]>freq[b];});
 int pairs[26][26]={},one[26]={};unsigned component[26]={};
 for(int u=1;u<=n;u++){
  unsigned m=letterset[u];int a=countr_zero(m);component[a]|=m;
  if(has_single_bit(m))one[a]++;else if(has_single_bit(m&(m-1)))pairs[a][countr_zero(m&(m-1))]++;
 }
 unsigned all=global,parts[26]={};int seg=0;
 while(all){unsigned cur=all&-all,old;do{old=cur;for(int j=0;j<26;j++)if(component[j]&cur)cur|=component[j];}while(cur!=old);parts[seg++]=cur;all&=~cur;}
 bool small=seg>1;for(int j=0;j<seg;j++)small&=popcount(parts[j])<=2;
 if(small){
  int who[26],high[26],rows=0;for(int j=0;j<seg;j++)for(unsigned m=parts[j];m;m&=m-1){int c=countr_zero(m);who[c]=popcount(parts[j])==1?-1:rows;high[c]=31-countl_zero(parts[j]);if(popcount(parts[j])==2&&has_single_bit(m))rows++;}
  unsigned short unary[26][17]={};int single=0,best=0;
  for(int u=1;u<=n;u++){int c=word[u][0],r=who[c],l=L[u],x;
   if(r<0){x=max(int(unary[c][l-1]),l==1?single:0)+1;unary[c][l]=x;}
   else{int k=code2(word[u],l,high[c]);x=max(calc2(k,l,allbin[r]),l==1?single:0)+1;allbin[r][k]=x;}
   if(l==1)single=x;best=max(best,x);
  }return best;
 }
 int ba=0,bb=1,bc=0;for(int a=0;a<26;a++)for(int b=a+1;b<26;b++){int v=pairs[a][b]+one[a]+one[b];if(v>bc){bc=v;ba=a;bb=b;}}
 unsigned core=0;if(bc*5>=n){core=(1u<<ba)|(1u<<bb);order[1]=bb;}
 for(int k:{3,7,15}){if(core)break;if(k>=alph)break;unsigned m=0;for(int j=0;j<k;j++)m|=1u<<order[j];int count=0;for(int u=1;u<=n;u++)count+=!(letterset[u]&~m);
  if(count*(k==2?5:k==3?2:4)>=n*(k<=3?1:3)){core=m;break;}}
 vector<int>v,g;unsigned gout=0;for(int u=1;u<=n;u++){if(core&&!(letterset[u]&~core))v.push_back(u);else{g.push_back(u);gout|=letterset[u];}}
 prep(g,gout);
 if(core){bool binary=popcount(core)==2;
  if(binary){for(int u:v){int k=cword[u]=code2(word[u],L[u],order[1]);keyid[k]=u;}}
  else{prep(v,core);int work=0;for(int u:g)work+=has_single_bit(letterset[u]&~core);if(work*popcount(core)>max(128,(int)v.size()/17)){hashed=true;for(int u:v)pool[hslot(word[u],L[u])]=u;}}
  for(int u:g){
   if(!has_single_bit(letterset[u]&~core))continue;int j=-1,l=L[u];for(int i=0;i<l;i++)if(!(core>>word[u][i]&1)){if(j>=0){j=-2;break;}j=i;}if(j<0)continue;
   if(binary){int t=1<<j,k=code2(word[u],l,order[1])&~t;
    edge(u,keyid[k]);edge(u,keyid[k+t]);if(l>1)edge(u,keyid[(k&(t-1))|((k>>(j+1))<<j)]);continue;
   }
   unsigned char w[16];memcpy(w,word[u],16);
   for(unsigned m=core;m;m&=m-1){w[j]=countr_zero(m);edge(u,lookup(v,w,l));}
   memmove(w+j,w+j+1,l-j-1);w[l-1]=0;if(l>1)edge(u,lookup(v,w,l-1));
  }
 }
 int best=0;for(int u=1;u<=n;u++){
  int x=dp[u];if(cword[u])x=max(x,calc2(cword[u],L[u],d2));
  for(int j=0;j<cnt[u];j++){int sig=ids[u][j],&v=previous[sig&((1<<21)-1)],b=sig>>21;
   if(v&&(b<=64?countl_zero(p[v]^p[u])>=b:p[v]==p[u]&&countl_zero(q[v]^q[u])>=b-64))x=max(x,dp[v]);v=u;}
  dp[u]=x+1;if(cword[u])d2[cword[u]]=x+1;best=max(best,dp[u]);for(int e=xd[u];e;e=xn[e])dp[xe[e]]=max(dp[xe[e]],dp[u]);
 }return best;
}
int main(){
 static unsigned char buf[1<<20];int carry=0;
 for(;;){
  int z=fread(buf+carry,1,sizeof buf-1-carry,stdin),sz=z+carry,stop=sz;
  if(z==int(sizeof buf)-1-carry)while(stop&&buf[stop-1]>32)--stop;
  unsigned char saved=buf[stop];buf[stop]=0;int j=0;
  while(j<stop){while(j<stop&&buf[j]<=32)j++;if(j==stop)break;
   int u=++n,l=0;unsigned m=0;do{int c=buf[j++]-'a';word[u][l++]=c;m|=1u<<c;}while(buf[j]>32);
   L[u]=l;counts[l]++;letterset[u]=m;global|=m;
  }
  buf[stop]=saved;carry=sz-stop;if(carry)memmove(buf,buf+stop,carry);if(z==0||sz<int(sizeof buf)-1)break;
 }
 for(int u=1;u<=n;u++)for(unsigned m=letterset[u];m;m&=m-1)freq[countr_zero(m)]++;
 int alph=popcount(global);
 static unsigned short direct[1<<21];unsigned char digit[26]={};
 if(alph<=2){
  int rank=0;for(int a=0;a<26;a++)if(global>>a&1)digit[a]=rank++;
  int best=0;
  for(int u=1;u<=n;u++){
   int l=L[u],k=1<<l;for(int j=0;j<l;j++)k|=digit[word[u][j]]<<j;
   unsigned short x=0;for(int j=0;j<=l;j++){
    int t=1<<j,low=k&(t-1),high=k-low;
    if(j<l){x=max(x,direct[k^t]);x=max(x,direct[low|((k>>(j+1))<<j)]);}
    if(l<16){int b=low+high*2;x=max(x,max(direct[b],direct[b+t]));}
   }
   direct[k]=x+1;best=max(best,(int)x+1);
  }printf("%d\n",best);return 0;
 }
 for(int l=1;l<=16;l++)if(counts[l]==n){
  for(int u=1;u<=n;u++)for(int j=0;j<l;j++)mask[l][j]|=1u<<word[u][j];
  unsigned long long size=1;int stride[16],a[16],rnk[16][26]={};
  for(int j=0;j<l;j++){stride[j]=min(size,1ULL<<21);a[j]=popcount(mask[l][j]);size=min(1ULL<<22,size*a[j]);
   for(int z=0,k=0;z<26;z++)if(mask[l][j]>>z&1)rnk[j][z]=k++;}
  if(size>0&&size<=(1<<21)){
   int best=0;
   for(int u=1;u<=n;u++){int v=0;for(int j=0;j<l;j++)v+=stride[j]*rnk[j][word[u][j]];
    unsigned short x=0;for(int j=0;j<l;j++)for(int k=1,e=rnk[j][word[u][j]];k<=e;k++)x=max(x,direct[v-k*stride[j]]);
    direct[v]=x+1;best=max(best,(int)x+1);
   }printf("%d\n",best);return 0;
  }
 }
 int best=solve(alph);printf("%d\n",best);
}
