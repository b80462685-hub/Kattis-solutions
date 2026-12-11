#include <bits/stdc++.h>
using namespace std;

const int N=150005,P=4*N+4,C=1000003;
using U=uint64_t;
static int X[N][2],lc[2][N],rc[2][N],sr[2][C],pr[N],mate[P],wire[P];
static int aL[P],aR[P],father[P],sz[P],firstP[P],lastP[P],ran[P],st[P];
static unsigned char known[P],rev[P],cyc[P];
static char kind[N],ib[1<<16],ob[400005];
static unsigned ip,ie,op;
static int monkey,nxtId,Q;

static inline unsigned ch(){
    if(ip==ie){ie=fread(ib,1,sizeof(ib),stdin);ip=0;}
    return ip==ie?0:(unsigned char)ib[ip++];
}
static inline unsigned token(){
    unsigned a=ch();while(a<=32 && a)a=ch();return a;
}
static inline int read(){
    unsigned a=token(),v=0;
    for(;a>32;a=ch())v=v*10+a-'0';
    return v;
}
static inline void print(int v){
    if(v<0){ob[op++]='-';ob[op++]='1';ob[op++]='\n';return;}
    char s[8];int k=0;
    do{s[k++]=char('0'+v%10);v/=10;}while(v);
    while(k)ob[op++]=s[--k];
    ob[op++]='\n';
}
static inline unsigned mix(unsigned x){
    x=(x^(x>>16))*0x7feb352dU;
    x=(x^(x>>15))*0x846ca68bU;
    return x^(x>>16);
}
static inline int port(int a,int d){return 4*a+d;}
static inline void turn(int i){
    if(!i)return;
    rev[i]^=1;swap(aL[i],aR[i]);swap(firstP[i],lastP[i]);
}
static inline void push(int i){
    if(rev[i]){
        turn(aL[i]);turn(aR[i]);rev[i]=0;
    }
}
static inline void pull(int i){
    int l=aL[i],r=aR[i];
    sz[i]=1+sz[l]+sz[r];
    firstP[i]=l?firstP[l]:i;lastP[i]=r?lastP[r]:i;
    if(l)father[l]=i;
    if(r)father[r]=i;
}
static inline int root(int i){while(father[i])i=father[i];return i;}
static int merge0(int x,int y){
    if(!x||!y)return x|y;
    if(ran[x]>ran[y]){
        push(x);aR[x]=merge0(aR[x],y);pull(x);return x;
    }
    push(y);aL[y]=merge0(x,aL[y]);pull(y);return y;
}
static inline int mergeP(int x,int y){
    int z=merge0(x,y);father[z]=0;return z;
}
static pair<int,int> split(int a,int k){
    if(!a)return {0,0};
    push(a);
    if(sz[aL[a]]>=k){
        auto [x,y]=split(aL[a],k);
        aL[a]=y;pull(a);father[a]=0;father[x]=0;
        return {x,a};
    }
    auto [x,y]=split(aR[a],k-1-sz[aL[a]]);
    aR[a]=x;pull(a);father[a]=0;father[y]=0;
    return {a,y};
}
static int boundary(int a,int other){
    int i=a,k=0;
    while(i){st[k++]=i;i=father[i];}
    for(int j=k-1;j>=0;--j)push(st[j]);
    int r=sz[aL[a]];
    int succ=aR[a]?firstP[aR[a]]:0;
    for(int j=1;j<k;++j){
        if(aR[st[j]]==st[j-1])r+=sz[aL[st[j]]]+1;
        else if(!succ)succ=st[j];
    }
    return r+(succ==other);
}
static inline int next(int v,int old){
    return wire[v]==old?mate[v]:wire[v];
}
static int promote(int a){
    int k=0,old=0;
    for(int i=a;i;){
        int j=next(i,old);old=i;
        known[i]=1;ran[i]=int(mix(i));
        aL[i]=aR[i]=0;
        int r=0;
        while(k && ran[st[k-1]]<ran[i])r=st[--k];
        if(k)aR[st[k-1]]=i;
        aL[i]=r;st[k++]=i;
        i=j;
    }
    int z=st[0],e=1;st[0]=z;
    for(int j=0;j<e;++j){
        int i=st[j],l=aL[i],r=aR[i];
        if(l)st[e++]=l;
        if(r)st[e++]=r;
    }
    while(e)pull(st[--e]);
    father[z]=0;
    return z;
}
static inline void joinP(int x,int y){
    if(!known[x]&&!known[y])return;
    int a=known[x]?root(x):promote(x),b=known[y]?root(y):promote(y);
    if(a==b){cyc[a]=1;return;}
    if(lastP[a]!=x)turn(a);
    if(firstP[b]!=y)turn(b);
    mergeP(a,b);
}
static inline void cutP(int x,int y){
    if(!known[x])return;
    int a=root(x);
    if(cyc[a] && ((firstP[a]==x && lastP[a]==y)||(firstP[a]==y && lastP[a]==x))){
        cyc[a]=0;return;
    }
    bool loop=cyc[a];cyc[a]=0;
    int z=boundary(x,y);
    auto [l,r]=split(a,z);
    if(loop)mergeP(r,l);
}
static inline void linkW(int x,int y){joinP(x,y);wire[x]=y;wire[y]=x;}
static inline void splitW(int x,int y){cutP(x,y);wire[x]=wire[y]=0;}
static inline void linkM(int x,int y){joinP(x,y);mate[x]=y;mate[y]=x;}
static inline void splitM(int x,int y){cutP(x,y);mate[x]=mate[y]=0;}

template<int A> static int insertQ(int r,int i,int &p,int &q){
    if(!r)return i;
    if(X[i][A]<X[r][A]){
        q=r;int u=insertQ<A>(lc[A][r],i,p,q);lc[A][r]=u;
        if(pr[u]>pr[r]){
            lc[A][r]=rc[A][u];rc[A][u]=r;return u;
        }
    }else{
        p=r;int u=insertQ<A>(rc[A][r],i,p,q);rc[A][r]=u;
        if(pr[u]>pr[r]){
            rc[A][r]=lc[A][u];lc[A][u]=r;return u;
        }
    }
    return r;
}
template<int A> static int mergeQ(int x,int y){
    if(!x||!y)return x|y;
    if(pr[x]>pr[y]){rc[A][x]=mergeQ<A>(rc[A][x],y);return x;}
    lc[A][y]=mergeQ<A>(x,lc[A][y]);return y;
}
template<int A> static int eraseQ(int r,int i){
    if(r==i)return mergeQ<A>(lc[A][r],rc[A][r]);
    if(X[i][A]<X[r][A])lc[A][r]=eraseQ<A>(lc[A][r],i);
    else rc[A][r]=eraseQ<A>(rc[A][r],i);
    return r;
}
const int HOT=26;
static int hotId[2][C],hotN;
static vector<int> hotAt[HOT];
static U bits0[HOT][15626],bits1[HOT][245],bits2[HOT][4],bits3[HOT];
static inline int low(U x){return __builtin_ctzll(x);}
static inline int high(U x){return 63-__builtin_clzll(x);}
static inline U upto(int i){return ~0ULL>>(63-(i&63));}
static inline void hotSet(int h,int i,bool val){
    int w=i>>6,k=w>>6,f=k>>6;
    U pre=bits0[h][w],b=1ULL<<(i&63),z=val?pre|b:pre&~b;
    bits0[h][w]=z;
    if(bool(z)==bool(pre))return;
    pre=bits1[h][k];b=1ULL<<(w&63);z=val?pre|b:pre&~b;
    bits1[h][k]=z;
    if(bool(z)==bool(pre))return;
    pre=bits2[h][f];b=1ULL<<(k&63);z=val?pre|b:pre&~b;
    bits2[h][f]=z;
    if(bool(z)==bool(pre))return;
    b=1ULL<<f;
    if(val)bits3[h]|=b;else bits3[h]&=~b;
}
static inline int hotNext(int h,int i){
    if(i>=C)return 0;
    int w=i>>6;U z=bits0[h][w]&(~0ULL<<(i&63));
    if(z)return hotAt[h][(w<<6)+low(z)];
    ++w;int k=w>>6;z=bits1[h][k]&(~0ULL<<(w&63));
    if(!z){
        ++k;int f=k>>6;z=bits2[h][f]&(~0ULL<<(k&63));
        if(!z){U a=bits3[h]&(~0ULL<<(f+1));if(!a)return 0;f=low(a);z=bits2[h][f];}
        k=(f<<6)+low(z);z=bits1[h][k];
    }
    w=(k<<6)+low(z);return hotAt[h][(w<<6)+low(bits0[h][w])];
}
static inline int hotPrev(int h,int i){
    if(i<0)return 0;
    int w=i>>6;U z=bits0[h][w]&upto(i);
    if(z)return hotAt[h][(w<<6)+high(z)];
    if(!w)return 0;
    --w;int k=w>>6;z=bits1[h][k]&upto(w);
    if(!z){
        if(!k)return 0;
        --k;int f=k>>6;z=bits2[h][f]&upto(k);
        if(!z){U a=bits3[h]&((1ULL<<f)-1);if(!a)return 0;f=high(a);z=bits2[h][f];}
        k=(f<<6)+high(z);z=bits1[h][k];
    }
    w=(k<<6)+high(z);return hotAt[h][(w<<6)+high(bits0[h][w])];
}
template<int A> static inline void insertAxis(int a){
    int p=0,q=0,key=X[a][A^1],d=A==0?1:0;
    int t=hotId[A][key];
    if(!t){
        lc[A][a]=rc[A][a]=0;
        sr[A][key]=insertQ<A>(sr[A][key],a,p,q);
    }else{
        int x=X[a][A];p=hotPrev(t,x-1);q=hotNext(t,x+1);
        hotAt[t][x]=a;hotSet(t,x,true);
    }
    int u=p?port(p,d):0,v=q?port(q,d^2):0;
    if(u&&v)splitW(u,v);
    if(u)linkW(u,port(a,d^2));
    if(v)linkW(port(a,d),v);
}
template<int A> static inline void eraseAxis(int a){
    int key=X[a][A^1],d=A==0?1:0,p=port(a,d^2),q=port(a,d),u=wire[p],v=wire[q];
    int t=hotId[A][key];
    if(!t)sr[A][key]=eraseQ<A>(sr[A][key],a);
    else {int x=X[a][A];hotAt[t][x]=0;hotSet(t,x,false);}
    if(u)splitW(u,p);
    if(v)splitW(q,v);
    if(u&&v)linkW(u,v);
}
static U temp1[N],temp2[N];
static unsigned hist[4][1024];
static char initType[N];
template<int A> static void build(int n){
    memset(hist,0,sizeof(hist));
    for(int i=1;i<=n;++i){
        U k=(U(X[i][A^1])<<20)|X[i][A];
        temp1[i-1]=(k<<17)|i;
        for(int j=0;j<4;++j){++hist[j][k&1023];k>>=10;}
    }
    U *a=temp1,*b=temp2;
    for(int j=0;j<4;++j){
        unsigned *h=hist[j];
        for(unsigned s=0,t=0;t<1024;++t){unsigned z=h[t];h[t]=s;s+=z;}
        int sh=17+j*10;
        for(int i=0;i<n;++i)b[h[(a[i]>>sh)&1023]++]=a[i];
        swap(a,b);
    }
    int d=A==0?1:0;
    for(int l=0,r;l<n;l=r){
        int key=a[l]>>37;
        for(r=l+1;r<n&&(a[r]>>37)==(unsigned)key;++r){}
        int t=0;
        if(r-l>=8192){t=++hotN;hotId[A][key]=t;hotAt[t].resize(C);}
        int k=0,prev=0;
        for(int j=l;j<r;++j){
            int v=a[j]&((1<<17)-1);
            if(prev){
                int p=port(prev,d),q=port(v,d^2);
                wire[p]=q;wire[q]=p;
            }
            prev=v;
            if(t){int x=X[v][A];hotAt[t][x]=v;hotSet(t,x,true);}
            else{
                int w=0;
                while(k && pr[st[k-1]]<pr[v])w=st[--k];
                if(k)rc[A][st[k-1]]=v;
                lc[A][v]=w;st[k++]=v;
            }
        }
        if(!t)sr[A][key]=st[0];
    }
}
static inline int at(int x,int y){
    int t=hotId[0][y];if(t)return hotAt[t][x];
    int r=sr[0][y];
    while(r && X[r][0]!=x)r=x<X[r][0]?lc[0][r]:rc[0][r];
    return r;
}
static inline void insert(int i,int x,int y){
    X[i][0]=x;X[i][1]=y;pr[i]=int(mix(i*3+1));
    insertAxis<0>(i);insertAxis<1>(i);
}
static inline void setMirror(int a,char t){
    int q=port(a,0);
    if(kind[a]){
        int p=kind[a]=='/'?3:1;
        splitM(q,q+p);splitM(q+2,q+(p^2));
    }
    kind[a]=t;
    if(t){
        int p=t=='/'?3:1;
        linkM(q,q+p);linkM(q+2,q+(p^2));
    }
}
static inline int fire(int p){
    if(!wire[p])return -1;
    if(!known[p]){
        int i=p,j=0;
        for(int k=0;k<128;++k){
            int v=next(i,j);
            if(!v)return (i>>2)<=monkey?(i>>2):-1;
            j=i;i=v;
        }
        promote(p);
    }
    int r=root(p),v=(firstP[r]==p?lastP[r]:firstP[r])>>2;
    return v<=monkey?v:-1;
}
static inline int decode(int x,int s){int a=x+s;return a>=C?a-C:a;}
int main(){
    monkey=read();int m=read();Q=read();nxtId=monkey+m;
    for(int i=1;i<=monkey+m;++i){
        X[i][0]=read();X[i][1]=read();pr[i]=int(mix(i*3+1));
        if(i>monkey)initType[i]=token();
    }
    build<0>(monkey+m);build<1>(monkey+m);
    for(int i=monkey+1;i<=monkey+m;++i)setMirror(i,initType[i]);
    int s=0;
    while(Q--){
        int t=read();
        if(t==1){
            int a=read(),x=decode(read(),s),y=decode(read(),s);
            eraseAxis<0>(a);eraseAxis<1>(a);insert(a,x,y);
        }else if(t==2){
            int x=decode(read(),s),y=decode(read(),s);
            char c=token();int a=at(x,y);
            if(c=='.'){setMirror(a,0);eraseAxis<0>(a);eraseAxis<1>(a);}
            else{
                if(!a){a=++nxtId;insert(a,x,y);}
                setMirror(a,c);
            }
        }else{
            int a=read(),d=token();
            int dir=d=='N'?0:d=='E'?1:d=='S'?2:3;
            int w=fire(port(a,dir));
            s+=w;if(s<0)s+=C;else if(s>=C)s-=C;
            print(w);
        }
    }
    fwrite(ob,1,op,stdout);
}
