#include <bits/stdc++.h>
using namespace std;
using L=int64_t;
constexpr int N=300005;
char buf[22000000],*ptr=buf,out[8500000];int op;
int p[N],w[N],tip[N],path[N];uint8_t kind[N];
L height[N],diam[N],pref[N];
int rd(){
    while(*ptr<=' ')++ptr;
    unsigned x=0;
    do{x=10*x+*ptr++-'0';}while(*ptr>' ');
    return x;
}
void wr(L x){char s[20];int k=0;do{s[k++]=char('0'+x%10);x/=10;}while(x);while(k)out[op++]=s[--k];out[op++]='\n';}
void add(int a,L h,L d){
    diam[a]=max(diam[a],max(d,height[a]+h));
    height[a]=max(height[a],h);
}
int weight(int a,int b){return w[max(a,b)];}
L solve(int n){
    memset(height,0,(n+1)*sizeof(L));
    memset(diam,0,(n+1)*sizeof(L));
    memset(tip,0,(n+1)*sizeof(int));
    memset(kind,0,n+1);
    for(int v=2;v<=n;++v){p[v]=rd();w[v]=rd();}
    L D=0;int A=1,B=1,c=1;
    for(int v=n;v>1;--v){
        int u=p[v];L h=height[v]+w[v],d=height[u]+h;
        if(d>D){
            D=d;A=tip[u]?tip[u]:u;B=tip[v]?tip[v]:v;c=u;
        }
        diam[u]=max(diam[u],max(diam[v],d));
        if(h>height[u]){height[u]=h;tip[u]=tip[v]?tip[v]:v;}
    }
    int a=0,b=n;
    for(int x=A;x!=c;x=p[x]){path[a++]=x;kind[x]=1;height[x]=diam[x]=0;}
    path[a++]=c;kind[c]=1;height[c]=diam[c]=0;
    for(int x=B;x!=c;x=p[x]){path[--b]=x;kind[x]=1;height[x]=diam[x]=0;}
    for(int x=p[c];x;x=p[x]){kind[x]=2;height[x]=diam[x]=0;}
    L best=D;
    for(int v=2;v<=n;++v){
        int u=p[v];int z=kind[u];
        if(z && !kind[v]){
            if(z==1)best=min(best,D-diam[v]);
            add(u,height[v]+w[v],diam[v]);
        }
    }
    for(int i=2;i<=c;++i){
        if(kind[i]!=2 && i!=c)continue;
        int u=p[i];
        if(i==c)best=min(best,D-diam[u]);
        add(i,height[u]+w[i],diam[u]);
    }
    int k=a+n-b;
    memmove(path+a,path+b,(n-b)*sizeof(int));
    L h=height[path[0]],d=diam[path[0]];
    pref[0]=d;
    for(int j=1;j<k;++j){
        int v=path[j];
        h+=weight(v,path[j-1]);d=max(d,max(diam[v],h+height[v]));h=max(h,height[v]);
        pref[j]=d;
    }
    h=height[path[k-1]],d=diam[path[k-1]];
    for(int j=k-1;j>0;--j){
        best=min(best,abs(pref[j-1]-d));
        int v=path[j-1];h+=weight(v,path[j]);d=max(d,max(diam[v],h+height[v]));h=max(h,height[v]);
    }
    return best;
}
int main(){
    fread(buf,1,sizeof buf,stdin);
    for(int n;(n=rd());)wr(solve(n));
    fwrite(out,1,op,stdout);
}
