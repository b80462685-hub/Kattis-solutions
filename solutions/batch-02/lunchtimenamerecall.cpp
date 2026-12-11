#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
const int N=30,H=1<<15;
static U mul[N+1],seen[H],dp[2][6000],w[31][16];
static int n,m,days[10],ctr,cur[31],ncur,step,target,best;
static unsigned cap;
static U *out;
static inline void push(U sig,int one){
    best=max(best,one);
    if(!sig){
        best=n;return;
    }
    if(step==m-1)return;
    unsigned h=(sig*11400714819323198485ULL)>>(64-15);
    while(seen[h] && seen[h]!=sig)h=(h+1)&(H-1);
    if(!seen[h]){seen[h]=sig;out[ctr++]=sig;}
}
static void gen(int i,int last,int one,U sig,unsigned possible,int known){
    if(best==n)return;
    if(i==ncur){
        unsigned low=1U<<max(0,target-known);
        if(possible&(-low))push(sig,one+known);
        return;
    }
    int s=cur[i],from=(i && cur[i-1]==s)?last:0;
    for(int a=from;a<=s/2&&a<=target;++a){
        unsigned q=((possible<<a)|(possible<<(s-a)))&cap;
        if(q)gen(i+1,a,one+(a==1)+(s-a==1),sig+w[s][a],q,known);
    }
}
int main(){
    if(scanf("%d%d",&n,&m)!=2)return 0;
    for(int i=0;i<m;++i){
        int a;scanf("%d",&a);days[i]=min(a,n-a);
    }
    sort(days,days+m);
    mul[2]=1;
    for(int i=3;i<=n;++i)mul[i]=mul[i-1]*(n/(i-1)+1);
    for(int s=2;s<=n;++s)for(int a=0;a<=s/2;++a)
        w[s][a]=mul[a]+mul[s-a];
    int prev=1;dp[0][0]=mul[n];
    for(step=0;step<m;++step){
        target=days[step];
        cap=(1U<<(target+1))-1;
        ctr=0;out=dp[(step+1)&1];memset(seen,0,sizeof(seen));
        for(int j=0;j<prev&&best<n;++j){
            U code=dp[step&1][j];
            int known=n;
            ncur=0;
            for(int s=n;s>=2;--s){
                if(code<mul[s])continue;
                int k=code/mul[s];code-=k*mul[s];
                known-=s*k;
                while(k--)cur[ncur++]=s;
            }
            gen(0,0,0,0,1,known);
        }
        if(best==n)break;
        prev=ctr;
    }
    printf("%d\n",best);
}
