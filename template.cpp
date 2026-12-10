#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
constexpr int N=1000005,W=(N+63)/64,M=(W+63)/64,K=(M+63)/64;
char s[2*N+5],out[8*N];int z[2*N+5],head[N],nxt[2*N+5],op;
uint8_t ok[N];
int reach[N];
U words[2][W],mid[2][M],top[2][K],last[2];
int hi(U x){return 63-__builtin_clzll(x);}
U low(int n){return ~0ull>>(63-n);}
void setbit(int f,int v){
    int i=v>>6;U a=words[f][i]; words[f][i]=a|(1ull<<(v&63));if(a)return;
    int j=i>>6;a=mid[f][j];mid[f][j]=a|(1ull<<(i&63));if(a)return;
    int k=j>>6;a=top[f][k];top[f][k]=a|(1ull<<(j&63));if(!a)last[f]|=1ull<<k;
}
int prev(int f,int v){
    int i=v>>6;U a=words[f][i]&low(v&63);if(a)return (i<<6)+hi(a);
    int j=i>>6;
    a=mid[f][j]&((1ull<<(i&63))-1);
    if(!a){
        int k=j>>6;
        a=top[f][k]&((1ull<<(j&63))-1);
        if(!a){
            a=last[f]&((1ull<<k)-1);if(!a)return -1;
            k=hi(a);a=top[f][k];
        }
        j=(k<<6)+hi(a);a=mid[f][j];
    }
    i=(j<<6)+hi(a);return (i<<6)+hi(words[f][i]);
}
void writeInt(int x,char end){
    char a[10];int k=0;do{a[k++]=char('0'+x%10);x/=10;}while(x);
    while(k)out[op++]=a[--k];out[op++]=end;
}
int main(){
    int n=fread(s,1,N,stdin);
    while(n && s[n-1]<'a')--n;
    if(!n)return 0;
    int p=n;
    for(int i=1;i<n;++i)if(s[i]!=s[0]){p=i;break;}
    if(p==n){for(int i=1;i<=n;++i)writeInt(i,i<n?' ':'\n');fwrite(out,1,op,stdout);return 0;}
    int alphabet=0,least=p+1;
    for(int i=0;i<n;++i){int b=1<<(s[i]-'a');if(!(alphabet&b)){alphabet|=b;least=max(least,i+1);}}
    int run[26]={};
    for(int i=0;i<n;){
        int j=i+1;while(j<n && s[j]==s[i])++j;
        run[s[i]-'a']=max(run[s[i]-'a'],j-i);
        i=j;
    }
    for(int i=0;i<n;){
        int j=i+1;while(j<n && s[j]==s[i])++j;
        int &k=run[s[i]-'a'];int r=(k+1)/2;
        if(k && j-i>=r){least=max(least,i+r);k=0;}
        i=j;
    }
    s[n]='{';
    for(int i=0;i<n;++i)s[n+1+i]=s[n-1-i];
    int m=2*n+1;
    for(int i=1,l=0,r=0;i<m;++i){
        int a=i<r?min(r-i,z[i-l]):0;
        while(i+a<m && s[a]==s[i+a])++a;
        z[i]=a;if(i+a>r){l=i;r=i+a;}
    }
    z[0]=n;
    int limit=(n-1)/2;
    for(int i=1;i<=limit;++i)if(z[i]>=n-i){limit=i-1;break;}
    for(int q=max(least,limit+1);q<=n;++q)ok[q]=z[n-q]>=q||z[n+1]>=q;
    if(least<=limit){
        int extent=0,period=1;
        for(int q=1;q<=limit;++q){
            if(z[q]>=q && q+z[q]>extent){period=q;extent=q+z[q];}
            if(q>=least)reach[q]=extent<=q?q:extent-(extent-q)%period;
        }
        for(int i=0;i<m;++i){
            int q=min(limit,z[i]);
            if(q>=least){nxt[i+1]=head[q];head[q]=i+1;}
        }
        for(int q=limit;q>=least;--q){
            for(int j=head[q];j;j=nxt[j]){
                int p=j-1;
                if(p<n)setbit(0,p);else setbit(1,m-p);
            }
            if(z[n-q]<q && z[n+1]<q)continue;
            int right=reach[q];
            while(right<n-q){
                int a=max(prev(0,right)+q,prev(1,right+q));
                if(a<=right)break;
                right=a;
            }
            ok[q]=right>=n-q;
        }
    }
    for(int i=1;i<=n;++i)if(ok[i])writeInt(i,i<n?' ':'\n');
    fwrite(out,1,op,stdout);
}
