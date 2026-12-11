#include <cstdio>
#include <vector>
#include <algorithm>
#include <bit>
#include <cstdint>
#include <cstring>
// Exact catch-event DP: after at most four seconds no other old caught
// location can remain relevant, and an older one that can still be revisited
// is at grid distance at most two. Short transitions carry just that taboo set.
using namespace std;using U=uint32_t;
constexpr int P=144,G=144*110,T=100004,K=5,MAX=50008;int nr,nc,k,last,origin,diam,age;void(*span)();
int start[G],finish[G],head[T],nxt[MAX],place[MAX],year[MAX],num,was[4096],score[4096],active[4096],na,epoch;
int dx[24],dy[24],dd[24],off[32],bitAt[1024],recip[24],selfb[24],nl[4];unsigned short tr[24][4096];int nb[24],beg[MAX],en[MAX],value[MAX];vector<U>states;int evt[5][G],ans;
int nold,lo,allBest,ancient;alignas(64) short px[MAX],py[MAX],val[MAX];int absolute[MAX];
inline int dist(int x,int y){return abs(x/P-y/P)+abs(x%P-y%P);}
inline void add(int m,int s){if(was[m]!=epoch){was[m]=epoch;active[na++]=m;score[m]=s;}else if(s>score[m])score[m]=s;}
void prep(){int z=0;for(int d=1;d<=3;d++){for(int x=-d;x<=d;x++)for(int y=-d;y<=d;y++)if(abs(x)+abs(y)==d){dx[z]=x;dy[z]=y;dd[z]=d;off[z]=x*P+y;if(d<=2)bitAt[(x+4)*16+y+4]=1<<z;z++;}nl[d]=z;}
 for(int b=0;b<24;b++){int x=dx[b],y=dy[b];recip[b]=bitAt[(4-x)*16+4-y];selfb[b]=bitAt[(4+x)*16+4+y];for(int m=1;m<4096;m++){int f=countr_zero(unsigned(m)),xx=x+dx[f],yy=y+dy[f];tr[b][m]=tr[b][m&(m-1)]|((abs(xx)+abs(yy)<=2)?bitAt[(xx+4)*16+yy+4]:0);}}}
alignas(64) short region[2][G];int gridMode,opSide;int minT=100001,maxT,hist[T],szstart[T];short sid[MAX];int oldunion[MAX];
#if defined(__x86_64__) && !defined(FORCE_BASE)
__attribute__((target_clones("arch=x86-64-v4","avx2","default")))
#endif
void spread(){const short* __restrict a=region[opSide];short* __restrict b=region[opSide^1];int w=(nc+15)&~15;for(int x=4;x<4+nr;x++)for(int y=x*P+4,last=y+w;y<last;y+=16){
#pragma GCC ivdep
 for(int j=0;j<16;j++)b[y+j]=max(a[y+j],max(max(a[y+j-1],a[y+j+1]),max(a[y+j+P],a[y+j-P])));}opSide^=1;}
int uniform=0,gridTop=0,deadline=0;
void inject(int e,int t){int p=place[e],v=value[e];if(v<=uniform||(t>start[p]&&value[evt[t-start[p]-1][p]]>=v))return;if(v>gridTop){gridTop=v;deadline=t+max(k,diam);}auto *f=region[opSide]+p;
 for(int d=-age;d<=age;d++)for(int b=abs(d)-age;b<=age-abs(d);b++)if(b||d)f[d*P+b]=max<short>(f[d*P+b],v);}
#if defined(__x86_64__) && !defined(FORCE_BASE)
#include <immintrin.h>
#define AV __attribute__((target("avx2")))
#define AX __attribute__((target("avx512f,avx512bw,avx512vl")))
AX void sp32(){const short*a=region[opSide];short*b=region[opSide^1];for(int i=4;i<nr+4;i++){int left=i*P+4;for(int y=left;y<left+nc;y+=32){auto v=_mm512_loadu_si512(a+y);v=_mm512_max_epi16(v,_mm512_loadu_si512(a+y-1));v=_mm512_max_epi16(v,_mm512_loadu_si512(a+y+1));v=_mm512_max_epi16(v,_mm512_loadu_si512(a+y-P));v=_mm512_max_epi16(v,_mm512_loadu_si512(a+y+P));_mm512_storeu_si512(b+y,v);}}opSide^=1;}
AV void sp16(){const short*a=region[opSide];short*b=region[opSide^1];for(int i=4;i<nr+4;i++){int left=i*P+4;for(int y=left;y<left+nc;y+=16){auto v=_mm256_loadu_si256((const __m256i*)(a+y));for(int g:{-1,1,-P,P})v=_mm256_max_epi16(v,_mm256_loadu_si256((const __m256i*)(a+y+g)));_mm256_storeu_si256((__m256i*)(b+y),v);}}opSide^=1;}
#endif
int firstSlot[G],offsetId[G],atStart[G],emask[MAX],ehist[MAX];U preds[MAX][3];int maxSeen[10001],endSeen[10001],nextAt[MAX];
int plane[10001][4],witness[10001][4];
int groupbest(int p,int t,int floor){int lower=max(ancient,floor),X=p/P,Y=p%P;int q0=t-X-Y,q1=t-X+Y,q2=t+X-Y,q3=t+X+Y;for(int v=allBest;v>lower;v--){
 if(!maxSeen[v]||plane[v][0]>q0||plane[v][1]>q1||plane[v][2]>q2||plane[v][3]>q3)continue;
 for(int k=0;k<4;k++){int i=witness[v][k];if(sid[i]!=p&&abs(X-px[i])+abs(Y-py[i])<=t-absolute[i])return v;}
 for(int f=maxSeen[v];f;f=nextAt[f]){int i=f-1;if(sid[i]!=p&&abs(X-px[i])+abs(Y-py[i])<=t-absolute[i])return v;}}return lower;}
void bake(int x,const U *ac){int base=firstSlot[x],span=finish[x]-start[x];for(int h=0;h<=span;h++){int e=base+h;for(int dt=1;dt<age;dt++)preds[e][dt-1]=ac[h-dt+3]&((1u<<nl[dt])-1);
 emask[e]=(ac[h+2]&ac[h+4]&15)|((k==5)?(ac[h+1]&ac[h+5]&4080):0);}}
void neighbors0(int x){U ac[10]={};for(int b=0;b<nl[max(0,age-1)];b++){int y=x+off[b];if(!start[y])continue;int A=start[y]-start[x];for(int t=max(-3,A);t<=min(6,A+k-1);t++)ac[t+3]|=1u<<b;}bake(x,ac);}
#if defined(__x86_64__) && !defined(FORCE_BASE)
AX void neighbors32(int x){auto offs=_mm512_loadu_si512(off),off2=_mm512_loadu_si512(off+16);auto a=_mm512_i32gather_epi32(offs,start+x,4),b=_mm512_i32gather_epi32(off2,start+x,4),d=_mm512_set1_epi32(k);U ac[10];
 unsigned va=_mm512_cmpneq_epi32_mask(a,_mm512_setzero_si512()),vb=255u&_mm512_cmpneq_epi32_mask(b,_mm512_setzero_si512());for(int j=0;j<10;j++){auto z=_mm512_set1_epi32(start[x]+j-3);ac[j]=(va&_mm512_cmplt_epu32_mask(_mm512_sub_epi32(z,a),d))|((vb&_mm512_cmplt_epu32_mask(_mm512_sub_epi32(z,b),d))<<16);}bake(x,ac);}
#endif
void neighborhoods(){void(*nb)(int)=neighbors0;
#if defined(__x86_64__) && !defined(FORCE_BASE)
 #ifndef FORCE_AVX2
 if(__builtin_cpu_supports("avx512f")&&__builtin_cpu_supports("avx512bw")&&__builtin_cpu_supports("avx512vl"))nb=neighbors32;
 #endif
#endif
 for(int i=4;i<nr+4;i++)for(int j=4;j<nc+4;j++){int x=i*P+j;firstSlot[x]=evt[0][x];offsetId[x]=firstSlot[x]-start[x];atStart[x]=1+dist(origin,x);if(age>1)nb(x);}}
void storeold(int e,int t){int p=place[e],v=value[e];if(!v)return;if(t>start[p]&&value[evt[t-start[p]-1][p]]>=v)return;
 px[nold]=p/P;py[nold]=p%P;val[nold]=v;absolute[nold]=t;sid[nold]=p;int nd=nold+1,X=p/P,Y=p%P;int f[]={t-X-Y,t-X+Y,t+X-Y,t+X+Y};for(int c=0;c<4;c++)if(!maxSeen[v]||f[c]<plane[v][c]){plane[v][c]=f[c];witness[v][c]=nold;}if(!maxSeen[v])maxSeen[v]=nd;else nextAt[endSeen[v]]=nd;endSeen[v]=nd;nold++;allBest=max(allBest,v);}
unsigned char taken[G];int fuel,zend,endpos;
bool walk(int p,int t){if(t==zend){endpos=p;return true;}if(--fuel<0)return false;taken[p]=1;
 for(int d:{1,P,-1,-P}){int q=p+d;if(!taken[q]&&start[q]<=t+1&&finish[q]>=t+1&&walk(q,t+1)){taken[p]=0;return true;}}
 taken[p]=0;return false;}
int certificate(){int first=last+1,previous=origin,prevtime=1;for(int x=4;x<4+nr;x++)for(int y=4;y<4+nc;y++){int p=x*P+y,e=max(start[p],1+dist(origin,p));if(e<=finish[p])first=min(first,e);}if(first>last)return 0;
 int total=0;fuel=32000;for(int t=first;t<=maxT;){if(!head[t]){t++;continue;}int l=t;while(t<maxT&&head[t+1])t++;zend=t++;int width=zend-l+1;if(width>160||total+width>nr*nc)return -1;
 bool ok=false;for(int h=head[l];h&&fuel>0;h=nxt[h]){int p=place[h];if(prevtime+dist(previous,p)<=l&&walk(p,l)){ok=true;break;}}if(!ok)return -1;total+=width;previous=endpos;prevtime=zend;}return total;}
int all_sites(){int prev=origin,t=1;for(int moment=minT;moment<=maxT;moment++)for(int e=head[moment];e;e=nxt[e]){int p=place[e];if(start[p]!=moment)continue;t=max(moment,t+dist(prev,p));if(t>finish[p])return 0;prev=p;}return nr*nc;}
int intersect0[MAX];
void solve(int e){int x=place[e],t=year[e];epoch++;na=0;int empty=atStart[x]<=t,alive=emask[e];if(t>start[x])empty=max(empty,ehist[e-1]);if(gridMode){int v=max<int>(uniform,region[opSide][x]);if(v)empty=max(empty,1+v);}
 for(int dt=1;dt<age;dt++){int qt=t-dt;for(U bits=preds[e][dt-1];bits;bits&=bits-1){int b=countr_zero(bits),y=x+off[b],f=qt+offsetId[y];if(!value[f]||value[f]<empty)continue;int ban=recip[b],own=selfb[b]&alive;
 if(!(alive&tr[b][oldunion[f]])){int v=value[f]+1-bool(intersect0[f]&ban);if(!own)empty=max(empty,v);else{add(own,v);empty=max(empty,v-1);}continue;}
 for(int h=beg[f];h<en[f];h++){U v=states[h];int m=v&4095;if(m&ban)continue;int s=(v>>12)+1,M=(tr[b][m]&alive)|own;if(!M)empty=max(empty,s);else {add(M,s);empty=max(empty,s-popcount(unsigned(M)));}}}}
 if(!gridMode){int v=groupbest(x,t,empty?empty-1:0);if(v)empty=max(empty,v+1);}ehist[e]=empty;if(empty)add(0,empty);int mx=0;beg[e]=states.size();for(int i=0;i<na;i++){int m=active[i],val=score[m];if(m&&val<=empty)continue;bool dominated=false;for(int u=(m-1)&m;u;u=(u-1)&m)if(was[u]==epoch&&score[u]>=val){dominated=true;break;}if(!dominated){oldunion[e]|=m;states.push_back((val<<12)|m);if(val>mx){mx=val;intersect0[e]=m;}else if(mx==val)intersect0[e]&=m;}}en[e]=states.size();ans=max(ans,value[e]=mx);}
char ibuf[65536];int from=0,to=0;int getnum(){int v=0;char c;do{if(from==to){to=fread(ibuf,1,sizeof ibuf,stdin);from=0;if(!to)return 0;}c=ibuf[from++];}while(c<=' ');do{v=v*10+c-'0';if(from==to){to=fread(ibuf,1,sizeof ibuf,stdin);from=0;if(!to)break;}c=ibuf[from++];}while(c>' ');return v;}
int main(){nr=getnum();nc=getnum();k=getnum();last=getnum();if(nr<1||nc<1||k<1||nr>100||nc>100||k>5||last<1||last>100000)return 1;int a=getnum(),b=getnum();origin=(a+4)*P+b+4;age=max(1,k-1);span=spread;
#if defined(__x86_64__) && !defined(FORCE_BASE)
 if(__builtin_cpu_supports("avx2"))span=sp16;
 #ifndef FORCE_AVX2
 if(__builtin_cpu_supports("avx512bw")&&__builtin_cpu_supports("avx512vl")){span=sp32;}
 #endif
#endif
 diam=nr+nc-2;
 for(int i=0;i<nr;i++)for(int j=0;j<nc;j++){int p=(i+4)*P+j+4;start[p]=getnum();finish[p]=min(last,start[p]+k-1);minT=min(minT,start[p]);maxT=max(maxT,finish[p]);szstart[start[p]]++;for(int t=start[p];t<=finish[p];t++){hist[t]++;int e=++num;evt[t-start[p]][p]=e;place[e]=p;year[e]=t;nxt[e]=head[t];head[t]=e;}}
 long long work=0,hops=1LL*(maxT-minT+1)*nr*nc;int live=0;for(int t=minT;t<=maxT;t++){if(t>age)live+=szstart[t-age];if(t>max(k,diam))live-=szstart[t-max(k,diam)-1];work+=1LL*hist[t]*live;}
 gridMode=hops*2<work;
#ifdef FORCE_GRID
 gridMode=1;
#elif defined(FORCE_LIST)
 gridMode=0;
#endif

#ifndef DISABLE_CERT
 int proven=all_sites();if(!proven)proven=certificate();if(proven>=0){printf("%d\n",proven);return 0;}
#endif
 prep();neighborhoods();states.reserve(num*2);for(int t=minT;t<=maxT;t++){if(gridMode){if(t>=minT+age){if(t>=deadline)uniform=gridTop;if(uniform<gridTop)span();for(int e=head[t-age];e;e=nxt[e])inject(e,t-age);}}else{if(t>age)for(int e=head[t-age];e;e=nxt[e])storeold(e,t-age);while(lo<nold&&absolute[lo]+max(k,diam)<=t){ancient=max(ancient,int(val[lo++]));}}for(int e=head[t];e;e=nxt[e])solve(e);}
 printf("%d\n",ans);}
