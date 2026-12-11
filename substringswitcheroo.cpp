#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdint>
#include <cstring>
using namespace std;
using U=uint64_t;
using Key=array<U,5>;
constexpr int N=1005,H=65536;
static char a[N],b[N];
static U pa[N],pb[N],wt[26];
static Key ca[N],cb[N],dict[N];
static int tab[H],linkb[N];
static U mix(U x){
 x+=0x9e3779b97f4a7c15ull;x=(x^(x>>30))*0xbf58476d1ce4e5b9ull;
 x=(x^(x>>27))*0x94d049bb133111ebull;return x^(x>>31);
}
static Key key(const Key p[],int i,int k){
 Key x;for(int g=0;g<5;++g)x[g]=p[i+k][g]-p[i][g];return x;
}
static void prep(const char*s,U*p,Key q[],int*freq,int n){
 for(int i=0;i<n;++i){int c=s[i]-'a';++freq[c];p[i+1]=p[i]+wt[c];
  q[i+1]=q[i];q[i+1][c/6]+=1ull<<(10*(c%6));}
}
static int period(const char*s,int n){
 int pi[N]{};for(int i=1,j=0;i<n;++i){while(j&&s[i]!=s[j])j=pi[j-1];j+=s[i]==s[j];pi[i]=j;}
 return n-pi[n-1];
}
static int cap(const char*s,int*maxcnt,int n){
 int f[26]{},l=0,res=0;for(int r=0;r<n;r++){
  int c=s[r]-'a';++f[c];while(f[c]>maxcnt[c])--f[s[l++]-'a'];res=max(res,r-l+1);
 }return res;
}
static int exact(int k,int na,int nb){
 for(int j=0;j<nb;j++)dict[j]=key(cb,j,k);sort(dict,dict+nb);
 for(int i=0;i<na;i++)if(binary_search(dict,dict+nb,key(ca,i,k)))return i;
 return -1;
}
static int solve(int n,int &ix){
 int fa[26]{},fb[26]{};prep(a,pa,ca,fa,n);prep(b,pb,cb,fb,n);
 int limit=min(cap(a,fb,n),cap(b,fa,n)),ap=period(a,n),bp=period(b,n);
 for(int k=limit;k;k--){
  int na=min(n+1-k,ap),nb=min(n+1-k,bp),work=0,lim=2*(na+nb);
  for(int j=0;j<nb;j++){unsigned h=unsigned((pb[j+k]-pb[j])>>48);
   linkb[j]=tab[h];tab[h]=(k<<10)|j;}
  for(int i=0;i<na;i++){
   U w=pa[i+k]-pa[i];for(int t=tab[w>>48];t>>10==k;t=linkb[t&1023]){
    if(++work>lim){int pos=exact(k,na,nb);if(pos>=0){ix=pos;return k;}goto nextlength;}
    int j=t&1023;if(pb[j+k]-pb[j]==w&&key(ca,i,k)==key(cb,j,k)){ix=i;return k;}
   }
  }
  nextlength:;
 }return 0;
}
int main(){
 for(int c=0;c<26;c++)wt[c]=mix(c+4294967291ULL);
 int T;if(scanf("%d",&T)!=1)return 0;while(T--){
  scanf("%1000s%1000s",a,b);memset(tab,0,sizeof tab);
  int off=0,k=solve(strlen(a),off);
  if(k){a[off+k]=0;puts(a+off);}else puts("NONE");
 }
}
