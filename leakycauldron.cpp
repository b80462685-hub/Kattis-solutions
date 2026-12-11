#include <algorithm>
#include <charconv>
#include <cstdio>
#include <cstdint>
using namespace std;
constexpr int S=201,C=S*S;
using B=uint8_t;
using V=uint16_t;
int n,m,H,head[2502],nextq[C],best[2501],rowlo[S],rowhi[S],evt[S],en[S];
V board[C],a[S][S],jump[S][S],depth[S][S];
B seen[C],skiprow[S][S],ev[S][S];
char buf[65537],*rd=buf,out[20016];
bool refill(){int n=fread(buf,1,65536,stdin);rd=buf;buf[n]=0;return n;}
int num(){while(*rd<'0'){if(*rd)++rd;else if(!refill())return 0;}int z=0;
 for(;;){do{z=10*z+*rd++-'0';}while(*rd>='0');if(*rd||!refill()||*rd<'0')return z;}
}
int stk[S+1],parent[S+1],leftc[S+1],rightc[S+1],sz[S+1];V p[S+1],stval[S+1],stleft[S+1];
// Pop each interval at its maximum threshold; equal values share their left edge.
void histogram(const V *v,int h){
 int k=0;stval[0]=3000;
 for(int j=0;j<=m;j++){
  int x=j==m?2501:v[j],l=j;
  while(stval[k]<x){int z=stval[k];l=stleft[k--];best[z]=max(best[z],h*(j-l));}
  if(stval[k]!=x){stval[++k]=x;stleft[k]=l;}
 }
}
bool filtering=false;
#ifdef AUDIT
int pl=0,ki=0,rot=0,fallback=0,dominated=0;
#endif
int invarea[40002],lowbase[2501];
void clipped(const V *v,int h){
 int lim=invarea[h*m],k=0;stval[0]=3000;
 for(int j=0;j<=m;j++){
  int x=j==m?2501:v[j],l=j;
  if(x>=lim){while(k){int z=stval[k];l=stleft[k--];best[z]=max(best[z],h*(j-l));}continue;}
  while(stval[k]<x){int z=stval[k];l=stleft[k--];best[z]=max(best[z],h*(j-l));}
  if(stval[k]!=x){stval[++k]=x;stleft[k]=l;}
 }
}
constexpr int G=8,NG=(S+G-1)/G;
V rm[8][S][S],groupmin[S][NG];
int lg[S+1],groups;
void blocks(){
 groups=(m+G-1)/G;
 for(int i=1;i<=n;i++)lg[i]=i==1?0:lg[i/2]+1;
 for(int b=0;b<n;b++){copy_n(a[b],m,rm[0][b]);
  for(int j=0;j<groups;j++)groupmin[b][j]=*min_element(a[b]+j*G,a[b]+min(m,(j+1)*G));
 }
 for(int z=1;(1<<z)<=n;z++)for(int b=0;b+(1<<z)<=n;b++)
  for(int j=0;j<m;j++)rm[z][b][j]=max(rm[z-1][b][j],rm[z-1][b+(1<<(z-1))][j]);
}
// Relax a row band: lower every column in a block to its common lower bound.
// If even this relaxed rectangle cannot improve the saved lower envelope, skip it.
bool possible(const V *v,int h){
 int k=0;stval[0]=3000;
 for(int j=0;j<=groups;j++){
  int x=j==groups?2501:v[j],l=j*G,end=min(l,m);
  while(stval[k]<x){int z=stval[k];l=stleft[k--];if(lowbase[z]<h*(end-l))return true;}
  if(stval[k]!=x){stval[++k]=x;stleft[k]=l;}
 }return false;
}
// Range maxima materialize the exact column profile only for surviving bands.
void bounded(int top){
 V g[NG]={},v[S];
 for(int b=top;b<n;b++){
  for(int j=0;j<groups;j++)g[j]=max(g[j],groupmin[b][j]);
  int h=b-top+1;if(skiprow[top][b]||!possible(g,h))continue;
  int z=lg[h];for(int j=0;j<m;j++)v[j]=max(rm[z][top][j],rm[z][b+1-(1<<z)][j]);
  clipped(v,h);
 }
}
void plain(int top){
#ifdef AUDIT
 ++pl;
#endif
 if(filtering){bounded(top);return;}
 V v[S]={};
 for(int b=top;b<n;b++){
  for(int j=0;j<m;j++)v[j]=max(v[j],a[b][j]);
  if(!skiprow[top][b])histogram(v,b-top+1);
 }
}
// One Cartesian tree per top row. A node contributes just before its value
// increases or its subtree shrinks; those are precisely its interval expirations.
void kinetic(int top){
#ifdef AUDIT
 ++ki;
#endif
 fill(en+top,en+n,0);
 for(int j=0;j<m;j++){
  for(int b=jump[top][j];b<n;b=jump[b][j])ev[b][en[b]++]=j+1;
 }
 int k=0;
 for(int j=1;j<=m;j++){
  p[j]=a[top][j-1];int last=0;
  while(k&&p[stk[k]]<p[j])last=stk[k--];
  parent[j]=k?stk[k]:0;leftc[j]=last;rightc[j]=0;if(last)parent[last]=j;
  if(k)rightc[stk[k]]=j;stk[++k]=j;
 }
 // Compute subtree sizes bottom-up with a nonrecursive preorder.
 int order[S+1],nk=1;order[0]=stk[1];
 for(int i=0;i<nk;i++){int j=order[i];if(leftc[j])order[nk++]=leftc[j];if(rightc[j])order[nk++]=rightc[j];}
 for(int i=nk;i--;){int j=order[i];sz[j]=1+sz[leftc[j]]+sz[rightc[j]];}
 int budget=m*(n-top)/2+1;
#ifdef FORCE_FALLBACK
 budget=1;
#endif
 for(int b=top+1;b<n;b++)for(int t=0;t<en[b];t++){
  int j=ev[b][t],x=a[b][j-1],h=b-top;
  best[p[j]]=max(best[p[j]],h*sz[j]);
  for(int y=parent[j];y&&(p[y]<x||(p[y]==x&&j<y));y=parent[j]){
   if(--budget==0){
#ifdef AUDIT
    ++fallback;
#endif
    plain(top);return;
   }
#ifdef AUDIT
   ++rot;
#endif
   int z=parent[y];best[p[y]]=max(best[p[y]],h*sz[y]);
   if(leftc[y]==j){leftc[y]=rightc[j];if(leftc[y])parent[leftc[y]]=y;rightc[j]=y;}
   else{rightc[y]=leftc[j];if(rightc[y])parent[rightc[y]]=y;leftc[j]=y;}
   parent[j]=z;parent[y]=j;
   if(z){if(leftc[z]==y)leftc[z]=j;else rightc[z]=j;}
   sz[j]=sz[y];sz[y]=1+sz[leftc[y]]+sz[rightc[y]];
  }
  p[j]=x;
 }
 for(int j=1;j<=m;j++)best[p[j]]=max(best[p[j]],(n-top)*sz[j]);
}
int lives[S];V flip[S][S];
void transpose(){for(int i=0;i<n;i++)for(int j=0;j<m;j++)flip[j][i]=a[i][j];swap(n,m);for(int i=0;i<n;i++)copy_n(flip[i],m,a[i]);}
long long revscore;
// A dominating row represents every contained band at its widest admissible height.
long long prepare(){
 int backevt[S]={},backlive[S]={},dep[S];
 fill(rowhi,rowhi+n,n-1);fill(rowlo,rowlo+n,0);fill(evt,evt+n,0);
 for(int j=0;j<m;j++){
  int k=0;
  for(int i=0;i<n;i++){while(k&&a[stk[k]][j]<=a[i][j])--k;rowlo[i]=max(rowlo[i],k?stk[k]+1:0);dep[i]=k?1+dep[stk[k]]:0;backevt[i]+=dep[i];stk[++k]=i;}
  k=0;
  for(int i=n;i--;){while(k&&a[stk[k]][j]<=a[i][j])--k;int b=jump[i][j]=k?stk[k]:n;
   depth[i][j]=b==n?0:1+depth[b][j];evt[i]+=depth[i][j];rowhi[i]=min(rowhi[i],b-1);stk[++k]=i;}
 }
 long long score=0;
 for(int i=0;i<n;i++){
  int hi=-1,live=0;for(int b=i;b<n;b++){if(rowlo[b]<=i)hi=max(hi,rowhi[b]);skiprow[i][b]=hi>=b;live+=hi<b;backlive[b]+=hi<b;}lives[i]=live;
  if(live)score+=min(2*m*(n-i)+20*m*live,60*evt[i]+35*m);
 }
 revscore=0;for(int i=0;i<n;i++)if(backlive[i])revscore+=min(2*m*(i+1)+20*m*backlive[i],60*backevt[i]+35*m);
 return score;
}
int main(){
 n=num();m=num();H=num();
 const int stride=m+2;fill(board,board+C,V(3000));fill(head,head+H+1,-1);
 for(int i=1;i<=n;i++)for(int j=1;j<=m;j++)board[i*stride+j]=num();
 int center=(n/2+1)*stride+m/2+1;head[0]=center;nextq[center]=-1;seen[center]=1;
 // First discovery from the lowest bucket gives the exact minimax flood level.
 int dirs[]={-stride,stride,-1,1};
 for(int t=0;t<=H;t++)while(head[t]!=-1){
  int x=head[t];head[t]=nextq[x];
  for(int d:dirs){int y=x+d;if(board[y]>2500||seen[y])continue;
   seen[y]=1;int h=board[y]=max<int>(t,board[y]);nextq[y]=head[h];head[h]=y;}
 }
 for(int i=0;i<n;i++)for(int j=0;j<m;j++)if(n<=m)a[i][j]=board[(i+1)*stride+j+1];else a[j][i]=board[(i+1)*stride+j+1];
 if(n>m)swap(n,m);
 long long score[4];score[0]=prepare();score[1]=revscore;transpose();score[2]=prepare();score[3]=revscore;
 int mode=min_element(score,score+4)-score;
 if(mode<2)transpose();
 if(mode&1)for(int i=0;i<n/2;i++)for(int j=0;j<m;j++)swap(a[i][j],a[n-1-i][j]);
 if(mode!=2)prepare();
 for(int i=0;i<n;i++)histogram(a[i],rowhi[i]-rowlo[i]+1);
 blocks();
 // The first pass supplies attained areas used only as rigorous lower bounds.
 for(int pass=0;pass<2;pass++){
 if(pass){int t=0,b=0;for(int z=0;z<=H;z++)lowbase[z]=b=max(b,best[z]);
  for(int s=1;s<=n*m;s++){while(t<=H&&lowbase[t]<s)++t;invarea[s]=t;}filtering=true;
 }
 for(int i=0;i<n;i++)if((i%8!=0)==(pass!=0)){
  int live=lives[i];
#ifdef AUDIT
  dominated+=n-i-live;
#endif
  if(!live)continue;
#ifdef FORCE_PLAIN
  plain(i);
#elif defined(FORCE_KINETIC)
  kinetic(i);
#else
  if(evt[i]*5>m*live)plain(i);else kinetic(i);
#endif
 }
 }
 char *o=out;int ans=0;for(int t=0;t<=H;t++){ans=max(ans,best[t]);o=to_chars(o,out+sizeof(out),ans).ptr;*o++='\n';}
 fwrite(out,1,o-out,stdout);
#ifdef AUDIT
 fprintf(stderr,"%d %d %d %d %d %d\n",mode,pl,ki,rot,fallback,dominated);
#endif
}
