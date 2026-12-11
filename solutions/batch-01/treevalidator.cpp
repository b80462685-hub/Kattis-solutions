#include <bits/stdc++.h>
using namespace std;

constexpr int N=100001,M=200005;
static int n,off[N+1],members[M],p[N],sizeP[N],rootid[N],mark[N];
static int h[N],to[M],nx[M],degreeR[N],ee;
static int st[N+1],adj[M],degL[N],rh[N],rn[M],ru[M],force[2*N];
static int ml[N],mr[N],lay[N],iter[N],q[N],from[N],path[N];
static char ib[1<<16];
static unsigned ip,ie;
static inline unsigned ch() {
    if(ip==ie) {ie=fread(ib,1,sizeof(ib),stdin);ip=0;}
    return ip==ie?0:(unsigned char)ib[ip++];
}
static inline int read() {
    unsigned c=ch(),v=0;
    while(c<=32 && c) c=ch();
    for(;c>32;c=ch()) v=10*v+c-'0';
    return v;
}
static inline int rep(int u) {
    while(u!=p[u]) {p[u]=p[p[u]];u=p[u];}
    return u;
}
static inline bool unite(int a,int b) {
    a=rep(a); b=rep(b);
    if(a==b)return false;
    if(sizeP[a]<sizeP[b])swap(a,b);
    p[b]=a;sizeP[a]+=sizeP[b];
    return true;
}
static inline void edge(int a,int b) {
    to[++ee]=b;nx[ee]=h[a];h[a]=ee;
}

static int match(int nl,int nr) {
    if(!nl)return 0;
    fill(degreeR+1,degreeR+nr+1,0);fill(rh+1,rh+nr+1,0);
    fill(ml+1,ml+nl+1,0);fill(mr+1,mr+nr+1,0);
    int f=0,left=nl;
    for(int u=1;u<=nl;++u) {
        degL[u]=st[u+1]-st[u];
        if(!degL[u])return 1;
        if(degL[u]==1)force[f++]=u;
        for(int j=st[u];j<st[u+1];++j) {
            int v=adj[j];
            ++degreeR[v];ru[j+1]=u;rn[j+1]=rh[v];rh[v]=j+1;
        }
    }
    for(int v=1;v<=nr;++v) if(degreeR[v]==1)force[f++]=-v;
    for(int k=0;k<f;++k) {
        int u=force[k],v=0;
        if(u>0) {
            if(ml[u])continue;
            for(int j=st[u];j<st[u+1];++j)if(!mr[adj[j]]) {v=adj[j];break;}
            if(!v)return 1;
        } else {
            v=-u;u=0;
            if(mr[v]||!degreeR[v])continue;
            for(int j=rh[v];j;j=rn[j])if(!ml[ru[j]]) {u=ru[j];break;}
            if(!u)continue;
        }
        --left;ml[u]=v;mr[v]=u;
        for(int j=st[u];j<st[u+1];++j) {
            int r=adj[j];
            if(!mr[r] && --degreeR[r]==1)force[f++]=-r;
        }
        for(int j=rh[v];j;j=rn[j]) {
            int l=ru[j];
            if(!ml[l]) {
                if(!--degL[l])return 1;
                if(degL[l]==1)force[f++]=l;
            }
        }
    }
    for(int u=1;u<=nl;++u) if(!ml[u]) {
        int b=0;
        for(int j=st[u];j<st[u+1];++j) {
            int v=adj[j];
            if(mr[v])continue;
            if(!b || degreeR[v]<degreeR[b]) {
                b=v;
                if(degreeR[b]==1)break;
            }
        }
        if(b) --left,ml[u]=b,mr[b]=u;
    }
    while(left) {
        int s=0,e=0,d=INT_MAX;
        for(int u=1;u<=nl;++u) {
            if(!ml[u]) q[e++]=u,lay[u]=0;
            else lay[u]=INT_MAX;
        }
        for(;s<e;++s) {
            int u=q[s],j=lay[u]+1;
            if(j>d)break;
            for(int i=st[u];i<st[u+1];++i) {
                int v=mr[adj[i]];
                if(!v)d=j;
                else if(lay[v]==INT_MAX && j<d) lay[v]=j,q[e++]=v;
            }
        }
        if(d==INT_MAX) break;
        copy(st+1,st+nl+1,iter+1);
        for(int base=1;base<=nl;++base) if(!ml[base]) {
            int top=0,u=base;
            from[0]=base;
            for(;;) {
                bool step=false,done=false;
                for(int &i=iter[u];i<st[u+1];) {
                    int r=adj[i++],v=mr[r];
                    if(!v && lay[u]+1==d) {
                        path[top]=r;
                        for(int k=top;k>=0;--k) ml[from[k]]=path[k],mr[path[k]]=from[k];
                        --left;done=true;break;
                    }
                    if(v && lay[v]==lay[u]+1 && lay[v]<d) {
                        path[top]=r;from[++top]=v;u=v;step=true;break;
                    }
                }
                if(done)break;
                if(step)continue;
                lay[u]=INT_MAX;
                if(!top)break;
                u=from[--top];
            }
        }
    }
    return left;
}

static bool proposed() {
    for(int i=1;i<=n;++i)p[i]=i,sizeP[i]=1;
    bool tree=true;
    for(int i=1;i<n;++i) {
        int a=read(),b=read();
        if(!unite(a,b))tree=false;
        if(tree)edge(a,b),edge(b,a);
    }
    if(!tree)return false;
    int tail=1;
    q[0]=1;from[1]=0;
    for(int j=0;j<tail;++j) {
        int u=q[j];
        for(int k=h[u];k;k=nx[k]) if(to[k]!=from[u]) {
            int v=to[k];
            q[tail++]=v;from[v]=u;
            path[v]=k/2+(k&1);
        }
    }
    int w=0;
    for(int i=1;i<n;++i) {
        st[i]=w;
        for(int j=off[i];j<off[i+1];++j)mark[members[j]]=i;
        for(int j=off[i];j<off[i+1];++j) {
            int u=members[j];
            if(from[u] && mark[from[u]]==i)adj[w++]=path[u];
        }
        if(st[i]==w)return false;
    }
    st[n]=w;
    return match(n-1,n-1)==0;
}

static bool existsTree() {
    for(int i=1;i<=n;++i)p[i]=i,sizeP[i]=1;
    for(int i=1;i<n;++i) if(off[i+1]-off[i]==2) {
        if(!unite(members[off[i]],members[off[i]+1])) return false;
    }
    int nr=0;
    for(int i=1;i<=n;++i)if(p[i]==i) rootid[i]=++nr;
    if(nr==1)return true;
    int u=0,w=0;
    fill(mark+1,mark+nr+1,0);
    for(int i=1;i<n;++i) if(off[i+1]-off[i]>2) {
        st[++u]=w;
        for(int j=off[i];j<off[i+1];++j) {
            int v=rootid[rep(members[j])];
            if(mark[v]!=u)mark[v]=u,adj[w++]=v;
        }
        if(w-st[u]<2)return false;
    }
    st[u+1]=w;
    if(match(u,nr)) return false;
    fill(h+1,h+nr+1,0); ee=0;
    for(int j=1;j<=u;++j)
        for(int k=st[j];k<st[j+1];++k) if(adj[k]!=ml[j]) edge(adj[k],ml[j]);
    int free=1;
    while(mr[free])++free;
    q[0]=free;mr[free]=0;
    int tail=1;
    for(int j=0;j<tail;++j) {
        for(int k=h[q[j]];k;k=nx[k]) if(mr[to[k]]) {
            mr[to[k]]=0;q[tail++]=to[k];
        }
    }
    return tail==nr;
}
int main() {
    n=read();
    int k=0;
    for(int i=1;i<n;++i) {
        off[i]=k;
        int s=read();
        while(s--)members[k++]=read();
    }
    off[n]=k;
    unsigned c=ch();
    while(c<=32&&c)c=ch();
    bool yes=c=='Y';
    if(yes) {ch();ch();}
    if(yes && proposed()) puts("WHO IS A GOOD KITTY?");
    else if(existsTree()) {
        puts(yes?"CORIANDER'S OUTPUT IS NOT ONE OF THE CORRECT TREES":
                 "CORIANDER FOUND NO SOLUTIONS BUT THERE ARE SOME");
    } else {
        puts(yes?"CORIANDER FOUND A SOLUTION BUT THERE ARE NONE":"WHO IS A GOOD KITTY?");
    }
}
