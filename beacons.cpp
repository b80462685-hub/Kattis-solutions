#include <cstdio>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <cstring>
using namespace std;
constexpr int N=1005;
int n,m,px[N],py[N],cx[N],cy[N],rad[N],par[N],num,ds[N],seq[N],nearby[N][96];
int beg[2*N],endp[2*N],child[2*N],xx[2*N],yy[2*N],wx[2*N],wy[2*N],nodes;
int find(int i){while(i!=par[i]){int k=par[i];i=par[i]=par[k];}return i;}
void join(int a,int b){a=find(a);b=find(b);if(a!=b){if(ds[a]<ds[b])swap(a,b);par[b]=a;ds[a]+=ds[b];--num;}}
int build(int l,int r){
 int u=++nodes;beg[u]=l;endp[u]=r;int x=30001,y=x,X=-x,Y=X;
 for(int k=l;k<r;k++){int t=seq[k];x=min(x,cx[t]-rad[t]);X=max(X,cx[t]+rad[t]);y=min(y,cy[t]-rad[t]);Y=max(Y,cy[t]+rad[t]);}
 xx[u]=x+X;yy[u]=y+Y;wx[u]=X-x;wy[u]=Y-y;
 if(r-l>6){int h=(l+r)/2;bool hor=wx[u]>=wy[u];nth_element(seq+l,seq+h,seq+r,[&](int a,int b){return hor?cx[a]<cx[b]:cy[a]<cy[b];});build(l,h);child[u]=build(h,r);}
 return u;
}
// Both beacon endpoints are outside every disk; only its interior blocks sight.
inline bool hit(int t,int x,int y,int dx,int dy,int sq){
 int a=cx[t]-x,b=cy[t]-y,k=dx*a+dy*b;
 if((unsigned)(k-1)>=(unsigned)(sq-1))return false;
 long long c=dx*b-dy*a;return c*c<1LL*rad[t]*rad[t]*sq;
}

constexpr int L=24,K=4*L;
int ux[K+1],uy[K+1],cut[N][K];unsigned char known[N][N];
inline int sector(int x,int y){
 int a=abs(x),b=abs(y),q=(x>=0?(y>=0?0:3):(y>=0?1:2)),t=(q&1)?a:b;
 int z=q*L+L*t/(a+b);return z==K?0:z;
}
// A disk may hide a whole direction sector beyond its tangent distance.
void offer(int i,int t){
 if(known[i][t])return;known[i][t]=1;
 int x=cx[t]-px[i],y=cy[t]-py[i],rs=rad[t]*rad[t],D=x*x+y*y-rs;
 if(D>1LL*rs*4*L*L)return;
 int w=sector(x,y);auto within=[&](int j){int a=ux[j],b=uy[j];long long c=x*b-y*a;return a*x+b*y>0&&c*c<1LL*rs*(a*a+b*b);};
 bool left=within(w),right=within(w+1);if(left&&right)cut[i][w]=min(cut[i][w],D);
 if(left){int a=w;do{a=a?a-1:K-1;if(!within(a))break;cut[i][a]=min(cut[i][a],D);}while(a!=w);}
 if(right){int a=w+1;if(a==K)a=0;while(within(a+1)){cut[i][a]=min(cut[i][a],D);if(++a==K)a=0;}}
}
void setup(){
 for(int i=0;i<=K;i++){int q=i/L%4,t=i%L;int a=L-t,b=t;if(q&1)swap(a,b);ux[i]=(q==1||q==2)?-a:a;uy[i]=(q>=2)?-b:b;}
 for(int i=0;i<n;i++)fill(cut[i],cut[i]+K,1000000000);
}

constexpr int CAP=110000;
int slab[2*N],base[2*N],step[2*N],sz[2*N],off[CAP],items[CAP],oc=1,ic=0;

int vx[2*N],vy[2*N],lower[2*N],upper[2*N],nout[2*N];int point[N],ns[N],lp[N],pad[N];
// Fit narrow obstacle bands in integral rotated coordinates. A partial band may
// certify an intersection, but never certifies a clear segment by itself.
void strips(int u){
 int count=endp[u]-beg[u];if(count<24)return;
 int aa=seq[beg[u]+count/6],bb=seq[beg[u]+5*count/6];
 int nx=cx[bb]-cx[aa],ny=cy[bb]-cy[aa],g=gcd(abs(nx),abs(ny));if(g){nx/=g;ny/=g;}
 if(max(abs(nx),abs(ny))>128){double f=128./max(abs(nx),abs(ny));nx=lround(nx*f);ny=lround(ny*f);}
 int best=150,bx=0,by=0,bot=0,top=0,low=0,high=0;

 int fx[5]={1,0,nx},fy[5]={0,1,ny};
 for(int h=3;h<5;h++){int aa=seq[beg[u]+count*(h==3?3:6)/17],bb=seq[beg[u]+count*(h==3?9:13)/17],x=cx[bb]-cx[aa],y=cy[bb]-cy[aa],g=gcd(abs(x),abs(y));if(g){x/=g;y/=g;}if(max(abs(x),abs(y))>128){double d=128./max(abs(x),abs(y));x=lround(x*d);y=lround(y*d);}fx[h]=x;fy[h]=y;}
 for(int heading=0;heading<(u==1?5:3);heading++){
  int x=fx[heading],y=fy[heading];if(!x&&!y)continue;
  double norm=sqrt(double(x*x+y*y));int mn=1000000000,mx=-mn;
  for(int z=beg[u];z<endp[u];z++){int t=seq[z],k=z-beg[u];point[k]=t;lp[t]=cx[t]*x+cy[t]*y;ns[t]=cy[t]*x-cx[t]*y;pad[t]=ceil(rad[t]*norm);if(1LL*pad[t]*pad[t]<1LL*rad[t]*rad[t]*(x*x+y*y))pad[t]++;mn=min(mn,lp[t]-pad[t]);mx=max(mx,lp[t]+pad[t]);}
  sort(point,point+count,[](int a,int b){return ns[a]<ns[b];});
  int tmax=(u==1?count/4:4),l=1000000000,h=-l;for(int z=tmax;z<count-tmax;z++){int t=point[z];l=min(l,ns[t]-pad[t]);h=max(h,ns[t]+pad[t]);}
  int prev=tmax;
  for(int trim:{tmax,4,0}){
   for(int z=trim;z<prev;z++)for(int t:{point[z],point[count-1-z]}){l=min(l,ns[t]-pad[t]);h=max(h,ns[t]+pad[t]);}prev=trim;
   int out=0;for(int z=0;z<trim;z++)for(int t:{point[z],point[count-1-z]})out+=ns[t]-pad[t]<l||ns[t]+pad[t]>h;
   int grade=1000LL*(h-l)/(1+mx-mn)+100*out/count;
   if(grade<best){best=grade;bx=x;by=y;low=l;high=h;bot=mn;top=mx;}
  }
 }
 if(bx||by){
  int sh=0;while(((top-bot)>>sh)>=min(2048,4*count))sh++;int B=((top-bot)>>sh)+1,at=oc,total=0;
  if(at+B+1<CAP){
   fill(off+at,off+at+B+1,0);double norm=sqrt(double(bx*bx+by*by));
   for(int z=beg[u];z<endp[u];z++){int t=seq[z];lp[t]=bx*cx[t]+by*cy[t]-bot;ns[t]=bx*cy[t]-by*cx[t];int r=ceil(rad[t]*norm);r+=1LL*r*r<1LL*rad[t]*rad[t]*(bx*bx+by*by);pad[t]=r;
    if(ns[t]-r<low||ns[t]+r>high){++nout[u];continue;}
    int l=(lp[t]-r)>>sh,h=(lp[t]+r)>>sh;total+=h-l+1;for(int k=l;k<=h;k++)off[at+k+1]++;
   }
   if(ic+total<CAP){int ptr[2048];off[at]=ic;for(int k=0;k<B;k++){ptr[k]=off[at+k];off[at+k+1]+=ptr[k];}
    for(int z=beg[u];z<endp[u];z++){int t=seq[z],r=pad[t];if(ns[t]-r<low||ns[t]+r>high)continue;
     for(int k=(lp[t]-r)>>sh,f=(lp[t]+r)>>sh;k<=f;k++)items[ptr[k]++]=t;}
    slab[u]=at;vx[u]=bx;vy[u]=by;lower[u]=low;upper[u]=high;step[u]=sh;sz[u]=B;base[u]=bot;ic+=total;oc+=B+1;return;
   }
  }
 }
 if(child[u]){strips(u+1);strips(child[u]);}
}
// -2: expensive near-parallel query, use the normal hierarchy instead.
int narrow(int u,int x,int y,int dx,int dy,int sq){
 const int miss=nout[u]?-2:-1;
 int A=vx[u],B=vy[u],a=A*y-B*x,v=A*x+B*y,da=A*dy-B*dx,dv=A*dx+B*dy,lo=lower[u],hi=upper[u];
 int left=min(a,a+da),right=max(a,a+da);if(left>hi||right<lo)return miss;
 int low=min(v,v+dv),high=max(v,v+dv);
 if(da){double f=(double)dv/da;
  double h1=v+(max(lo,left)-a)*f,h2=v+(min(hi,right)-a)*f;
  low=max(low,(int)(min(h1,h2)-1.0));high=min(high,(int)(max(h1,h2)+1.0));}
 int bot=base[u],sh=step[u];if(high<bot||low>=bot+(sz[u]<<sh))return miss;
 int l=(max(low,bot)-bot)>>sh,r=min(sz[u]-1,(high-bot)>>sh);if(r-l>12)return -2;
 int*idx=off+slab[u];for(int c=l;c<=r;c++)for(int k=idx[c];k<idx[c+1];k++)if(hit(items[k],x,y,dx,dy,sq))return items[k];
 return miss;
}
int blocked(int i,int j){
 int x=px[i],y=py[i],dx=px[j]-x,dy=py[j]-y,ax=abs(dx),ay=abs(dy),z=ax+ay;if(!z)return -1;
 int sq=dx*dx+dy*dy;if(slab[1]){int t=narrow(1,x,y,dx,dy,sq);if(t!=-2)return t;}
 int a=sector(dx,dy),b=(a>=K/2?a-K/2:a+K/2);
 if(sq>min(cut[i][a],cut[j][b]))return m;
 for(int t:{nearby[i][a],nearby[j][b]})if(t>=0&&hit(t,x,y,dx,dy,sq)){offer(i,t);offer(j,t);return t;}
 int mx=x+px[j],my=y+py[j],stack[24],cnt=1;stack[0]=1;
 while(cnt){int u=stack[--cnt];
  if(abs(xx[u]-mx)>wx[u]+ax||abs(yy[u]-my)>wy[u]+ay)continue;
  if(abs(dx*(yy[u]-2*y)-dy*(xx[u]-2*x))>ax*wy[u]+ay*wx[u])continue;
  if(u!=1&&slab[u]){int t=narrow(u,x,y,dx,dy,sq);if(t>=0){nearby[i][a]=nearby[j][b]=t;offer(i,t);offer(j,t);return t;}if(t==-1)continue;}
  if(child[u]){int v=u+1,w=child[u];if((xx[v]-xx[w])*dx+(yy[v]-yy[w])*dy<0)swap(v,w);stack[cnt++]=v;stack[cnt++]=w;}
  else for(int k=beg[u];k<endp[u];k++){int t=seq[k];if(hit(t,x,y,dx,dy,sq)){nearby[i][a]=nearby[j][b]=t;offer(i,t);offer(j,t);return t;}}
 }
 return -1;
}

// A small number of established components can be checked in component pairs.
// Their spanning segments stay in their joint bounding box. A disk which cuts
// the full horizontal or vertical extent between them excludes every such edge.

bool covered(int den,int X,int Y){
 int stack[24],cnt=1;stack[0]=1;
 while(cnt){int u=stack[--cnt];if(abs(2*X-den*xx[u])>den*wx[u]||abs(2*Y-den*yy[u])>den*wy[u])continue;
  if(child[u]){stack[cnt++]=u+1;stack[cnt++]=child[u];}else for(int k=beg[u];k<endp[u];k++){int t=seq[k];long long dx=den*cx[t]-X,dy=den*cy[t]-Y,r=den*rad[t];if(dx*dx+dy*dy<r*r)return true;}
 }return false;
}
// For components on parallel lattice lines, all points at a given fraction
// along connecting segments lie in one arithmetic progression. Covering the
// ENTIRE progression with disk interiors rules out every cross edge.
bool cutwall(const int*A,int nA,const int*B,int nB){
 if(nA*nB<2000)return false;int a=A[0],b=B[0],gx=0,gy=0;
 for(int k=1;k<nA&&!gx&&!gy;k++){gx=px[A[k]]-px[a];gy=py[A[k]]-py[a];}
 if(!gx&&!gy)return false;int g=gcd(abs(gx),abs(gy));gx/=g;gy/=g;
 int lo[2]={},hi[2]={},gcdt[2]={};
 for(int z=0;z<2;z++){
  auto V=z?B:A;int n=z?nB:nA,h=V[0];
  for(int k=1;k<n;k++){int dx=px[V[k]]-px[h],dy=py[V[k]]-py[h];if(gx*dy!=gy*dx)return false;int t=gx?dx/gx:dy/gy;
   lo[z]=min(lo[z],t);hi[z]=max(hi[z],t);gcdt[z]=gcd(gcdt[z],abs(t));}
 }
 for(int den:{2,3,4,5})for(int v=1;v<den;v++)if(gcd(v,den)==1){
  int w=den-v,bot=w*lo[0]+v*lo[1],top=w*hi[0]+v*hi[1],step=gcd(w*gcdt[0],v*gcdt[1]);
  if(!step||(top-bot)/step>4*(nA+nB))continue;
  int X=w*px[a]+v*px[b],Y=w*py[a]+v*py[b];bool ok=true;
  for(int t=bot;t<=top;t+=step)if(!covered(den,X+gx*t,Y+gy*t)){ok=false;break;}
  if(ok)return true;
 }return false;
}
void grouped(){
 int label[N]={},ids[25],member[25][N],X0[25],X1[25],Y0[25],Y1[25],sz0[25]={},groups=0,keep[N];

 for(int i=0;i<n;i++){int p=find(i);if(!label[p]){int k=groups++;label[p]=k+1;ids[k]=i;X0[k]=X1[k]=px[i];Y0[k]=Y1[k]=py[i];}
  int k=label[p]-1;X0[k]=min(X0[k],px[i]);X1[k]=max(X1[k],px[i]);Y0[k]=min(Y0[k],py[i]);Y1[k]=max(Y1[k],py[i]);member[k][sz0[k]++]=i;}
 bool full=true;int budget=6500;
 auto index=[&](int size,bool entire){
  nodes=0;oc=1;ic=0;memset(child,0,sizeof child);memset(slab,0,sizeof slab);memset(nout,0,sizeof nout);
  if(entire)iota(seq,seq+m,0);else copy(keep,keep+size,seq);
  build(0,size);strips(1);full=entire;
 };
 for(int a=0;a<groups&&num>1;a++)for(int b=a+1;b<groups;b++){
  if(find(ids[a])==find(ids[b]))continue;int l=min(X0[a],X0[b]),r=max(X1[a],X1[b]),d=min(Y0[a],Y0[b]),u=max(Y1[a],Y1[b]),count=0;bool barred=false;
  for(int t=0;t<m;t++){int x=cx[t],y=cy[t],v=rad[t];if(x+v<l||x-v>r||y+v<d||y-v>u)continue;
   if(((X1[a]<=x&&x<=X0[b])||(X1[b]<=x&&x<=X0[a]))&&y-v<d&&u<y+v){barred=true;break;}
   if(((Y1[a]<=y&&y<=Y0[b])||(Y1[b]<=y&&y<=Y0[a]))&&x-v<l&&r<x+v){barred=true;break;}keep[count++]=t;
  }
  if(barred)continue;if(full&&cutwall(member[a],sz0[a],member[b],sz0[b]))continue;if(!count){join(ids[a],ids[b]);continue;}
  bool sub=count*4<3*m&&sz0[a]*sz0[b]>=4000&&budget>=count;
  if(sub){index(count,false);budget-=count;}else if(!full)index(m,true);
  bool ok=false;for(int i=0;i<sz0[a]&&!ok;i++)for(int j=0;j<sz0[b];j++)if(blocked(member[a][i],member[b][j])<0){ok=true;break;}
  if(ok)join(ids[a],ids[b]);
 }
}
int main(){
 if(scanf("%d%d",&n,&m)!=2)return 1;
 for(int i=0;i<n;i++)scanf("%d%d",px+i,py+i);
 for(int i=0;i<m;i++)scanf("%d%d%d",cx+i,cy+i,rad+i);
 setup();
 if(!m||n<2){puts("0");return 0;}
 iota(seq,seq+m,0);build(0,m);strips(1);iota(par,par+n,0);fill(ds,ds+n,1);memset(nearby,-1,sizeof nearby);num=n;
 int ids[N];iota(ids,ids+n,0);

 // On a common line, visible consecutive pairs preserve every collinear connection.
 // A few points away from the line are handled by all their incident edges.
 if(n>=2){
  int sample[]={0,n/4,n/2,3*n/4,n-1};
  for(int s=0;s<4;s++){int a=sample[s],b=sample[s+1],gx=px[b]-px[a],gy=py[b]-py[a];if(!gx&&!gy)continue;
   int count=0,z=0,other[13];for(int i=0;i<n;i++){if(gx*(py[i]-py[a])==gy*(px[i]-px[a]))ids[count++]=i;else{if(z==12){z=13;break;}other[z++]=i;}}
   if(z>12)continue;sort(ids,ids+count,[&](int a,int b){return gx?px[a]<px[b]:py[a]<py[b];});
   for(int j=1;j<count;j++)if(blocked(ids[j-1],ids[j])<0)join(ids[j-1],ids[j]);
   for(int j=0;j<z;j++){int i=other[j],k=find(i);for(int h=0;h<n;h++)if(find(h)!=k&&blocked(i,h)<0){join(i,h);k=find(i);}}
   printf("%d\n",num-1);return 0;
  }
  iota(ids,ids+n,0);
 }
 // Witness a few short visible edges first. Every remaining component pair
 // is still checked, so this ordering can only save work.
 for(int dir=0;dir<4&&num>1;dir++){
  auto key=[&](int i){return dir==0?px[i]:dir==1?py[i]:dir==2?px[i]+py[i]:px[i]-py[i];};
  sort(ids,ids+n,[&](int i,int j){int a=key(i),b=key(j);return a!=b?a<b:i<j;});
  for(int h=1;h<=3&&num>1;h++)for(int k=h;k<n;k++){int i=ids[k],j=ids[k-h];if(find(i)!=find(j)&&blocked(i,j)<0)join(i,j);}
 }
 if(num>1&&num<=24)grouped();else for(int u=0;u<n&&num>1;u++){int i=ids[u],k=find(i);for(int v=u+1;v<n;v++){int j=ids[v];if(find(j)!=k&&blocked(i,j)<0){join(i,j);k=find(i);}}}
 printf("%d\n",num-1);
}
