#include <cstdio>
#include <algorithm>
#include <array>
#include <vector>
#include <bit>
using namespace std;
using U=unsigned long long;
using T=array<unsigned,2>;
int C[31][31],n,m,score[12],R[12],G[30],cnt[30],bm[30];
U key[30],target;
vector<T> meta[4][31];vector<U> kk[4][31];int cap[4];
int hsz,total,witness;
void chunks(int d,int l,int r,int w,int lim,U v,int mul,int bits){
 if(l==r){kk[d][w].push_back(v);meta[d][w].push_back({(unsigned)mul,(unsigned)bits});return;}
 int j=G[l],b=bm[j],k=0;
 for(;k<=cnt[j]&&w+k<=lim;k++){
  chunks(d,l+1,r,w+k,lim,v,mul*C[cnt[j]][k],bits);
  int t=b&-b;b-=t;bits|=t;v+=key[j];
 }
}
long long setup(int d,int* gs,int num,int q){
 int l=0,r=num,sum[2]={},a[30];
 sort(gs,gs+num,[](int i,int j){return cnt[i]>cnt[j];});
 for(int j=0;j<num;j++){int t=gs[j];if(sum[0]<=sum[1]){a[l++]=t;sum[0]+=cnt[t];}
   else{a[--r]=t;sum[1]+=cnt[t];}}
 for(int i=0;i<num;i++)G[i]=a[i];
 for(int s=0;s<2;s++){int k=d+s;cap[k]=sum[s];
  for(int h=0;h<=sum[s];h++){kk[k][h].clear();meta[k][h].clear();}
  chunks(k,s?l:0,s?num:l,0,q<0?m:q,0,1,0);}
 long long sz=0;
 for(int h=0;h<=sum[0];h++)for(int k=0;k<=sum[1];k++)if(q<0||h+k==q)
  sz+=kk[d][h].size()*kk[d+1][k].size();return sz;
}
U pairsTab[131072][2];unsigned tag[131072];
template<bool build> void join(int d,int q){
 for(int h=0;h<=cap[d];h++) for(int k=q<0?0:max(0,q-h);k<=cap[d+1]&&(q<0||h+k<=q);k++){
  if(q>=0&&h+k!=q)continue;
  auto &a=kk[d][h],&b=kk[d+1][k];auto &ma=meta[d][h],&mb=meta[d+1][k];
  for(size_t i=0;i<a.size();i++)for(size_t j=0;j<b.size();j++){
   U v=a[i]+b[j];if(!build)v=target-v;
   v+=0x9e3779b97f4a7c15ULL;int t=v>>(64-hsz),mask=(1<<hsz)-1;
   unsigned sig=unsigned(v)|1u;while(tag[t]&&(tag[t]!=sig||pairsTab[t][0]!=v))t=(t+1)&mask;
   if(build){if(!tag[t]){tag[t]=sig;pairsTab[t][0]=v;pairsTab[t][1]=ma[i][1]|mb[j][1];}
    pairsTab[t][1]+=U(ma[i][0]*mb[j][0])<<32;}
   else if(tag[t]){total+=int(pairsTab[t][1]>>32)*ma[i][0]*mb[j][0];witness=(int)(unsigned)pairsTab[t][1]|ma[i][1]|mb[j][1];}
  }
 }
}
int rs[12],goals[12],steps;bool expired;
U guards,fifteens,sumb[4][256],val[30];int unions[4096],refs;
int pc(int x){return __builtin_popcount((unsigned)x);}
U bitsum(unsigned x){return sumb[0][x&255]+sumb[1][x>>8&255]+sumb[2][x>>16&255]+sumb[3][x>>24];}
int zmask(U x){
 U a=(~(x+fifteens)&guards)>>4;
 a=(a|a>>4)&0x300c0300c0300c03ULL;
 a=(a|a>>8)&0xf0000f0000f0000fULL;
 a=(a|a>>16)&0xff00000000ffULL;
 return int(a|a>>32)&4095;
}
int walk(int av,int w,int num,int k,U need,U spare){
 if(++steps>9000){expired=true;return 0;}
 while(true){
  if(k<0||k>num)return 0;
  if(!(av&refs)){
   if(C[num][k]==1)witness=w|(k?av:0);
   return C[num][k];
  }
  int no=unions[zmask(need)]&av,yes=unions[zmask(spare)]&av;
  if(!k)no=av;if(k==num)yes=av;
  if(no&yes)return 0;
  if(no|yes){
   U u=bitsum(yes),v=bitsum(no);if(((guards+need-u)&(guards+spare-v)&guards)!=guards)return 0;
   need-=u;spare-=v;av^=yes|no;w|=yes;num-=pc(no|yes);k-=pc(yes);continue;
  }
  int b=av&-av,i=countr_zero((unsigned)b);U u=val[i];
  int x=walk(av^b,w|b,num-1,k-1,need-u,spare);
  if(expired)return 0;return x+walk(av^b,w,num-1,k,need,spare-u);
 }
}
// For row vectors near a common center, condition on total weight.
int sparse(){
 unsigned aligned[12],base=0;
 for(int j=0;j<n;j++)aligned[j]=R[j]^((pc(R[j]^R[0])>m/2)?(1<<m)-1:0);
 for(int b=0;b<m;b++){int v=0;for(int j=0;j<n;j++)v+=(aligned[j]>>b)&1;if(v>n/2)base|=1u<<b;}
 int lo=0,hi=m,par=0,mx=0,order[30],deg[30]={};U sz=0;
 for(int j=0;j<n;j++){
  rs[j]=R[j]^base;int d=pc(rs[j]),e=m-score[j];
  if(d>m/2){rs[j]^=(1<<m)-1;d=m-d;e=m-e;}
  goals[j]=d-e;lo=max(lo,abs(e-d));hi=min(hi,min(e+d,2*m-e-d));par=(e+d)&1;mx=max(mx,d);
  sz|=U(d)<<(5*j);
 }
 if(mx>9)return -1;
 bool disjoint=true;int occupied=0,rep[12],num=0;
 for(int j=0;j<n;j++){bool same=false;for(int a=0;a<num;a++)if(rs[j]==rs[rep[a]]){same=true;if(goals[j]!=goals[rep[a]])return 0;}
  if(same)continue;if(occupied&rs[j]){disjoint=false;break;}occupied|=rs[j];rep[num++]=j;}
 if(disjoint){int ans=0;if((lo&1)!=par)lo++;
  for(int t=lo;t<=hi;t+=2){int k=t,mask=0;long long ways=1;
   for(int a=0;a<num;a++){int j=rep[a],v=(goals[j]+t)/2;if(v){int q=rs[j];for(int c=0;c<v;c++){mask|=q&-q;q&=q-1;}}k-=v;ways*=C[pc(rs[j])][v];}
   int rest=((1<<m)-1)^occupied;if(k<0||k>pc(rest))continue;ways*=C[pc(rest)][k];
   if(ways==1){for(int c=0;c<k;c++){mask|=rest&-rest;rest&=rest-1;}witness=base^mask;}ans+=ways;
  }return ans;}
 for(int i=0;i<m;i++){order[i]=i;for(int j=0;j<n;j++)deg[i]+=(rs[j]>>i)&1;}
 stable_sort(order,order+m,[&](int a,int b){return deg[a]>deg[b];});
 int newrow[12]={};refs=0;
 for(int i=0;i<m;i++){U u=0;int t=order[i];for(int j=0;j<n;j++)if(rs[j]>>t&1){u|=1ULL<<(5*j);newrow[j]|=1<<i;}
  val[i]=u;if(u)refs|=1<<i;}
 for(int d=0;d<4;d++)for(int x=1;x<(1<<min(8,max(0,m-8*d)));x++)sumb[d][x]=sumb[d][x&(x-1)]+val[8*d+countr_zero((unsigned)x)];
 guards=0;for(int i=0;i<n;i++)guards|=16ULL<<(5*i);fifteens=guards-(guards>>4);
 for(int i=1;i<(1<<n);i++)unions[i]=unions[i&(i-1)]|newrow[countr_zero((unsigned)i)];
 if((lo&1)!=par)lo++;long long result=0;steps=0;expired=false;
 for(int t=lo;t<=hi;t+=2){U need=0;for(int j=0;j<n;j++)need|=U((goals[j]+t)/2)<<(5*j);
   result+=walk((1<<m)-1,0,m,t,need,sz-need);if(expired)return -1;}
 int v=base;for(int b=witness&((1<<m)-1);b;b&=b-1)v^=1<<order[countr_zero((unsigned)b)];witness=v;
 return result;
}

int PC[32768],head[32768],nextkey[32768],pm[2][32768];
U hk[2][32768];
int ones(int a){return PC[a&32767]+PC[(unsigned)a>>15];}
// Lift an invertible binary minor to arithmetic modulo 2^64. Hash only filters; verify every full witness.
int proj(int base,int h){
 int piv[30]={},rk=0;
 for(int i=0;i<n;i++){int v=i==base?(1<<m)-1:R[i]^R[base];while(v){int k=countr_zero((unsigned)v);if(!piv[k]){piv[k]=v;rk++;break;}v^=piv[k];}}
 if(rk<n-1)return -1;
 int P[30];U mat[12][31]={};
 for(int j=0;j<n;j++){
  int row=j==base?(1<<m)-1:R[j]^R[base];
  for(int x=row;x;x&=x-1)mat[j][countr_zero((unsigned)x)]=1;
  mat[j][m]=j==base?m-score[j]:(ones(row)-score[base]+score[j])/2;
 }
 for(int i=0;i<m;i++)P[i]=i;
 for(int k=0;k<h;k++){
  int r=k,c=k;while(c<m){for(r=k;r<n;r++)if(mat[r][c]&1)break;if(r<n)break;c++;}
  if(c==m)return -1;
  if(c!=k){for(int j=0;j<n;j++)swap(mat[j][c],mat[j][k]);swap(P[c],P[k]);}
  if(r!=k)for(int j=k;j<=m;j++)swap(mat[k][j],mat[r][j]);
  U a=mat[k][k],v=a;for(int z=0;z<5;z++)v*=2-v*a;
  for(int j=k;j<=m;j++)mat[k][j]*=v;
  for(int i=0;i<n;i++)if(i!=k&&mat[i][k]){U q=mat[i][k];for(int j=k;j<=m;j++)mat[i][j]-=q*mat[k][j];}
 }
 U hash[31]={},seed=0x9e3779b97f4a7c15ULL;int bl[31]={},z=0;
 for(int i=h;i<n;i++){
   seed=seed*0xd6e8feb86659fd93ULL+0xe7037ed1a0b428dbULL;
   U w=seed^(seed>>26);for(int j=h;j<=m;j++)hash[j]+=w*mat[i][j];
 }
 for(int j=h;j<=m;j++){
   if(j<m){z+=!hash[j];bl[j]=1<<P[j];}
   for(int i=0;i<h;i++)if(mat[i][j]&1)bl[j]^=1<<P[i];
 }
 if(z>6)return -1;
 int a=(m-h)/2,b=m-h-a;if(b>15)return -1;
 for(int d=0;d<2;d++)for(int k=0;k<(d?b:a);k++){
  U v=hash[h+(d?a:0)+k];int t=bl[h+(d?a:0)+k],s=1<<k;
  for(int j=0;j<s;j++){hk[d][s+j]=hk[d][j]+v;pm[d][s+j]=pm[d][j]^t;}
 }
 int lim=1<<a,lim2=1<<b,sh=64-min(15,a+1);fill(head,head+(1<<(64-sh)),-1);
 for(int j=0;j<lim;j++){int t=hk[0][j]>>sh;nextkey[j]=head[t];head[t]=j;}
 int fixed=bl[m]^R[base],sol=0,budget=2*(lim+lim2)+100;
 for(int k=0;k<lim2;k++){
  U v=hash[m]-hk[1][k];int t=v>>sh;
  for(int j=head[t];j>=0;j=nextkey[j])if(hk[0][j]==v){
   if(--budget<0)return -1;
   int x=fixed^pm[0][j]^pm[1][k],i=0;
   while(i<n&&ones(x^R[i])==m-score[i])i++;
   if(i==n){sol++;witness=x;}
  }
 }
 return sol;
}

int run(){
 int i0=0,i1=0,best=2000000000; // Choose the pair with the fewest fixed-weight leaves.
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
  int d=popcount((unsigned)(R[i]^R[j])),k=d-score[i]+score[j],e=m-score[i];
  if(k%2||k<0||k>2*d||e-k/2<0||e-k/2>m-d)return 0;
  int est=C[d][k/2]+C[m-d][e-k/2];
  if(est<best){best=est;i0=i;i1=j;}
 }
 int e=m-score[i0];if(n==1){witness=R[0]^((1<<e)-1);return C[m][e];}
 int dif=R[i0]^R[i1],d=popcount((unsigned)dif),p=(d-score[i0]+score[i1])/2;
 if(n==2){int w=0,u=dif,v=((1<<m)-1)^dif;
  for(int i=0;i<p;i++){w|=u&-u;u&=u-1;}for(int i=0;i<e-p;i++){w|=v&-v;v&=v-1;}
  witness=R[i0]^w;return C[d][p]*C[m-d][e-p];}
 if(best>20000&&n>=8){int a=sparse();if(a>=0)return a;}
 if((n==12&&best>4000||n==11&&best>26000)&&m>=20){int a=proj(i0,n-4);if(a>=0)return a;}
 int cols[30]={};U vals[30]={}; target=0;
 int width=0;
 for(int j=0;j<n;j++)if(j!=i0&&j!=i1){
  int row=R[j]^R[i0],q=(popcount((unsigned)row)-score[i0]+score[j])/2;
  for(int t=row;t;t&=t-1){int pos=countr_zero((unsigned)t);cols[pos]|=1<<width;vals[pos]|=1ULL<<(5*width);}
  target|=U(q)<<(5*width++);
 }
 int ngs[2]={},a[2][30],ns=0;
 for(int x=0;x<m;x++){
  int f=dif>>x&1,code=2*cols[x]+f,j=0;
  for(;j<ns;j++)if(key[j]==(U)code)break;
  if(j==ns){a[f][ngs[f]++]=j;key[j]=code;cnt[j]=bm[j]=0;ns++;}
  bm[j]|=1<<x;cnt[j]++;
 }
 for(int j=0;j<ns;j++)key[j]=vals[countr_zero((unsigned)bm[j])];
 int q0=e-p,q1=p; int sz[2]; 
 // Cap enumeration for an unbalanced, high-entropy pair: restore both weight equations and split freely.
 if(best>65536){
  long long costs[2]={1,1};
  for(int f=0;f<2;f++)for(int j=0;j<ngs[f];j++)costs[f]*=1+cnt[a[f][j]];
  if(max(costs[0],costs[1])>200000){
   for(int f=0;f<2;f++){for(int k=0;k<ngs[f];k++)key[a[f][k]]+=1ULL<<(5*(width+f));}
   target+=U(q0)<<(5*width);target+=U(q1)<<(5*(width+1));
   for(int j=0;j<ns;j++)G[j]=j;
   sort(G,G+ns,[](int l,int r){return cnt[l]>cnt[r];});
   ngs[0]=ngs[1]=0;long long cost[]={1,1};
   for(int j=0;j<ns;j++){int s=cost[0]>cost[1];a[s][ngs[s]++]=G[j];cost[s]*=cnt[G[j]]+1;}
   q0=q1=-1;
  }
 }
 for(int i=0;i<ns;i++)key[i]*=0x9e3779b97f4a7c15ULL;target*=0x9e3779b97f4a7c15ULL;
 sz[0]=setup(0,a[0],ngs[0],q0);sz[1]=setup(2,a[1],ngs[1],q1);
 int s=sz[0]>sz[1];hsz=max(3,(int)bit_width(3u*min(sz[0],sz[1])));__builtin_memset(tag,0,(1<<hsz)*sizeof(tag[0]));
 join<true>(s*2,s?q1:q0);total=0;join<false>((1-s)*2,s?q0:q1);witness^=R[i0];return total;
}
int main(){for(int i=1;i<32768;i++)PC[i]=PC[i>>1]+(i&1);for(int i=0;i<=30;i++){C[i][0]=C[i][i]=1;for(int j=1;j<i;j++)C[i][j]=C[i-1][j]+C[i-1][j-1];}
 int T;scanf("%d",&T);while(T--){scanf("%d%d",&n,&m);
 for(int j=0;j<n;j++){char s[31];scanf("%30s%d",s,&score[j]);R[j]=0;for(int i=0;i<m;i++)R[j]|=(s[i]-'0')<<i;}
 bool flip=m%2==0;for(int j=0;j<n;j++)flip&=(2*score[j]==m);
 if(flip){m--;for(int j=0;j<n;j++){score[j]-=1-(R[j]>>m);R[j]&=(1<<m)-1;}}
 int ans=run()*(1+int(flip));if(ans==1){for(int i=0;i<m;i++)putchar('0'+(witness>>i&1));puts("");}else printf("%d solutions\n",ans);}
}
