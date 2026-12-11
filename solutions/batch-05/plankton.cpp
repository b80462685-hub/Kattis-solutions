#include <cstdio>
#include <algorithm>
#include <cstdint>
#include <vector>
#include <queue>
using namespace std;
using i64=long long;
constexpr int N=5010,E=10010;constexpr i64 INF=1LL<<60;
unsigned char ib[65536];int at,en;
inline int take(){if(at==en){en=fread(ib,1,sizeof ib,stdin);at=0;if(!en)return 0;}return ib[at++];}
int number(bool decimal=false){
 int c;do c=take();while(c<=32 && c);bool neg=c=='-';if(neg||c=='+')c=take();
 int a=0;while(c>='0'&&c<='9'){a=10*a+c-'0';c=take();}
 if(decimal){a*=1000;if(c=='.'){int z=100;while((c=take())>='0'&&c<='9'){a+=(c-'0')*z;z/=10;}}}
 return neg?-a:a;
}
int A[E],B[E],W[E],first[N],rfirst[N],nxt[E],rnxt[E],disc[N],lo[N],group[N],local[N],stackv[N],stk,timer,gr,can[N];bool found;
void reach(int u){can[u]=1;for(int e=rfirst[u];e!=-1;e=rnxt[e])if(!can[A[e]])reach(A[e]);}
int seen_target[N],position[N],hd[N],to[E],linke[E],edges,degree[N],vs[N],nvs;
i64 weight[E],pot[N],val[N],trial[N],worth[N];int policy[N],tag[N],walk[N];
int rhead[N],rlink[E],rsource[E],init_next[N],dest0[N],dest1[N];i64 w0[N],w1[N];
void shrink(int n){
 // Every intermediate vertex has a unique outgoing arc. Each maximal chain
 // acts as one weighted edge; only its sum, not its starting potential, matters.
 int cnt=0;for(int i=0;i<n;i++)if(degree[i]>1)tag[i]=++cnt;else tag[i]=0;
 if(cnt==0||cnt==n)return;
 for(int u=0;u<n;u++)if(!tag[u]){
  int y=u,k=0;while(!tag[y]){walk[k++]=y;y=to[hd[y]];}
  while(k){int x=walk[--k];pot[x]=weight[hd[x]]+pot[y];tag[x]=-abs(tag[y]);y=x;}
 }
 for(int u=0;u<n;u++)if(tag[u]>0)for(int e=hd[u];e!=-1;e=linke[e]){int v=to[e];if(tag[v]<0){weight[e]+=pot[v];to[e]=vs[-tag[v]-1];}}
}
// Complete nonnegative-distance search over the nonpositive edges, reducing
// a rare improving edge set to an exact tiny positive-cycle instance.
bool tiny(int n,const vector<int>&pos,const vector<int>&fr){
 const int k=pos.size();i64 mat[10][10],lim=0;for(int e:pos)lim+=weight[e];
 for(int j=0;j<k;j++){
  fill(val,val+n,INF);int s=to[pos[j]];val[s]=0;
  priority_queue<pair<i64,int>,vector<pair<i64,int>>,greater<pair<i64,int>>>pq;pq.emplace(0,s);
  while(!pq.empty()){auto [d,u]=pq.top();pq.pop();if(val[u]!=d)continue;
   for(int e=hd[u];e!=-1;e=linke[e])if(weight[e]<=0){int v=to[e];i64 z=d-weight[e];if(z<lim&&z<val[v]){val[v]=z;pq.emplace(z,v);}}}
  for(int h=0;h<k;h++)mat[j][h]=val[fr[h]]==INF?-INF:weight[pos[h]]-val[fr[h]];
 }
 for(int a=0;a<k;a++){for(int x=0;x<k;x++)if(mat[x][a]>-INF)for(int y=0;y<k;y++)if(mat[a][y]>-INF)mat[x][y]=max(mat[x][y],mat[x][a]+mat[a][y]);
  for(int x=0;x<k;x++)if(mat[x][x]>0)return true;}return false;
}
int zdf[N],zlo[N],zst[N],zcomp[N],zt,zq,zc;bool zyes;
void zero_scc(int u){
 zst[zq++]=u;zdf[u]=zlo[u]=++zt;
 for(int e=hd[u];e!=-1;e=linke[e]){int v=to[e];if(weight[e]+val[v]<val[u])continue;
  if(!zdf[v]){zero_scc(v);if(zyes)return;zlo[u]=min(zlo[u],zlo[v]);}else if(!zcomp[v])zlo[u]=min(zlo[u],zdf[v]);}
 if(zlo[u]!=zdf[u])return;
 int ed=zq;++zc;do{zcomp[zst[--zq]]=zc;}while(zst[zq]!=u);
 for(int j=zq;j<ed;j++){int x=zst[j];for(int e=hd[x];e!=-1;e=linke[e])if(zcomp[to[e]]==zc&&weight[e]+val[to[e]]>val[x]){zyes=true;return;}}
}
bool check_tight(int n){
 zq=zt=zc=0;zyes=false;fill(zdf,zdf+n,0);fill(zcomp,zcomp+n,0);for(int u=0;u<n&&!zyes;u++)if(!zdf[u])zero_scc(u);return zyes;
}
int qb[E],qnxt[E],qh[N];i64 qw[E];
bool bounded(int n,i64 cap){
 for(int u=0;u<n;u++)for(int e=hd[u];e!=-1;e=linke[e])if(abs(weight[e]+val[to[e]]-val[u])>cap)return false;
 return true;
}
int quotient(int n){
 // Every component of the nonnegative reduced-cost graph has only zero
 // internal edges unless a profitable cycle has already been found.
 fill(qh,qh+zc,-1);int m=0;
 for(int u=0;u<n;u++)for(int e=hd[u];e!=-1;e=linke[e]){int v=to[e],x=zcomp[u]-1,y=zcomp[v]-1;
  if(x!=y){qb[m]=y;qw[m]=weight[e]+val[v]-val[u];qnxt[m]=qh[x];qh[x]=m++;}}
 fill(seen_target,seen_target+zc,-1);edges=0;
 for(int x=0;x<zc;x++){hd[x]=-1;degree[x]=0;for(int e=qh[x];e!=-1;e=qnxt[e]){int y=qb[e];
   if(seen_target[y]==x){int f=position[y];weight[f]=max(weight[f],qw[e]);}
   else{seen_target[y]=x;int f=edges++;position[y]=f;to[f]=y;weight[f]=qw[e];linke[f]=hd[x];hd[x]=f;degree[x]++;}
 }}return zc;
}
bool detect(int n){
 if(!n)return false;
 int branches=0;for(int u=0;u<n;u++)if(degree[u]>1)vs[branches++]=u;
 if(!branches){i64 z=0;for(int u=0;u<n;u++)z+=weight[hd[u]];return z>0;}
 fill(pot,pot+n,0);
 if(branches<n){shrink(n);for(int i=0;i<branches;i++)tag[vs[i]]=i;
  for(int i=0;i<branches;i++){int u=vs[i],h=hd[u];degree[i]=degree[u];hd[i]=h;for(int e=h;e!=-1;e=linke[e])to[e]=tag[to[e]];}
  n=branches;
 }
 fill(rhead,rhead+n,-1);for(int u=0;u<n;u++)for(int e=hd[u];e!=-1;e=linke[e]){int v=to[e];rsource[e]=u;rlink[e]=rhead[v];rhead[v]=e;}
 fill(tag,tag+n,0);pot[0]=0;tag[0]=1;init_next[0]=-1;walk[0]=0;
 for(int j=0,k=1;j<k;j++){int u=walk[j];for(int e=rhead[u];e!=-1;e=rlink[e]){int v=rsource[e];if(!tag[v]){tag[v]=1;pot[v]=pot[u]-weight[e];init_next[v]=u;walk[k++]=v;}}}
 vector<int> pos,fr;bool neg=false;
 for(int u=0;u<n;u++)for(int e=hd[u];e!=-1;e=linke[e]){int v=to[e];weight[e]+=pot[u]-pot[v];if(weight[e]>0){if(v==u)return true;pos.push_back(e);fr.push_back(u);}else if(weight[e]<0)neg=true;}
 if(pos.empty())return false;if(!neg)return true;
 if(pos.size()<=6)return tiny(n,pos,fr);
 bool two=true;for(int u=0;u<n;u++)if(degree[u]!=2){two=false;break;}
 if(two)for(int u=0;u<n;u++){int a=hd[u],b=linke[a];dest0[u]=to[a];dest1[u]=to[b];w0[u]=weight[a];w1[u]=weight[b];}
 fill(val,val+n,0);copy(init_next,init_next+n,policy);fill(worth,worth+n,0);
 for(int round=0;round<n;round++){
  bool change=false;
  if(two)for(int u=0;u<n;u++){
   i64 a=w0[u]+val[dest0[u]],b=w1[u]+val[dest1[u]];
   if(max(a,b)>val[u]){bool which=b>a;policy[u]=which?dest1[u]:dest0[u];worth[u]=which?w1[u]:w0[u];change=true;}
  }else for(int u=0;u<n;u++){int e0=-1;i64 v0=val[u];for(int e=hd[u];e!=-1;e=linke[e]){
    i64 z=weight[e]+val[to[e]];if(z>v0){v0=z;e0=e;}}
   if(e0!=-1){policy[u]=to[e0];worth[u]=weight[e0];change=true;}
  }
  if(!change)return false;
  if(round==9||round==21||(round>=38&&round%32==6)){
   if(check_tight(n))return true;
   if(zc==1)return false;
   if(zc*5<=n*4&&bounded(n,2000000))return detect(quotient(n));
   pos.clear();fr.clear();for(int u=0;u<n&&pos.size()<=4;u++)for(int e=hd[u];e!=-1;e=linke[e])if(weight[e]+val[to[e]]>val[u]){pos.push_back(e);fr.push_back(u);}
   if(pos.size()<=4&&bounded(n,100000000000LL)){for(int u=0;u<n;u++)for(int e=hd[u];e!=-1;e=linke[e])weight[e]+=val[to[e]]-val[u];return tiny(n,pos,fr);}
  }
  fill(tag,tag+n,0);for(int s=0;s<n;s++)if(!tag[s]){
   int u=s,k=0;while(u!=-1&&!tag[u]){tag[u]=1;walk[k++]=u;u=policy[u];}
   if(u!=-1&&tag[u]==1)return true;i64 v=(u==-1?0:trial[u]);
   while(k){int x=walk[--k];if(policy[x]!=-1)v+=worth[x];trial[x]=v;tag[x]=2;}
  }
  copy(trial,trial+n,val);
 }return true;
}
void tarjan(int u){
 disc[u]=lo[u]=++timer;stackv[stk++]=u;for(int e=first[u];e!=-1;e=nxt[e]){
  int v=B[e];if(!can[v])continue;if(!disc[v]){tarjan(v);if(found)return;lo[u]=min(lo[u],lo[v]);}else if(!group[v])lo[u]=min(lo[u],disc[v]);
 }
 if(lo[u]!=disc[u])return;
 int end=stk;gr++;do{int v=stackv[--stk];group[v]=gr;local[v]=end-1-stk;}while(stackv[stk]!=u);
 int n=end-stk;fill(seen_target,seen_target+n,-1);fill(hd,hd+n,-1);fill(degree,degree+n,0);edges=0;bool pos=false,neg=false;
 for(int k=stk;k<end;k++){int x=stackv[k],xx=local[x];
  for(int e=first[x];e!=-1;e=nxt[e])if(group[B[e]]==gr){int y=local[B[e]],w=W[e];if(w>0){if(xx==y){found=true;return;}pos=true;}else if(w<0)neg=true;
   if(xx==y)continue;if(seen_target[y]==xx){int f=position[y];weight[f]=max(weight[f],(i64)w);continue;}seen_target[y]=xx;int f=edges++;position[y]=f;to[f]=y;weight[f]=w;linke[f]=hd[xx];hd[xx]=f;degree[xx]++;}}
 if(!pos||n<=1)return;if(!neg||detect(n))found=true;
}
int main(){for(int cases=number();cases--;){int m=number(),n=number(),s=number()-1,t=number()-1;
 fill(first,first+n,-1);fill(rfirst,rfirst+n,-1);fill(disc,disc+n,0);fill(group,group+n,0);fill(can,can+n,0);timer=gr=stk=0;found=false;
 for(int e=0;e<m;e++){int a=number()-1,b=number()-1;A[e]=a;B[e]=b;W[e]=number(true);nxt[e]=first[a];first[a]=e;rnxt[e]=rfirst[b];rfirst[b]=e;}
 reach(t);if(can[s])tarjan(s);puts(found?"TRUE":"FALSE");}}
