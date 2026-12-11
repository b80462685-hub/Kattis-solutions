#include <cstdio>
#include <vector>
#include <array>
#include <algorithm>
#include <numeric>
using namespace std;
using P=pair<int,int>;using Key=array<int,4>;
constexpr int M=8016;
int n,q,V[2],pt[2][2004],ans[1002];
vector<P> E[2][2],D[2][2];
int nxt[2][2][M],cc[2][2][M],par[2][2][M],rep[2][2][M][2],odd[2][2][M],cls[2][M],ncomp[2][2];
int head[M],adj[4*M],linke[4*M],todo[2*M],uf[M],off[M];
int baseid[2][2*M],szid[2][2*M],seq[2][2*M],endb[2][2*M],crossb[2][2*M];
int cid[2][2*M],idx[2][2*M],period[2][2*M],succ[2*M],indeg[2*M];
int findroot(int v){while(uf[v]!=v){uf[v]=uf[uf[v]];v=uf[v];}return v;}
void init(int a,vector<int> b){
 sort(b.begin(),b.end());b.erase(unique(b.begin(),b.end()),b.end());b.push_back(1000000017);
 vector<int> left,first,board;int l=-1000000016,loc=0;
 for(int r:b){left.push_back(l);first.push_back(board.size());int len=r-l;int h=len<4?len:4+(len-4)%4;
  for(int j=0;j<h;++j)board.push_back(loc++);
  ++loc;l=r+1;
 }
 V[a]=board.size();
 for(int i=0;i<V[a];++i){for(int j=i-1;j>=0 && board[i]-board[j]<=2;--j)E[a][a^(board[i]-board[j]-1)].emplace_back(i,j);}
 for(int i=0;i<2*q;++i){int u=pt[a][i],k=upper_bound(b.begin(),b.end(),u)-b.begin();int d=u-left[k];pt[a][i]=first[k]+d%4;}
}
bool deterministic(){
 bool ok=true;for(int a=0;a<2;++a)for(int c=0;c<2;++c){auto f=nxt[a][c];fill_n(f,V[a],-1);
  for(auto [u,v]:E[a][c]){if((f[u]>=0&&f[u]!=v)||(f[v]>=0&&f[v]!=u))ok=false;f[u]=v;f[v]=u;}
 }return ok;
}
int reduce(int a){
 for(int c=0;c<2;++c){
  auto id=cc[a][c],p=par[a][c],o=odd[a][c];fill_n(id,V[a],-1);fill_n(head,V[a],-1);
  int t=0,k=0;for(auto [u,v]:E[a][c]){
   linke[t]=head[u];adj[t]=v;head[u]=t++;linke[t]=head[v];adj[t]=u;head[v]=t++;}
  for(int j=0;j<V[a];++j)if(head[j]>=0&&id[j]<0){
   int h=1;todo[0]=j;id[j]=k;p[j]=0;o[k]=0;
   while(h){int u=todo[--h];for(int e=head[u];e>=0;e=linke[e]){int v=adj[e];
    if(id[v]<0){id[v]=k;p[v]=1^p[u];todo[h++]=v;}else if(p[v]==p[u])o[k]=1;
   }}
   rep[a][c][k][0]=rep[a][c][k][1]=-1;++k;
  }ncomp[a][c]=k;
 }
 iota(uf,uf+V[a],0);
 for(int j=0;j<V[a];++j)if(cc[a][0][j]>=0&&cc[a][1][j]>=0){
  for(int c=0;c<2;++c){int t=cc[a][c][j],b=odd[a][c][t]?0:par[a][c][j];int &r=rep[a][c][t][b];
   if(r==-1)r=j;else uf[findroot(j)]=findroot(r);}
 }
 fill_n(off,V[a],-1);int z=0;
 for(int j=0;j<V[a];++j)if(cc[a][0][j]>=0&&cc[a][1][j]>=0){
  int &v=off[findroot(j)];if(v<0)v=z++;cls[a][j]=v;
 }
 for(int c=0;c<2;++c){D[a][c].clear();for(int k=0;k<ncomp[a][c];++k){
  auto R=rep[a][c][k];for(int j=0;j<2;++j)if(R[j]>=0)R[j]=cls[a][R[j]];
  if(odd[a][c][k])R[1]=R[0];
  if(R[0]>=0&&R[1]>=0)D[a][c].emplace_back(R[0],R[1]);
 }}return z;
}
Key project(int i){
 int x=pt[0][i],y=pt[1][i],mask=0;
 for(int c=0;c<2;++c)if(cc[0][c][x]>=0&&cc[1][c][y]>=0)mask|=1<<c;
 if(mask==3){pt[0][i]=cls[0][x];pt[1][i]=cls[1][y];return {-1,0,0,0};}
 if(!mask)return {0,x,y,0};
 int c=mask-1,s=cc[0][c][x],t=cc[1][c][y],b=par[0][c][x],d=par[1][c][y];
 for(int j=0;j<2;++j){int u=rep[0][c][s][b^j],v=rep[1][c][t][d^j];if(u>=0&&v>=0){pt[0][i]=u;pt[1][i]=v;return {-1,0,0,0};}}
 return {1+c,s,t,(odd[0][c][s]||odd[1][c][t])?0:b^d};
}
void paths(int a){
 int m=2*V[a];fill_n(indeg,m,0);fill_n(cid[a],m,-1);
 for(int i=0;i<m;++i){int c=i&1,v=nxt[a][c][i>>1];succ[i]=v<0?-1:2*v+(c^1);if(v>=0)++indeg[succ[i]];}
 int used=0,z=0;for(int pass=0;pass<2;++pass)for(int j=0;j<m;++j)if(cid[a][j]<0&&(pass||!indeg[j])){
  int t=0,i=j,prev=-1;baseid[a][z]=used;while(i>=0&&cid[a][i]<0){cid[a][i]=z;idx[a][i]=t++;seq[a][used++]=i;prev=i;i=succ[i];}
  endb[a][z]=crossb[a][prev];szid[a][z]=t;period[a][z++]=i<0?0:t;
 }
}
bool same(int x,int y,int u,int v){
 int s=cid[0][x],t=cid[1][y];if(s!=cid[0][u]||t!=cid[1][v])return false;
 int a=period[0][s],b=period[1][t],i=idx[0][u]-idx[0][x],j=idx[1][v]-idx[1][y];
 if(!a&&i<0)return false;
 if(!b&&j<0)return false;
 int g=gcd(a,b);return g?(i-j)%g==0:i==j;
}
int ch[2][M],cn[2][M],shape[2][M],ypos[2][M];
int ex[2][M],exdeg[2][M],how[2][M],ecount[2][M];
int oc[2][M],totalc[2][M],detc[2][M],folded[2][M],fv[2],fedge[2][2][M],ftotal[2][M];
void info(int a){
 iota(uf,uf+V[a],0);for(int c=0;c<2;++c)for(auto [u,v]:E[a][c])uf[findroot(u)]=findroot(v);
 fill_n(ch[a],V[a],-1);fill_n(shape[a],V[a],-1);fill_n(ex[a],V[a],0);fill_n(exdeg[a],V[a],0);fill_n(how[a],V[a],0);fill_n(ecount[a],V[a],0);fill_n(totalc[a],V[a],1);fill_n(detc[a],V[a],1);
 for(int u=0;u<V[a];++u){int k=oc[a][u]=findroot(u);cn[a][u]=ch[a][k];ch[a][k]=u;if(nxt[a][0][u]<0||nxt[a][1][u]<0)totalc[a][k]=0;}
 for(int c=0;c<2;++c)for(auto [u,v]:E[a][c]){if(nxt[a][c][u]!=v)ex[a][u]=1;if(nxt[a][c][v]!=u)ex[a][v]=1;}
 for(int u=0;u<V[a];++u){int k=oc[a][u];++how[a][k];ecount[a][k]+=ex[a][u];if(ex[a][u])detc[a][k]=0;}
 for(int c=0;c<2;++c)for(auto [u,v]:E[a][c])exdeg[a][oc[a][u]]+=ex[a][u]+ex[a][v];
}
int side[M][2],weight[M];
void fold(int a){
 vector<P> work;int n=V[a];iota(uf,uf+n,0);fill_n(weight,n,1);
 for(int u=0;u<n;++u)side[u][0]=side[u][1]=-1;
 for(int c=0;c<2;++c)for(auto [u,v]:E[a][c]){
  int&t=side[u][c];if(t<0)t=v;else if(t!=v)work.emplace_back(t,v);
  int&b=side[v][c];if(b<0)b=u;else if(b!=u)work.emplace_back(b,u);
 }
 while(!work.empty()){
  auto [i,j]=work.back();work.pop_back();int u=findroot(i),v=findroot(j);if(u==v)continue;
  if(weight[u]<weight[v])swap(u,v);weight[u]+=weight[v];uf[v]=u;
  for(int c=0;c<2;++c){int &t=side[u][c],b=side[v][c];if(t<0)t=b;else if(b>=0&&t!=b)work.emplace_back(t,b);}
 }
 fill_n(off,n,-1);int z=0;for(int u=0;u<n;++u){int &i=off[findroot(u)];if(i<0)i=z++;folded[a][u]=i;}
 fill_n(ftotal[a],n,1);
 for(int u=0;u<n;++u)if(uf[u]==u){for(int c=0;c<2;++c){
  int t=side[u][c];fedge[a][c][folded[a][u]]=t<0?-1:folded[a][t];if(t<0)ftotal[a][oc[a][u]]=0;
 }}
 fv[a]=z;
}
bool matched(int i,bool f){
 int s=2*i,t=s+1;int x=pt[0][s],y=pt[1][s],u=pt[0][t],v=pt[1][t];
 if(f){x=folded[0][x];y=folded[1][y];u=folded[0][u];v=folded[1][v];}
 for(int a=0;a<2;++a)for(int b=0;b<2;++b)if(same(2*x+a,2*y+a,2*u+b,2*v+b))return true;
 return false;
}
using Arr=vector<int>;using Block=pair<Arr,Arr>;
Block compose(const Block &a,const Block &b){
 int n=a.first.size();Block out=a;copy(a.first.begin(),a.first.end(),uf);
 for(int i=0;i<n;++i){int u=a.second[i],v=a.second[b.first[i]];uf[findroot(u)]=findroot(v);out.second[i]=a.second[b.second[i]];}
 for(int i=0;i<n;++i)out.first[i]=findroot(i);return out;
}
// The other axis is a partial deterministic path; all vertices on this side
// have both moves. Summaries concatenate by joining their middle boundaries.
int describe(int a,int k){
 if(shape[a][k]>=0)return shape[a][k];
 int start=-1;for(int u=ch[a][k];u>=0;u=cn[a][u]){int v=folded[a][u],d=0;for(int c=0;c<2;++c)d+=fedge[a][c][v]>=0&&fedge[a][c][v]!=v;if(d<2){start=v;break;}}
 int last=-1,v=start,pc=0,c0=0;
 for(;;){ypos[a][v]=pc++;int next=-1;for(int c=0;c<2;++c){int z=fedge[a][c][v];if(z>=0&&z!=v&&z!=last){next=z;if(pc==1)c0=c;}}
  if(next<0)break;last=v;v=next;
 }
 auto loop=[&](int u){for(int c=0;c<2;++c)if(fedge[a][c][u]==u)return c+1;return 0;};
 int h=pc-1,l=loop(start),r=loop(v),f=h*32+c0*16+l*4+r;
 int rev=h*32+(h?(c0^((h-1)&1)):0)*16+r*4+l;
 if(rev<f){for(int u=ch[a][k];u>=0;u=cn[a][u]){int z=folded[a][u];if(ypos[a][z]>=0)ypos[a][z]=~(h-ypos[a][z]);}
  for(int u=ch[a][k];u>=0;u=cn[a][u]){int &x=ypos[a][folded[a][u]];if(x<0)x=~x;}f=rev;}
 return shape[a][k]=f;
}
void strip(int a,int k,int sig,const vector<int>&jobs){
 int b=1-a;Arr mapx(V[a],-1),xs;
 for(int u=ch[a][k];u>=0;u=cn[a][u]){mapx[u]=xs.size();xs.push_back(u);}
 int L=sig/32,firstc=(sig>>4)&1,lc=(sig>>2)&3,rc=sig&3,m=xs.size();vector<Block> powers[2];Block id;id.first.resize(m);iota(id.first.begin(),id.first.end(),0);id.second=id.first;
 for(int c=0;c<2;++c){
  Block t=id;fill(t.second.begin(),t.second.end(),-1);iota(uf,uf+m,0);
  for(auto [u,v]:E[a][c])if(oc[a][u]==k){
   int x=mapx[u],y=mapx[v];auto add=[&](int i,int j){int &r=t.second[i];if(r<0)r=j;else uf[findroot(r)]=findroot(j);};add(x,y);add(y,x);
  }
  for(int i=0;i<m;++i)t.first[i]=findroot(i);powers[c].push_back(move(t));
 }
 for(int h=1;(1<<h)<=L;++h)for(int c=0;c<2;++c)powers[c].push_back(compose(powers[c][h-1],powers[c^(h==1)][h-1]));
 Block whole=id;int at=0;
 for(int h=0;(1<<h)<=L;++h)if(L>>h&1){whole=compose(whole,powers[firstc^(at&1)][h]);at+=1<<h;}
 copy(whole.first.begin(),whole.first.end(),uf);
 for(int c=0;c<2;++c){bool left=lc==c+1,right=rc==c+1;if(left||right)for(auto [u,v]:E[a][c])if(oc[a][u]==k){
  int i=mapx[u],j=mapx[v];if(left)uf[findroot(i)]=findroot(j);if(right)uf[findroot(whole.second[i])]=findroot(whole.second[j]);
 }}
 auto label=[&](int t){int x=mapx[pt[a][t]],j=ypos[b][folded[b][pt[b][t]]];for(int h=0;j;++h)if((j>>h)&1){j-=1<<h;x=powers[firstc^(j&1)][h].second[x];}return findroot(x);};
 for(int i:jobs)ans[i]=label(2*i)==label(2*i+1);
}
int gh[2][2][M],gn[2][2][3*M],gv[2][2][3*M],lp[2][M],xp[2][M],rp[2][M];
void strands(){
 for(int a=0;a<2;++a){
  for(int c=0;c<2;++c){fill_n(gh[a][c],V[a],-1);fill_n(nxt[a][c],V[a],-1);
   for(int u=0;u<V[a];++u)crossb[a][2*u+c]=-1;
   int t=0;auto add=[&](int u,int v){
    gv[a][c][t]=v;gn[a][c][t]=gh[a][c][u];gh[a][c][u]=t++;
    if(!ex[a][u]){if(!ex[a][v])nxt[a][c][u]=v;else crossb[a][2*u+c]=v;}
   };
   for(auto [u,v]:E[a][c]){add(u,v);if(u!=v)add(v,u);}
  }paths(a);
 }
}
P jump(int x,int y,int c){
 constexpr int I=1000000000;int t[2]={2*x+c,2*y+c},h[2],r[2],p[2],d=I;
 for(int a=0;a<2;++a){int k=h[a]=cid[a][t[a]];p[a]=idx[a][t[a]];r[a]=szid[a][k]-p[a];
  if(!period[a][k]&&endb[a][k]>=0)d=min(d,r[a]);}
 if(d==I)return {-1,-1};
 int dest[2];for(int a=0;a<2;++a){int k=h[a];
  if(!period[a][k]&&d>=r[a]){if(d!=r[a]||endb[a][k]<0)return {-1,-1};dest[a]=endb[a][k];}
  else {int z=p[a]+d;if(period[a][k])z%=period[a][k];dest[a]=seq[a][baseid[a][k]+z]/2;}
 }return {dest[0],dest[1]};
}
// Suppress paths of deterministic regular pairs; retain only product states
// touching a branching coordinate, and jump to their next possible junction.
void sparse(int k,int l,const vector<int>&jobs){
 Arr nodes[2],bad[2],good[2];for(int a=0;a<2;++a)for(int u=ch[a][a?l:k];u>=0;u=cn[a][u]){
  lp[a][u]=nodes[a].size();nodes[a].push_back(u);
  if(ex[a][u]){xp[a][u]=bad[a].size();bad[a].push_back(u);}else{rp[a][u]=good[a].size();good[a].push_back(u);}
 }
 int w=nodes[1].size(),b=bad[1].size(),offset=bad[0].size()*w;
 auto id=[&](int u,int v){if(ex[0][u])return xp[0][u]*w+lp[1][v];if(ex[1][v])return offset+rp[0][u]*b+xp[1][v];return -1;};
 Arr parent(offset+good[0].size()*b);iota(parent.begin(),parent.end(),0);
 auto root=[&](int u){while(parent[u]!=u){parent[u]=parent[parent[u]];u=parent[u];}return u;};
 auto visit=[&](int x,int y){int s=id(x,y);for(int c=0;c<2;++c)for(int e=gh[0][c][x];e>=0;e=gn[0][c][e])for(int f=gh[1][c][y];f>=0;f=gn[1][c][f]){
  int u=gv[0][c][e],v=gv[1][c][f],t=id(u,v);if(t<0){auto [a,b]=jump(u,v,1-c);if(a<0)continue;t=id(a,b);}parent[root(s)]=root(t);
 }};
 for(int x:bad[0])for(int y:nodes[1])visit(x,y);for(int x:good[0])for(int y:bad[1])visit(x,y);
 auto label=[&](int j){int x=pt[0][j],y=pt[1][j],s=id(x,y);if(s>=0)return root(s);
  for(int c=0;c<2;++c){auto [u,v]=jump(x,y,c);if(u>=0)return root(id(u,v));}return -1;};
 for(int i:jobs){int x=label(2*i),y=label(2*i+1);ans[i]=(x<0&&y<0)?matched(i,false):x==y;}
}
int shortcut(int remaining,int level){
 info(0);info(1);
 int some=0,all=0;
 for(int i=0;i<q;++i)if(ans[i]<0){int j=2*i,k=oc[0][pt[0][j]],l=oc[1][pt[1][j]];
  if(k!=oc[0][pt[0][j+1]]||l!=oc[1][pt[1][j+1]]){ans[i]=0;--remaining;}
  else if(detc[0][k]&&detc[1][l])++some;
  else if(totalc[0][k]||totalc[1][l])++all;
 }
 if(some){
  // Non-deterministic components never mix with the components queried below.
  for(int a=0;a<2;++a){for(int u=0;u<V[a];++u)if(!detc[a][oc[a][u]])nxt[a][0][u]=nxt[a][1][u]=-1;paths(a);}
  for(int i=0;i<q;++i)if(ans[i]<0){int j=2*i;if(detc[0][oc[0][pt[0][j]]]&&detc[1][oc[1][pt[1][j]]]){ans[i]=matched(i,false);--remaining;}}
 }
 if(all){
  for(int a=0;a<2;++a){fold(a);int save=V[a];V[a]=fv[a];for(int c=0;c<2;++c)copy_n(fedge[a][c],V[a],nxt[a][c]);paths(a);V[a]=save;}
  vector<array<int,4>> pending;
  for(int i=0;i<q;++i)if(ans[i]<0){int j=2*i,k=oc[0][pt[0][j]],l=oc[1][pt[1][j]];
   if((totalc[0][k]&&ftotal[1][l])||(totalc[1][l]&&ftotal[0][k])){ans[i]=matched(i,true);--remaining;}
   else if(totalc[0][k])pending.push_back({0,k,describe(1,l),i});else if(totalc[1][l])pending.push_back({1,l,describe(0,k),i});
  }
  sort(pending.begin(),pending.end());for(unsigned i=0;i<pending.size();){
   auto p=pending[i];vector<int> jobs;for(;i<pending.size()&&pending[i][0]==p[0]&&pending[i][1]==p[1]&&pending[i][2]==p[2];++i)jobs.push_back(pending[i][3]);
   strip(p[0],p[1],p[2],jobs);remaining-=jobs.size();
  }
 }
 vector<array<int,3>> groups;for(int i=0;i<q;++i)if(ans[i]<0){
  int j=2*i,k=oc[0][pt[0][j]],l=oc[1][pt[1][j]];long long work=1LL*exdeg[0][k]*how[1][l]+1LL*exdeg[1][l]*how[0][k];
  if(level>=7 && work<=min(450000LL, (26LL+min(level/2,30))*(how[0][k]+how[1][l])+64))groups.push_back({k,l,i});
 }
 if(!groups.empty()){
  sort(groups.begin(),groups.end());long long estimated=0;int pk=-1,pl=-1;
  for(auto p:groups){int k=p[0],l=p[1];if(k==pk&&l==pl)continue;pk=k;pl=l;
   estimated+=1LL*exdeg[0][k]*how[1][l]+1LL*exdeg[1][l]*how[0][k]+how[0][k]+how[1][l];}
  if(estimated>max(12000LL,(35LL+min(level,40))*(V[0]+V[1]+q)))return remaining;
  strands();for(unsigned i=0;i<groups.size();){
  auto p=groups[i];vector<int> jobs;for(;i<groups.size()&&groups[i][0]==p[0]&&groups[i][1]==p[1];++i)jobs.push_back(groups[i][2]);
  sparse(p[0],p[1],jobs);remaining-=jobs.size();
 }}
 return remaining;
}
void solve(bool distinct){
#ifdef PROFILE
 long long spent=0;int stages=0;
#endif
 fill_n(ans,q,-1);int rem=q,level=0;
 while(rem){
#ifdef PROFILE
  ++stages;spent+=V[0]+V[1]+rem;
#endif
  bool fixed=deterministic();
  if(!level&&distinct){for(int i=0;i<q;++i)if(ans[i]<0)for(int j=2*i;j<=2*i+1;++j){
   int x=pt[0][j],y=pt[1][j];
   if((nxt[0][0][x]<0||nxt[1][0][y]<0)&&(nxt[0][1][x]<0||nxt[1][1][y]<0)){ans[i]=0;--rem;break;}
  }if(!rem)break;}
  if(fixed){paths(0);paths(1);for(int i=0;i<q;++i)if(ans[i]<0){
   int x=2*pt[0][2*i],y=2*pt[1][2*i],u=2*pt[0][2*i+1],v=2*pt[1][2*i+1];bool ok=false;
   for(int c=0;c<2;++c)for(int d=0;d<2;++d)ok|=same(x+c,y+c,u+d,v+d);
   ans[i]=ok;
  }break;}
#ifndef NO_BULK
  rem=shortcut(rem,level);if(!rem)break;
#endif
  int k[2]={reduce(0),reduce(1)};
  for(int i=0;i<q;++i)if(ans[i]<0){int j=2*i;auto x=project(j),y=project(j+1);
   if(x[0]>=0||y[0]>=0)ans[i]=(x==y && (level||!distinct||x[0]!=0));
   else if(pt[0][j]==pt[0][j+1]&&pt[1][j]==pt[1][j+1])ans[i]=1;
   rem-=ans[i]>=0;
  }
  for(int a=0;a<2;++a){V[a]=k[a];for(int c=0;c<2;++c)E[a][c].swap(D[a][c]);}++level;
 }
#ifdef PROFILE
 fprintf(stderr,"%d %lld\n",stages,spent);
#endif
}
int number(){
 int c=getchar_unlocked();while(c<=32 && c!=EOF)c=getchar_unlocked();
 bool neg=c=='-';if(neg||c=='+')c=getchar_unlocked();
 int x=0;while(c>='0'&&c<='9'){x=10*x+(c-'0');c=getchar_unlocked();}return neg?-x:x;
}
int main(){
 n=number();q=number();
 vector<int>b[2];
 for(int i=0,x,y;i<n;++i){x=number();y=number();b[0].push_back(x);b[1].push_back(y);}
 for(int i=0;i<2*q;++i){pt[0][i]=number();pt[1][i]=number();}
 for(int a=0;a<2;++a)init(a,b[a]);
 solve(true);
 for(int i=0;i<q;++i)printf("%d\n",ans[i]);
 return 0;
}
