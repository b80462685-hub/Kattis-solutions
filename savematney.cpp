#include <cstdio>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <vector>
#include <bit>
using namespace std;
constexpr int U=4096;
static int L[U][4],C[4],T=0,now,goal;static char s[510];
static int klen[3][340],sym[3][340][4],cnt[3];
static vector<unsigned char> lower2[U],lower3[U];static vector<unsigned> top[257];static unsigned char m2[U],m3[U];
static unsigned char multiplicity[3][340][4],refmask[3][340];static uint64_t op2[U][120],op3[U][30];
static uint64_t ops(int t,int r,int q){
 uint64_t a=0;int shift=0,pos=0;for(int j=0;j<klen[r][q];j++){int x=sym[r][q][j];if(x){a|=uint64_t((x<<8)|pos)<<shift;shift+=16;}pos+=L[t][x];}return a;
}
// A literal is token 0. Tokens 1..3 reference productions 2..4.
// Zero expanded length denotes an unused rule, not an emitted empty string.
static void init(){for(int r=0;r<3;r++)for(int k=1;k<=4;k++){int P=1,base=4-r;for(int j=0;j<k;j++)P*=base;
 for(int h=0;h<P;h++){int z=h,id=cnt[r]++;klen[r][id]=k;for(int j=0;j<k;j++){int t=z%base;z/=base;int x=sym[r][id][j]=t?t+r:0;++multiplicity[r][id][x];if(x)refmask[r][id]|=1<<x;}}}
 for(int l4:{0,2,3,4}){unsigned ban=l4?0:8;vector<unsigned char>g3[17];
  for(int q=0;q<cnt[2];q++)if(klen[2][q]>=2&&!(refmask[2][q]&ban))g3[multiplicity[2][q][0]+multiplicity[2][q][3]*l4].push_back(q);
  for(int l3=0;l3<=16;l3++){if(l3&&g3[l3].empty())continue;vector<unsigned char>g2[65];unsigned ban2=ban|(l3?0:4);
   for(int q=0;q<cnt[1];q++)if(klen[1][q]>=2&&!(refmask[1][q]&ban2)){
    auto a=multiplicity[1][q];g2[a[0]+a[2]*l3+a[3]*l4].push_back(q);}
   for(int l2=0;l2<=64;l2++){if(l2&&g2[l2].empty())continue;int t=T++;L[t][0]=1;L[t][1]=l2;L[t][2]=l3;L[t][3]=l4;
    m2[t]=l2?klen[1][g2[l2][0]]:0;m3[t]=l3?klen[2][g3[l3][0]]:0;lower2[t]=g2[l2];lower3[t]=g3[l3];
    for(int q:lower2[t])op2[t][q]=ops(t,1,q);for(int q:lower3[t])op3[t][q]=ops(t,2,q);
    for(int q=0;q<cnt[0];q++){int z=refmask[0][q];if((z&ban2)||bool(z&2)!=bool(l2))continue;auto a=multiplicity[0][q];top[a[0]+a[1]*l2+a[2]*l3+a[3]*l4].push_back((t<<9)|q);}
   }
  }
 }
}
// Bind each referenced production to its first occurrence in the target.
static bool bind(int r,int q,int p,int*at){
 int*len=L[now];for(int j=0;j<klen[r][q];j++){int x=sym[r][q][j];if(x){if(at[x]<0)at[x]=p;else if(memcmp(s+p,s+at[x],len[x]))return false;}p+=len[x];}return true;
}
static bool step3(int*at){if(!L[now][2])return !L[now][3]||at[3]>=0;
 if(at[2]<0)return false;for(int q:lower3[now]){if(klen[2][q]>C[2])break;int z[4];memcpy(z,at,sizeof z);if(bind(2,q,at[2],z)&&(!L[now][3]||z[3]>=0))return true;}return false;
}
static bool solve(int n){goal=strlen(s);int total=0,maxl=1;for(int j=0;j<n;j++){total+=C[j];maxl*=C[j];}
 if(goal<=1+total-n)return true;if(goal>maxl)return false;
 unsigned letters=0;for(int i=0;i<goal;i++)letters|=1<<(s[i]-'a');if(popcount(letters)>1+total-n)return false;
 for(unsigned z:top[goal]){now=z>>9;int q=z&511;if(klen[0][q]>C[0]||m2[now]>C[1]||m3[now]>C[2]||L[now][3]>C[3])continue;
  int p[4]={-1,-1,-1,-1};if(!bind(0,q,0,p))continue;
  if(!L[now][1]){if(step3(p))return true;continue;}
  for(int b:lower2[now]){if(klen[1][b]>C[1])break;int a[4];memcpy(a,p,sizeof p);if(bind(1,b,p[1],a)&&step3(a))return true;}
 }return false;
}
using V=uint64_t;
static char text[155][510];static int caps[155][4],nrule[155],out[155];static vector<int> groups[257];static V eqb[7][66][66],plane[66][5],allow[4][5],maskall;static int lg[65];
static V bindm(int r,int q,int p,int*at,V m){
 int*len=L[now];if(r){uint64_t block=r==1?op2[now][q]:op3[now][q];while(block){unsigned op=block&65535,x=op>>8;int b=p+(op&255),a=at[x];if(a<0)at[x]=b;else{int l=len[x],z=lg[l],d=l-(1<<z);m&=eqb[z][a][b]&eqb[z][a+d][b+d];if(!m)return 0;}block>>=16;}return m;}
 for(int j=0;j<klen[0][q];j++){int x=sym[0][q][j];if(x){int a=at[x];if(a<0)at[x]=p;else{int l=len[x],z=lg[l],d=l-(1<<z);m&=eqb[z][a][p]&eqb[z][a+d][p+d];if(!m)return 0;}}p+=len[x];}return m;
}
constexpr int SZ=18*5*66*66;static V tc[SZ];static unsigned char ts[SZ];static int generation;
// The terminal-production subproblem depends only on the two expanded
// lengths and their anchors. A batch tag prevents stale cross-text results.
static V stepm(int*at,V m){int c=L[now][2],d=L[now][3];if(!c)return (!d||at[3]>=0)?m:0;
 if(at[2]<0)return 0;int key=((c*5+d)*66+at[2])*66+at[3]+1;if(ts[key]==generation)return m&tc[key];
 ts[key]=generation;V won=0;for(int q:lower3[now]){V f=(maskall^won)&allow[2][klen[2][q]];if(!f)continue;int z[4];memcpy(z,at,sizeof z);f=bindm(2,q,at[2],z,f);if(f&&(!d||z[3]>=0))won|=f;if(won==maskall)break;}tc[key]=won;return won&m;
}
// One bit per case of the same target length. Precompute masks for equal
// power-of-two substrings; two overlapping blocks test any exact length.
static void batch(const int*ids,int B,int D){
 ++generation;maskall=B==64?~V(0):(V(1)<<B)-1;memset(allow,0,sizeof allow);memset(plane,0,sizeof plane);
 for(int t=0;t<B;t++){int u=ids[t];V bit=V(1)<<t;for(int q=0;q<4;q++)for(int k=0;k<=caps[u][q];k++)allow[q][k]|=bit;
  for(int p=0;p<D;p++){int c=text[u][p]-'a';for(int h=0;h<5;h++)if(c>>h&1)plane[p][h]|=bit;}
 }
 for(int a=0;a<D;a++)for(int b=a;b<D;b++){V diff=0;for(int h=0;h<5;h++)diff|=plane[a][h]^plane[b][h];eqb[0][a][b]=eqb[0][b][a]=~diff;}
 for(int j=1;(1<<j)<=D;j++){int stride=1<<(j-1),z=D+1-2*stride;for(int a=0;a<z;a++)for(int b=0;b<z;b++)eqb[j][a][b]=eqb[j-1][a][b]&eqb[j-1][a+stride][b+stride];}
 V good=0;for(unsigned z:top[D]){now=z>>9;int q=z&511;V m=(maskall^good)&allow[0][klen[0][q]]&allow[1][m2[now]]&allow[2][m3[now]]&allow[3][L[now][3]];
  if(!m)continue;int p[4]={-1,-1,-1,-1};m=bindm(0,q,0,p,m);if(!m)continue;
  if(!L[now][1])good|=stepm(p,m);else for(int b:lower2[now]){V u=m&~good&allow[1][klen[1][b]];if(!u)continue;
   int a[4];memcpy(a,p,sizeof p);u=bindm(1,b,p[1],a,u);if(u)good|=stepm(a,u);if(!(m&~good))break;}
  if(good==maskall)break;
 }for(int t=0;t<B;t++)out[ids[t]]=good>>t&1;
}
int main(){init();for(int k=1;k<=64;k++)lg[k]=bit_width((unsigned)k)-1;
 int t;scanf("%d",&t);for(int u=0;u<t;u++){int n;scanf("%d",&n);nrule[u]=n;int sum=0,p=1;for(int j=0;j<n;j++){scanf("%d",&caps[u][j]);sum+=caps[u][j];p*=caps[u][j];}
  scanf("%509s",text[u]);int d=strlen(text[u]);unsigned lets=0;for(int q=0;q<d;q++)lets|=1<<(text[u][q]-'a');if(d<=1+sum-n){out[u]=1;continue;}
  if(d<=p&&popcount(lets)<=1+sum-n)groups[d].push_back(u);
 }
 for(int d=1;d<=256;d++){auto &v=groups[d];if(d<=64&&v.size()>=2){for(int a=0;a<int(v.size());a+=64)batch(v.data()+a,min<int>(64,v.size()-a),d);}
  else for(int u:v){memcpy(C,caps[u],sizeof C);strcpy(s,text[u]);out[u]=solve(nrule[u]);}}
 for(int u=0;u<t;u++)puts(out[u]?"Yes":"No");
}
