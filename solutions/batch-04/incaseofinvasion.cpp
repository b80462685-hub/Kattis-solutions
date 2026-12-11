#include<bits/stdc++.h>
using namespace std;
using U=uint64_t;
constexpr int N=100005,M=200005,S=10,B=17;
constexpr U INF=U(1)<<60;
constexpr unsigned ID=(1u<<B)-1;
constexpr int ALL=1<<S;
int n,m,s,full,src[S],deg[N],off[N];U shiftSrc[S];
uint16_t tieMask[N];int nearParent[N];
uint32_t p[N],ww[M];int eu[M],ev[M];
U tot,cap[S],caps[ALL],h[ALL],zeta[ALL];
int activeN,cit[N];
uint16_t offers[N];
U d[N],nearest[N],arc[2*M];
uint32_t arcSmall[2*M],d32[N]; bool compactArc,compactDist; int coarseShift,nearShift;
inline U edgeAt(int e){return compactArc?arcSmall[e]:arc[e];}
unsigned char owner[N],baseOwner[N];
U baseWeight[S],link0[S][S];vector<U> border[S][S];int touched[N];
int queue0[N];
vector<U> rb[65];
U occupied;
U lastKey;
constexpr int WN=16384;
vector<U> wheel[WN];U wheelMap[WN/64],wheelTop[WN/4096];int wmask;
bool wheelOn;
inline void pqclear(){
 lastKey=occupied=0;
 if(wheelOn){
  for(int q=0;q<WN/4096;q++){U a=wheelTop[q];wheelTop[q]=0;while(a){
   int r=q*64+__builtin_ctzll(a);a&=a-1;
   U b=wheelMap[r];wheelMap[r]=0;
   while(b){wheel[r*64+__builtin_ctzll(b)].clear();b&=b-1;}
  }}
 }else for(auto &b:rb)b.clear();
}
inline void wpush(U key,int v){
 int k=key&wmask,w=k>>6;
 wheel[k].push_back((key<<B)|unsigned(v));
 wheelMap[w]|=U(1)<<(k&63);wheelTop[w>>6]|=U(1)<<(w&63);
 occupied++;
}
inline int wheelFront(){
 int k=lastKey&wmask,w=k>>6;
 U b=wheelMap[w]&(~U(0)<<(k&63));
 if(!b){
  int w0=w,top=w0>>6;int p=(w0&63)+1;
  U a=p==64?0:wheelTop[top]&(~U(0)<<p);
  if(!a){
   int q=top+1;
   while(q<WN/4096 && !wheelTop[q])q++;
   if(q<WN/4096)top=q,a=wheelTop[q];
   else{top=0;while(!wheelTop[top])top++;a=wheelTop[top];}
  }
  w=top*64+__builtin_ctzll(a);b=wheelMap[w];
 }
 k=w*64+__builtin_ctzll(b);
 return k;
}
inline U wheelTake(int k){
 int w=k>>6;
 U x=wheel[k].back();wheel[k].pop_back();lastKey=x>>B;
 if(wheel[k].empty()){
  wheelMap[w]^=U(1)<<(k&63);if(!wheelMap[w])wheelTop[w>>6]^=U(1)<<(w&63);
 }
 occupied--;return x;
}
inline U wpop(){return wheelTake(wheelFront());}

int gwMax=0,gwMin=INT_MAX;
char ibuf[1<<23];
char *in=ibuf;
inline unsigned readu(){
 while(*in<=32)in++;
 #ifndef PORTABLE
 if constexpr(std::endian::native==std::endian::little){
  U w;memcpy(&w,in,8);
  U ends=~w&0x1010101010101010ULL;
  int len=ends?__builtin_ctzll(ends)/8:8;
  U x=(w&0x0f0f0f0f0f0f0f0fULL)<<((8-len)*8);
  x=(x*10+(x>>8))&0x00ff00ff00ff00ffULL;
  x=(x*100+(x>>16))&0x0000ffff0000ffffULL;
  unsigned r=unsigned(x*10000+(x>>32));
  in+=len;
  if(len==8)while(*in>32)r=r*10+(*in++-'0');
  return r;
 }else
 #endif
 {
  unsigned r=0;while(*in>32)r=r*10+(*in++-'0');return r;
 }
}

inline void push(U key,int v){
 if(wheelOn){wpush(key,v);return;}
 U b=(key>>coarseShift)^lastKey;int j=b?64-__builtin_clzll(b):0;
 rb[j].push_back((key<<B)|unsigned(v)); occupied|=U(1)<<j;
}
inline U pop(){
 if(wheelOn)return wpop();
 if(!(occupied&1)){
  int j=__builtin_ctzll(occupied);occupied^=U(1)<<j;
  auto &a=rb[j];
  U mn=~U(0);for(U v:a)mn=min(mn,v);
  lastKey=mn>>(B+coarseShift);
  for(U x:a){
   U b=(x>>(B+coarseShift))^lastKey;int k=b?64-__builtin_clzll(b):0;
   rb[k].push_back(x);occupied|=U(1)<<k;
  }
  a.clear();
 }
 U x=rb[0].back();rb[0].pop_back();if(rb[0].empty())occupied^=1;
 return x;
}
int runs=0,totVisit=0;
template<bool SINGLE,bool LIMIT,typename D> U flood_impl(int sources,U bound,U quota,D *da){
 constexpr U UN=sizeof(D)==4?0xffffffffULL:INF;
 runs++;
 fill(da,da+n,UN);
 int visited=0;
 U people=0,threshold=bound,res=0;
 if(gwMin==gwMax || !m){
  int head=0,tail=0;
  for(int j=0;j<s;j++)if(sources>>j&1){int u=src[j];queue0[tail++]=u;da[u]=0;if constexpr(!SINGLE){owner[u]=j;tieMask[u]=1<<j;nearParent[u]=-1;}}
  while(head<tail){
   int u=queue0[head];U du=da[u];
   if constexpr(LIMIT)if(du>threshold && people>=quota)break;
   head++;visited++;
   if(p[u]){
    people+=p[u];res=max(res,du);
    if constexpr(LIMIT){threshold=max(threshold,du);if(people==tot)break;}
   }
   for(int k=off[u];k<off[u+1];k++){
    int v=edgeAt(k)&ID;
    if(da[v]!=UN){
     if constexpr(!SINGLE)if(da[v]==du+gwMax)tieMask[v]|=tieMask[u];
     continue;
    }
    da[v]=du+gwMax;queue0[tail++]=v;if constexpr(!SINGLE){owner[v]=owner[u];tieMask[v]=tieMask[u];nearParent[v]=u;}
   }
  }
  if constexpr(LIMIT)for(int j=head;j<tail;j++)da[queue0[j]]=UN;
 }else{
  pqclear();
  if constexpr(!LIMIT)coarseShift=wheelOn||gwMin==INT_MAX?0:max(nearShift,31-__builtin_clz(unsigned(gwMin)));
  for(int j=0;j<s;j++)if(sources>>j&1){int u=src[j];push(0,u);da[u]=0;if constexpr(!SINGLE){owner[u]=j;tieMask[u]=1<<j;nearParent[u]=-1;}}
  while(occupied){
   U x=pop(),du=x>>B;int u=x&ID;
   if(da[u]!=du)continue;
   if constexpr(LIMIT)if(du>threshold&&people>=quota)break;
   visited++;
   if(p[u]){
    people+=p[u];res=max(res,du);
    if constexpr(LIMIT){threshold=max(threshold,du);if(people==tot)break;}
   }
   for(int e=off[u];e<off[u+1];e++){
    U a=edgeAt(e),nd=du+(a>>B);int v=a&ID;
    if(nd<da[v]){
     da[v]=nd;
     if constexpr(!SINGLE){owner[v]=owner[u];tieMask[v]=tieMask[u];nearParent[v]=u;}
     push(nd,v);
    }else if constexpr(!SINGLE){if(nd==da[v])tieMask[v]|=tieMask[u];}
   }
  }
 }
 if(nearShift && !wheelOn && gwMin<1<<nearShift && gwMax!=gwMin){
  res=0;for(int z=0;z<activeN;z++)res=max(res,U(da[cit[z]]));
 }
 coarseShift=0;
 totVisit+=visited;
 if constexpr(LIMIT)return threshold;
 return res;
}

template<bool SINGLE,bool LIMIT> U flood(int sources,U bound=0,U quota=0){
 if(compactDist){
  U result=flood_impl<SINGLE,LIMIT>(sources,bound,quota,d32);
  for(int q=0;q<n;q++)d[q]=d32[q];
  return result;
 }
 return flood_impl<SINGLE,LIMIT>(sources,bound,quota,d);
}
int crossingCount,stamp[S],regionsOff[S+1],regionList[N],borderReady;
inline void change(int v,int sh,bool add);
int violated();
void makeBorder(){
 copy(owner,owner+n,baseOwner);
 copy(d,d+n,nearest);
 for(int j=0;j<n;j++)if(p[j])baseWeight[baseOwner[j]]+=p[j];
 for(int j=0;j<s;j++)for(int k=0;k<s;k++)link0[j][k]=j==k?0:INF;
 fill(stamp,stamp+S,-1);
 auto mark=[&](int a,int u){if(stamp[a]==-1)stamp[a]=u;else if(stamp[a]!=u)stamp[a]=-2;};
 for(int e=0;e<m;e++){
  int x=eu[e],y=ev[e],a=baseOwner[x],b=baseOwner[y];
  if(a==b)continue;
  crossingCount++;mark(a,x);mark(b,y);
  link0[a][b]=link0[b][a]=min(link0[a][b],nearest[x]+ww[e]+nearest[y]);

 }
 for(int k=0;k<s;k++)for(int i=0;i<s;i++)for(int j=0;j<s;j++)link0[i][j]=min(link0[i][j],link0[i][k]+link0[k][j]);

}


void makeCrossing(){
 int sizes[S]{},q[S];
 for(int u=0;u<n;u++)sizes[baseOwner[u]]++;
 for(int j=0;j<s;j++)q[j]=regionsOff[j],regionsOff[j+1]=regionsOff[j]+sizes[j];
 for(int u=0;u<n;u++)regionList[q[baseOwner[u]]++]=u;
}
void needBorders(int mask){
 int needed=mask&~borderReady;
 borderReady|=mask;
 while(needed){
  int j=__builtin_ctz(unsigned(needed));needed&=needed-1;
  for(int q=regionsOff[j];q<regionsOff[j+1];q++){
   int u=regionList[q];U du=nearest[u];
   for(int e=off[u];e<off[u+1];e++){
    U a=edgeAt(e);int v=a&ID,k=baseOwner[v];
    if(k!=j)border[j][k].push_back(((du+(a>>B))<<B)|unsigned(v));
   }
  }
 }
}
template<bool LIMIT,typename D> U territory_impl(int mask,U t,U quota,U already,D *da){
 constexpr U UN=sizeof(D)==4?0xffffffffULL:INF;
 runs++;
 fill(da,da+n,UN);
 U have=LIMIT?already:0;
 int used=0,visited=0;
 pqclear();
 for(int j=0;j<s;j++)if(mask>>j&1){
  if constexpr(!LIMIT)have+=baseWeight[j];
  for(int k=0;k<s;k++)if(!(mask>>k&1)){
   for(U x:border[j][k]){
    int v=x&ID;U nd=x>>B;
    if(nd<da[v]){
     if(da[v]==UN)touched[used++]=v;
     da[v]=nd;
     if constexpr(LIMIT)owner[v]=j;
    }
   }
  }
 }

 bool deferred=false;
 static vector<U> seedOrder;
 seedOrder.clear();
 if(wheelOn&&used){
  U lo=INF,hi=0;
  for(int z=0;z<used;z++){U w=da[touched[z]];lo=min(lo,w);hi=max(hi,w);}
  if(hi-lo>unsigned(wmask)){
   deferred=true;seedOrder.resize(used);
   if(hi-lo<=524288){
    static int hist[524289];
    int spread=int(hi-lo)+1;
    fill(hist,hist+spread,0);
    for(int z=0;z<used;z++)hist[da[touched[z]]-lo]++;
    int pref=0;
    for(int q=0;q<spread;q++){int u=hist[q];hist[q]=pref;pref+=u;}
    for(int z=0;z<used;z++){int v=touched[z];U d0=da[v];seedOrder[hist[d0-lo]++]=(d0<<B)|unsigned(v);}
   }else{
    for(int z=0;z<used;z++){int v=touched[z];seedOrder[z]=(U(da[v])<<B)|unsigned(v);}
    sort(seedOrder.begin(),seedOrder.end());
   }
  }
  lastKey=lo;
 }
 if constexpr(!LIMIT)coarseShift=wheelOn||gwMin==INT_MAX?0:31-__builtin_clz(unsigned(gwMin));
 if(!deferred)for(int z=0;z<used;z++){int v=touched[z];push(da[v],v);}
 bool enough=false;
 int seedAt=0;
 while(occupied||seedAt<int(seedOrder.size())){
  U x;
  if(seedAt==int(seedOrder.size()))x=pop();
  else{
   int f=occupied?wheelFront():-1;
   if(f<0 || (seedOrder[seedAt]>>B)<=(wheel[f].back()>>B)){
    x=seedOrder[seedAt++];lastKey=x>>B;
   }else x=wheelTake(f);
  }
  U du=x>>B;int u=x&ID;
  if(da[u]!=du)continue;
  if constexpr(LIMIT)if(enough&&du>t)break;
  visited++;
  if(p[u]){
   if constexpr(LIMIT){
    bool fresh=!(offers[u]&mask);
    change(u,owner[u],true);
    if(fresh){
     have+=p[u];
     if(!enough&&have>=quota){t=max(t,du);enough=true;if(violated()<0)break;}
    }
   }else{
    have+=p[u];if(have==tot)break;
   }
  }
  for(int e=off[u];e<off[u+1];e++){
   U arc0=edgeAt(e),nd=du+(arc0>>B);int v=arc0&ID;
   if(!(mask>>baseOwner[v]&1) && nd<da[v]){
    da[v]=nd;if constexpr(LIMIT)owner[v]=owner[u];
    push(nd,v);
   }
  }
 }
 pqclear();coarseShift=0;
 totVisit+=visited;
 if constexpr(!LIMIT){
  int e=__builtin_ctz(unsigned(mask));
  for(int q=0;q<activeN;q++){int v=cit[q];if(baseOwner[v]==e)da[v]=nearest[v];}
 }
 return t;
}
template<bool LIMIT> U territory(int mask,U t,U quota=0,U already=0){
 needBorders(mask);
 if(compactDist){
  U result=territory_impl<LIMIT>(mask,t,quota,already,d32);
  if constexpr(!LIMIT)for(int q=0;q<activeN;q++){int u=cit[q];d[u]=d32[u];}
  return result;
 }
 return territory_impl<LIMIT>(mask,t,quota,already,d);
}
void build(){
 fill(deg,deg+n,0);
 for(int i=0;i<m;i++)deg[eu[i]]++,deg[ev[i]]++;
 off[0]=0;for(int u=0;u<n;u++)off[u+1]=off[u]+deg[u],deg[u]=off[u];
 for(int i=0;i<m;i++){
  int u=eu[i],v=ev[i];U x=U(ww[i])<<B;
  if(compactArc){arcSmall[deg[u]++]=x|v;arcSmall[deg[v]++]=x|u;}
  else{arc[deg[u]++]=x|v;arc[deg[v]++]=x|u;}
 }
}
inline void change(int v,int sh,bool add){
 int a=offers[v],bit=1<<sh;
 if(add){if(a&bit)return;}else if(!(a&bit))return;
 int b=a^bit;offers[v]=b;h[a]-=p[v];h[b]+=p[v];
}
int violated(){
 memcpy(zeta,h,(full+1)*sizeof(U));
 for(int v=1;v<=full;v*=2)for(int k=0;k<=full;k+=2*v)for(int j=k;j<k+v;j++)zeta[j+v]+=zeta[j];
 U large=0;
 int bad=-1;
 for(int k=0;k<full;k++){
   if(zeta[k]>caps[k]){
    U diff=zeta[k]-caps[k];if(diff>large){large=diff;bad=k;}
   }
 }
 return bad;
}
using E=pair<U,unsigned>;


U lcost[S][S];unsigned lmask[S][S];
void compileUpper(){
 for(int a=0;a<s;a++){
  pair<U,int> tp[S];for(int j=0;j<s;j++)tp[j]={link0[a][j],j};
  sort(tp,tp+s);
  int b=0;
  for(int j=0;j<s;j++){lcost[a][j]=tp[j].first;b|=1<<tp[j].second;lmask[a][j]=b;}
 }
}
void addUpper(U t){
 for(int q=0;q<activeN;q++){
  int v=cit[q],orig=baseOwner[v],a=offers[v];
  if(a==full)continue;
  U extra=t-nearest[v];
  int b=full;
  if(extra<lcost[orig][s-1]){
   int j=1;while(j<s && lcost[orig][j]<=extra)j++;
   b=a|lmask[orig][j-1];
  }
  if(a!=b){offers[v]=b;h[a]-=p[v];h[b]+=p[v];}
 }
}

int tOrder[N],tHead[N],tNext[N];
U relaxTree[N];unsigned char relaxOwner[N];
bool forest;
void makeForest(){
 if(forest)return;forest=true;
 fill(tHead,tHead+n,-1);size_t lo=0,hi=0;
 for(int u=0;u<n;u++){
  int p0=nearParent[u];
  if(p0<0)tOrder[hi++]=u;
  else tNext[u]=tHead[p0],tHead[p0]=u;
 }
 while(lo<hi){
  int u=tOrder[lo++];
  for(int v=tHead[u];v>=0;v=tNext[v])tOrder[hi++]=v;
 }
}
void treeWitness(int mask,U t){
 needBorders(mask);makeForest();
 fill(relaxTree,relaxTree+n,INF);
 for(int j=0;j<s;j++)if(mask>>j&1)for(int k=0;k<s;k++)if(!(mask>>k&1)){
  for(U a:border[j][k]){
   int v=a&ID;U w=a>>B;
   if(w<relaxTree[v]&&w<=t)relaxTree[v]=w,relaxOwner[v]=j;
  }
 }
 for(int z=n-1;z>=0;z--){
  int u=tOrder[z],v=nearParent[u];U w=relaxTree[u];
  if(v>=0&&w<t){
   U nd=w+nearest[u]-nearest[v];
   if(nd<relaxTree[v])relaxTree[v]=nd,relaxOwner[v]=relaxOwner[u];
  }
 }
 for(int z=0;z<n;z++){
  int u=tOrder[z],v=nearParent[u];
  if(v>=0&&relaxTree[v]<t){
   U nd=relaxTree[v]+nearest[u]-nearest[v];
   if(nd<relaxTree[u])relaxTree[u]=nd,relaxOwner[u]=relaxOwner[v];
  }
  if(relaxTree[u]<=t&&p[u])change(u,relaxOwner[u],true);
 }
}

void roadWitness(int mask,U t,int reverseScan){
 for(int e=0;e<m;e++){
  int j=reverseScan?m-1-e:e;
  int u=eu[j],v=ev[j];U w=ww[j];
  bool a=mask>>baseOwner[u]&1,b=mask>>baseOwner[v]&1;
  U du=a?nearest[u]:relaxTree[u],dv=b?nearest[v]:relaxTree[v];
  if(!b && du+w<dv && du+w<=t){
   relaxTree[v]=du+w;relaxOwner[v]=a?baseOwner[u]:relaxOwner[u];
  }
  if(!a && dv+w<du && dv+w<=t){
   relaxTree[u]=dv+w;relaxOwner[u]=b?baseOwner[v]:relaxOwner[v];
  }
 }
 for(int z=0;z<activeN;z++){
  int v=cit[z];if(relaxTree[v]<=t)change(v,relaxOwner[v],true);
 }
}

int quantWitness(int forbidden,U t){
 int mask=full^forbidden;
 constexpr int EQ=4096, EW=(N+63)/64;
 int bit=max(0,32-__builtin_clz(unsigned(max(1,gwMax)))-5);
 U delta=U(1)<<bit;
 if(t/delta>EQ-200)return forbidden;
 if(delta==1)return forbidden;
 needBorders(mask);
 int maxD=int(t/delta)+100;
 static vector<int> qb[EQ];
 for(int j=0;j<=maxD;j++)qb[j].clear();
 static int qd[N];static U real[N],bits[EW],word0[(EW+63)/64];
 static unsigned char who[N];
 fill(qd,qd+n,EQ);
 auto update=[&](int v,int key,U nd,int j){
  if(key<qd[v]){
   qd[v]=key;real[v]=nd;who[v]=j;
   qb[key].push_back(v);
  }else if(key==qd[v]&&nd<real[v])real[v]=nd,who[v]=j;
 };
 for(int j=0;j<s;j++)if(mask>>j&1)for(int k=0;k<s;k++)if(!(mask>>k&1)){
  for(U a:border[j][k]){
   int v=a&ID;U nd=a>>B;
   if(nd<=t)update(v,(nd+delta-1)>>bit,nd,j);
  }
 }
 U missing=zeta[forbidden]-caps[forbidden];int changes=0,checkAfter=0;
 auto one=[&](int u,int key){
  U du=real[u];int own=who[u];
  if(p[u]){
   if(!(offers[u]&mask))missing-=min(missing,U(p[u]));
   changes+=!(offers[u]>>own&1);
   change(u,own,true);
  }
  for(int e=off[u];e<off[u+1];e++){
   U arc0=edgeAt(e),w=arc0>>B,nd=du+w;int v=arc0&ID;
   if(nd<=t && !(mask>>baseOwner[v]&1)){
    int cost=key+int((w+delta-1)>>bit);
    if(cost<=maxD)update(v,cost,nd,own);
   }
  }
 };
 for(int key=0;key<=maxD;key++){
  auto &group=qb[key];
  if(group.size()<128){
   for(int u:group)if(qd[u]==key)one(u,key);
  }else{
   for(int u:group)if(qd[u]==key){int w=u>>6;bits[w]|=U(1)<<(u&63);word0[w>>6]|=U(1)<<(w&63);}
   for(int f=0;f<(EW+63)/64;f++){
    U z=word0[f];word0[f]=0;
    while(z){int w=f*64+__builtin_ctzll(z);z&=z-1;U b=bits[w];bits[w]=0;
     while(b){int u=w*64+__builtin_ctzll(b);b&=b-1;one(u,key);}
    }
   }
  }
  if(!missing&&changes>=checkAfter){checkAfter=changes+512;int q=violated();if(q<0)return q;}
 }
 return violated();
}
U singleCity(int root){
 // Distances are symmetric: one graph search can reveal all shelter capacities.
 fill(d,d+n,INF);d[root]=0;
 pqclear();push(0,root);
 int sh[N];fill(sh,sh+n,-1);for(int j=0;j<s;j++)sh[src[j]]=j;
 U got=0;
 while(occupied){
  U x=pop(),du=x>>B;int u=x&ID;
  if(d[u]!=du)continue;
  if(sh[u]>=0){got+=cap[sh[u]];if(got>=tot)return du;}
  for(int e=off[u];e<off[u+1];e++){
   U arc0=edgeAt(e),nd=du+(arc0>>B);int v=arc0&ID;
   if(nd<d[v])d[v]=nd,push(nd,v);
  }
 }
 return 0;
}
U allDist(U lower){
 vector<E> es;es.reserve(size_t(activeN)*s/2);
 fill(offers,offers+n,0);fill(h,h+full+1,0);h[0]=tot;
 for(int j=0;j<s;j++){
  territory<false>(1<<j,0);
  for(int i=0;i<activeN;i++){
   int u=cit[i];U w=d[u];
   if(w<=lower)change(u,j,true);
   else es.emplace_back(w,(unsigned(u)<<4)|unsigned(j));
  }
 }
 if(violated()<0)return lower;
 int a=0,b=int(es.size())-1;U answer=INF;
 while(a<=b){
  int md=a+(b-a)/2;
  nth_element(es.begin()+a,es.begin()+md,es.begin()+b+1,[](const E &x,const E &y){return x.first<y.first;});
  for(int q=a;q<=md;q++){auto v=es[q].second;change(v>>4,v&15,true);}
  if(violated()<0){
   answer=es[md].first;
   for(int q=a;q<=md;q++){auto v=es[q].second;change(v>>4,v&15,false);}
   b=md-1;
  }else a=md+1;
 }
 return answer;
}

U commonHall(U base){
 vector<pair<U,int>> order;order.reserve(activeN);
 if(activeN>1)for(int q=0;q<activeN;q++){int u=cit[q];order.emplace_back(d[u]-base,p[u]);}
 else order.emplace_back(d[cit[0]]-base,p[cit[0]]);
 sort(order.begin(),order.end());
 int seq[S];iota(seq,seq+s,0);
 sort(seq,seq+s,[](int a,int b){return shiftSrc[a]>shiftSrc[b];});
 U cumulative=0,ans=0,capSuffix=0;
 int i=0;
 for(int q=0;q<s;q++){
   capSuffix+=cap[seq[q]];
   if(caps[full]-capSuffix>=tot)continue;
   U need=tot-(caps[full]-capSuffix);
   while(cumulative<need)cumulative+=order[i++].second;
   ans=max(ans,shiftSrc[seq[q]]+order[i-1].first);
 }
 return ans;
}
U commonStem(){
 if(s<2)return INF;
 int at=-1;
 for(int j=0;j<s;j++){
  int u=src[j],par=-1;U extra=0;
  while(!p[u]){
   int deg0=off[u+1]-off[u];
   if(deg0>1+(par>=0) || deg0==0)break;
   int edge=off[u];U a=edgeAt(edge);
   if(int(a&ID)==par){edge++;if(edge==off[u+1])break;a=edgeAt(edge);}
   par=u;u=a&ID;extra+=a>>B;
  }
  shiftSrc[j]=extra;
  if(j==0)at=u;else if(at!=u)return INF;
 }
 int old=src[0];src[0]=at;
 flood<true,false>(1);
 src[0]=old;
 return commonHall(0);
}

// With one nearest owner for the entire demand, find the lowest common
// ancestor in its chosen shortest-path tree, then independently certify the cut.

U commonProjection(U lower){
 U mass[S]{};
 for(int q=0;q<activeN;q++){int u=cit[q];mass[owner[u]]+=p[u];}
 int own=max_element(mass,mass+s)-mass;
 if(mass[own]*5<tot*4)return INF;
 static unsigned char sid[N];for(int j=0;j<s;j++)sid[src[j]]=j+1;
 static int attach[N];
 fill(attach,attach+n,-1);
 int v0=-1;
 for(int q=0;q<activeN;q++)if(owner[cit[q]]==own && !sid[cit[q]]){v0=cit[q];break;}
 if(v0<0)return INF;
 for(int u=v0;u>=0;u=nearParent[u])attach[u]=u;
 int a=v0;
 for(int q=0;q<activeN;q++){
  int u=cit[q];if(owner[u]!=own||sid[u])continue;
  int v=u;while(attach[v]<0)v=nearParent[v];
  int w=attach[v];
  for(;u!=v;u=nearParent[u])attach[u]=w;
  if(d[w]<d[a])a=w;
  if(a==src[own])break;
 }
 // Only a small number of populated sites may be in shelter-side components.
 static unsigned char side[N];
 int head=0,tail=0,exception[32],nx=0;
 for(int j=0;j<s;j++)if(src[j]!=a)side[src[j]]=1,queue0[tail++]=src[j];
 while(head<tail){
  int u=queue0[head++];
  if(p[u]){if(nx==32)return INF;exception[nx++]=u;}
  for(int e=off[u];e<off[u+1];e++){
   int v=edgeAt(e)&ID;
   if(v!=a&&!side[v])side[v]=1,queue0[tail++]=v;
  }
 }
 if(tail>n/3)return INF; // don't pay repeated searches on a large exterior
 U base=d[a];
 vector<pair<U,U>> baseCities;
 baseCities.reserve(activeN-nx);
 for(int q=0;q<activeN;q++){
  int u=cit[q];if(!side[u])baseCities.emplace_back(d[u]-base,p[u]);
 }
 if(baseCities.empty())return INF;
 auto exterior=[&](int source){
  pqclear();
  for(int i=0;i<tail;i++)d[queue0[i]]=INF;
  d[a]=d[source]=0; // reset anchor if different from the source
  if(a!=source)d[a]=INF;
  push(0,source);
  while(occupied){
   U x=pop(),du=x>>B;int u=x&ID;if(d[u]!=du)continue;
   for(int e=off[u];e<off[u+1];e++){
    U arc0=edgeAt(e);int v=arc0&ID;U nd=du+(arc0>>B);
    if((side[v]||v==a)&&nd<d[v])d[v]=nd,push(nd,v);
   }
  }
 };
 if(!nx){
  exterior(a);
  for(int j=0;j<s;j++)shiftSrc[j]=d[src[j]];
  // Use cumulative thresholds on common distances just as with a stem.
 }
 U ex[32][S];
 if(nx)for(int j=0;j<s;j++){
  exterior(src[j]);shiftSrc[j]=d[a];
  for(int i=0;i<nx;i++)ex[i][j]=d[exception[i]];
 }
 sort(baseCities.begin(),baseCities.end(),[](auto a,auto b){return a.first<b.first;});
 U mass0=0;
 for(auto &x:baseCities)mass0+=x.second,x.second=mass0;
 int ord[S];iota(ord,ord+s,0);
 sort(ord,ord+s,[](int a,int b){return shiftSrc[a]>shiftSrc[b];});
 if(!nx){
  U ans=0,cs=0;size_t q=0;
  for(int j=0;j<s;j++){
   cs+=cap[ord[j]];
   if(caps[full]-cs>=tot)continue;
   U need=tot-(caps[full]-cs);
   while(baseCities[q].second<need)q++;
   ans=max(ans,baseCities[q].first+shiftSrc[ord[j]]);
  }
  return ans;
 }
 U hi=baseCities.back().first+shiftSrc[ord[0]],lo=lower;
 for(int i=0;i<nx;i++)for(int j=0;j<s;j++)hi=max(hi,ex[i][j]);
 auto good=[&](U t){
  fill(h,h+full+1,0);
  U prev=0;int mask=full;
  for(int j=0;j<s;j++){
   U cnt=0,o=shiftSrc[ord[j]];
   if(t>=o){
    auto it=upper_bound(baseCities.begin(),baseCities.end(),t-o,[](U lim,const pair<U,U> &a){return lim<a.first;});
    if(it!=baseCities.begin())cnt=std::prev(it)->second;
   }
   h[mask]=cnt-prev;prev=cnt;
   mask^=1<<ord[j];
  }
  h[0]=mass0-prev;
  for(int i=0;i<nx;i++){
   int set0=0;for(int j=0;j<s;j++)if(ex[i][j]<=t)set0|=1<<j;
   h[set0]+=p[exception[i]];
  }
  return violated()<0;
 };
 while(lo<hi){U mid=(lo+hi)>>1;if(good(mid))hi=mid;else lo=mid+1;}
 return lo;
}


// Capture several demand regions, each certified to have exactly one gateway.
U gateProjection(U lower){
 if(n<1000||s<3)return INF;
 U demand[S]{};
 for(int q=0;q<activeN;q++){int u=cit[q];demand[owner[u]]+=p[u];}
 constexpr int GC=4, EX=96;
 int gates[GC],ng=0;
 static unsigned char group[N],side[N];
 for(int j=0;j<s;j++)if(demand[j]*12>=tot && stamp[j]>=0){
  if(ng==GC)return INF;
  gates[ng]=stamp[j];group[stamp[j]]=++ng;
 }
 if(ng<2)return INF;
 int head=0,tail=0,exs[EX],nx=0;
 for(int j=0;j<s;j++)if(!group[src[j]])side[src[j]]=1,queue0[tail++]=src[j];
 while(head<tail){
  int u=queue0[head++];
  if(p[u]){if(nx==EX)return INF;exs[nx++]=u;}
  for(int e=off[u];e<off[u+1];e++){
   int v=edgeAt(e)&ID;
   if(!group[v]&&!side[v])side[v]=1,queue0[tail++]=v;
  }
  if(tail>n/3)return INF;
 }
 int ext=tail;vector<pair<U,U>> buckets[GC];
 for(int j=0;j<ng;j++){
  int g=gates[j],take=ext,last=ext;
  queue0[last++]=g;
  while(take<last){
   int u=queue0[take++];
   if(p[u])buckets[j].emplace_back(d[u]-d[g],p[u]);
   for(int e=off[u];e<off[u+1];e++){
    int v=edgeAt(e)&ID;
    if(side[v])continue;
    int a=group[v];
    if(a){if(a!=j+1&&u!=g)return INF;continue;}
    group[v]=j+1;queue0[last++]=v;
   }
  }
 }
 // Multi-source start nodes and all gate vertices mark the reduced graph.
 for(int i=0;i<ng;i++){int g=gates[i];side[g]=1;queue0[ext++]=g;}
 U ex[EX][S],ofs[GC][S],hi=lower;
 for(int j=0;j<s;j++){
  pqclear();
  for(int i=0;i<ext;i++)d[queue0[i]]=INF;
  d[src[j]]=0;push(0,src[j]);
  while(occupied){
   U x=pop(),du=x>>B;int u=x&ID;if(d[u]!=du)continue;
   for(int e=off[u];e<off[u+1];e++){
    U arc0=edgeAt(e);int v=arc0&ID;U nd=du+(arc0>>B);
    if(side[v]&&nd<d[v])d[v]=nd,push(nd,v);
   }
  }
  for(int i=0;i<ng;i++)ofs[i][j]=d[gates[i]];
  for(int i=0;i<nx;i++)ex[i][j]=d[exs[i]],hi=max(hi,ex[i][j]);
 }
 int ord[GC][S];
 U inner[GC]{};
 for(int i=0;i<ng;i++){
  auto &b=buckets[i];
  sort(b.begin(),b.end(),[](auto a,auto b){return a.first<b.first;});
  for(auto &x:b)inner[i]+=x.second,x.second=inner[i];
  iota(ord[i],ord[i]+s,0);
  sort(ord[i],ord[i]+s,[&](int a,int b){return ofs[i][a]>ofs[i][b];});
  if(!b.empty())hi=max(hi,b.back().first+ofs[i][ord[i][0]]);
 }
 auto feasible=[&](U t){
  fill(h,h+full+1,0);
  for(int i=0;i<ng;i++){
   auto &b=buckets[i];U prev=0;int mask=full;
   for(int j=0;j<s;j++){
    U cnt=0,o=ofs[i][ord[i][j]];
    if(t>=o){
     auto z=upper_bound(b.begin(),b.end(),t-o,[](U lim,const pair<U,U> &a){return lim<a.first;});
     if(z!=b.begin())cnt=std::prev(z)->second;
    }
    h[mask]+=cnt-prev;prev=cnt;
    mask^=1<<ord[i][j];
   }
   h[0]+=inner[i]-prev;
  }
  for(int i=0;i<nx;i++){
   int mask=0;for(int j=0;j<s;j++)if(ex[i][j]<=t)mask|=1<<j;
   h[mask]+=p[exs[i]];
  }
  return violated()<0;
 };
 U lo=lower;
 while(lo<hi){U mid=(lo+hi)>>1;if(feasible(mid))hi=mid;else lo=mid+1;}
 return lo;
}
U solve(){
 if(!tot)return 0;
 if(activeN==1)return singleCity(cit[0]);
 full=(1<<s)-1;
 for(int k=1;k<=full;k++){int b=__builtin_ctz(unsigned(k));caps[k]=caps[k&(k-1)]+cap[b];}
 U common=commonStem();if(common<INF)return common;
 if(s==1){
  if(gwMin==gwMax || m>n-1)return flood<true,false>(1);
  // A connected graph with n-1 edges is a tree.
  int head=0,tail=1;queue0[0]=src[0];fill(d,d+n,INF);d[src[0]]=0;U res=0;
  while(head<tail){
   int u=queue0[head++];if(p[u])res=max(res,d[u]);
   for(int k=off[u];k<off[u+1];k++){
    U a=edgeAt(k);int v=a&ID;if(d[v]!=INF)continue;
    d[v]=d[u]+(a>>B);queue0[tail++]=v;
   }
  }
  return res;
 }
 U t=flood<false,false>(full);
 for(int i=0;i<activeN;i++){int v=cit[i],a=tieMask[v];offers[v]=a;h[a]+=p[v];}
#ifdef FORCE_FULL
 makeBorder();makeCrossing();return allDist(t);
#endif
 int b=violated();if(b<0)return t;
 U projected=commonProjection(t);if(projected<INF)return projected;
 makeBorder();
 projected=gateProjection(t);if(projected<INF)return projected;
 compileUpper();
 addUpper(t);b=violated();if(b<0)return t;
 makeCrossing();
 bool usedQuant=false;
 if(activeN>=n/3 && m>=n+1000 && crossingCount*5>=m && s>=4){
   int j=max_element(cap,cap+s)-cap,q=full^(1<<j);
   if(cap[j]*5>=tot*2){
    b=quantWitness(zeta[q]>caps[q]?q:b,t);usedQuant=true;
    if(b<0)return t;
   }
 }
 if(s>=4 && activeN>=n/3){
  for(int trials=0;trials<2;trials++){
   U need=zeta[b]-caps[b];int old=b;
   treeWitness(full^b,t);
   b=violated();if(b<0)return t;
   if(b==old && zeta[b]-caps[b] <= (tot-caps[b])/6+1 && n>=4096){
    roadWitness(full^b,t,0);b=violated();if(b<0)return t;
    if(b==old && zeta[b]-caps[b] <= (tot-caps[b])/32+1){
     roadWitness(full^b,t,1);b=violated();if(b<0)return t;
    }
   }
   if(b==old && zeta[b]-caps[b]>=need/2)break;
  }
 }
 if(!usedQuant && s>=4 && activeN>=n/3 && m>=n+1000 && b>=0){
  b=quantWitness(b,t);if(b<0)return t;
 }
 for(int r=0;;r++){
  if(r>=20 || totVisit>n*6)return allDist(t);
  int c=full^b;
  U before=t;t=territory<true>(c,t,tot-caps[b],tot-zeta[b]);
  if(t>before)addUpper(t);
  b=violated();if(b<0)return t;
  if(r<3 && t>before+before/4 && activeN>=n/3 && s>=4 && crossingCount*6<m){
    treeWitness(full^b,t);b=violated();if(b<0)return t;
  }
 }

}
int main(){
 if(!fread(ibuf,1,sizeof(ibuf)-1,stdin))return 0;
 n=readu();m=readu();int so=readu();
 for(int i=0;i<n;i++){
  p[i]=readu();if(p[i])cit[activeN++]=i,tot+=p[i];
 }
 int smallEdges=0;
 for(int j=0;j<m;j++){
  eu[j]=readu()-1;ev[j]=readu()-1;ww[j]=readu();
  gwMax=max(gwMax,int(ww[j]));gwMin=min(gwMin,int(ww[j]));smallEdges+=ww[j]<131072;
 }
 for(int j=0;j<so;j++){
  int v=readu()-1;U w=readu();
  int z=0;while(z<s&&src[z]!=v)z++;
  if(z==s)src[s++]=v;
  cap[z]+=w;
 }
 if(!tot){puts("0");return 0;}
 bool allZero=true;
 for(int i=0;i<activeN;i++){
  int v=cit[i];U c=0;
  for(int j=0;j<s;j++)if(src[j]==v)c=cap[j];
  if(c<p[v]){allZero=false;break;}
 }
 if(allZero){puts("0");return 0;}
 if(gwMax>50000000&&smallEdges<=m/500)nearShift=17;
 compactDist=U(n)*gwMax<0xffffffffULL;
 compactArc=gwMax<(1<<(32-B));
 if(gwMax<WN){wheelOn=true;wmask=gwMax>0?(1u<<(32-__builtin_clz(unsigned(gwMax))))-1:0;}
 build();
 printf("%llu\n",(unsigned long long)solve());
#ifdef TRACE
 fprintf(stderr,"visits %d floods %d\n",totVisit,runs);
#endif
}
