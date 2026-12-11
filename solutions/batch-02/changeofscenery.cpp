#include <bits/stdc++.h>
using namespace std;
using U=uint32_t;
using L=uint64_t;
constexpr int N=10005,M=1000005,W=16384,MASK=W-1,V=16383,INF=1<<29;
char in[24000000],*ptr=in;
U edge[M],arc[2*M];uint16_t ww[M];
int indexP[N],route[N],mn[N],ct[N],dd[N],degree[N],st[N+1],tail[W],la[N],rb[N];
L bits[256],words[4],top;
int stamp[N],touched[N],old[N];
int rd(){while(*ptr<=' ')++ptr;int x=0;do{x=10*x+*ptr++-'0';}while(*ptr>' ');return x;}
void setbit(int p){int i=p>>6,j=i>>6;bits[i]|=1ull<<(p&63);words[j]|=1ull<<(i&63);top|=1ull<<j;}
void clearbit(int p){
    int i=p>>6,j=i>>6;
    bits[i]&=~(1ull<<(p&63));if(bits[i])return;
    words[j]&=~(1ull<<(i&63));if(!words[j])top&=~(1ull<<j);
}
void push(int u,int p){
    la[u]=0;rb[u]=tail[p];
    if(rb[u])la[rb[u]]=u;else setbit(p);
    tail[p]=u;
}
void del(int u,int p){
    int l=la[u],r=rb[u];
    if(l)rb[l]=r;else {tail[p]=r;if(!r)clearbit(p);}
    if(r)la[r]=l;
}
int ctz(L p){return __builtin_ctzll(p);}
int next(int p){
    int i=p>>6;
    L b=bits[i]&(~0ull<<(p&63));
    if(b)return (i<<6)+ctz(b);
    int h=i>>6;
    L a=words[h]&(~1ull<<(i&63));
    if(!a){
        L z=top&(~1ull<<h);
        if(!z)z=top;
        h=ctz(z);a=words[h];
    }
    i=(h<<6)+ctz(a);
    return (i<<6)+ctz(bits[i]);
}
int main(){
    fread(in,1,sizeof in,stdin);
    int n=rd(),m=rd(),k=rd();
    if(n==1){puts("no");return 0;}
    for(int i=1;i<=k;++i){int u=rd();route[i]=u;indexP[u]=i;}
    fill_n(mn+1,k,INF);
    for(int i=0;i<m;++i){
        int u=rd(),v=rd(),w=rd(),a=indexP[u],b=indexP[v];
        if(a && b && abs(a-b)==1){
            int z=max(a,b);
            if(w<mn[z]){mn[z]=w;ct[z]=1;}
            else if(w==mn[z])++ct[z];
        }
        edge[i]=U(u)<<14|v;ww[i]=w;
        ++degree[u];++degree[v];
    }
    fill_n(dd+1,n,INF);dd[1]=0;
    for(int i=2;i<=k;++i){
        if(ct[i]>1){puts("yes");return 0;}
        dd[route[i]]=dd[route[i-1]]+mn[i];
    }
    for(int u=1;u<=n;++u){st[u+1]=st[u]+degree[u];degree[u]=st[u];}
    for(int i=0;i<m;++i){
        int u=edge[i]>>14,v=edge[i]&V,w=ww[i];
        if(indexP[u] && indexP[v]){
            if(abs(indexP[u]-indexP[v])>1 && abs(dd[u]-dd[v])==w){puts("yes");return 0;}
            continue;
        }
        arc[degree[u]++]=U(w)<<14|v;arc[degree[v]++]=U(w)<<14|u;
    }
    int ip=1,cur=0;
    while(ip<k || top){
        int q=top?((next(cur&MASK)-cur)&MASK)+cur:INF;
        int u;
        if(ip<k && dd[route[ip]]<=q)u=route[ip++],cur=dd[u];
        else{
            if(q>=dd[n])break;
            cur=q;int p=q&MASK;u=tail[p];del(u,p);
        }
        int t=0;
        for(int i=st[u];i<degree[u];++i){
            U e=arc[i];int v=e&V,x=cur+(e>>14);
            if(indexP[v]){
                if(x==dd[v]){puts("yes");return 0;}
            }else if(x<dd[v] && x<dd[n]){
                if(stamp[v]!=u){stamp[v]=u;old[v]=dd[v];touched[t++]=v;}
                dd[v]=x;
            }
        }
        for(int j=0;j<t;++j){
            int v=touched[j];
            if(old[v]<INF)del(v,old[v]&MASK);
            push(v,dd[v]&MASK);
        }
    }
    puts("no");
}
