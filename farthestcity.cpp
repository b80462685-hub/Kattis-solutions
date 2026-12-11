#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
static unsigned char ib[1<<20];
static char ob[1<<18];
static unsigned char *in=ib, *limit=ib;
static char *out=ob;
inline void refill() {
    size_t left=limit-in;
    memmove(ib,in,left);
    in=ib;
    limit=ib+left+fread(ib+left,1,sizeof(ib)-left,stdin);
}
inline U readu() {
    do {
        if(limit-in<24) refill();
        while(in<limit && *in<=32) ++in;
    } while(in==limit);
    U x=0;
#if __BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__
    while(limit-in>=8) {
        U v;memcpy(&v,in,8);
        if((((v+0x4646464646464646ULL)|(v-0x3030303030303030ULL))&0x8080808080808080ULL)!=0) break;
        v=(v&0x00ff00ff00ff00ffULL)*10+(v>>8&0x00ff00ff00ff00ffULL)-0x0210021002100210ULL;
        v=(v&0x0000ffff0000ffffULL)*100+(v>>16&0x0000ffff0000ffffULL);
        x=x*100000000+uint32_t(v)*10000+uint32_t(v>>32);
        in+=8;
    }
#endif
    for(;;) {
        while(in<limit && *in>32) x=x*10+(*in++-'0');
        if(in<limit) return x;
        refill();
        if(in==limit) return x;
    }
}
inline void flush() {
    fwrite(ob,1,out-ob,stdout);
    out=ob;
}
inline void putu(U x,char end='\n') {
    if(ob+sizeof(ob)-out<24) flush();
    out=to_chars(out,out+24,x).ptr; *out++=end;
}
using I=int64_t;
const int MASK=(1<<19)-1;
vector<I> wide;
void pass(const vector<int>& order,const vector<I>& pos,I circumference,const vector<I>& height) {
    int k=order.size(), r=1;
    vector<int> q(2*k);
    vector<I> scan(2*k);
    for(int i=0;i<k;++i) {
        I h=height[order[i]]+pos[i];
        scan[i]=h;scan[i+k]=h+circumference;
    }
    int front=0,back=0;
    for(int i=0;i<k;++i) {
        if(r<i+1) r=i+1;
        while(front<back && q[front]<=i) ++front;
        while(r<i+k) {
            I coord=r<k?pos[r]:pos[r-k]+circumference;
            if(2*(coord-pos[i])>circumference) break;
            while(back>front && scan[q[back-1]]<=scan[r]) --back;
            q[back++]=r++;
        }
        if(front<back) wide[order[i]]=max(wide[order[i]],scan[q[front]]-pos[i]);
    }
}
int main(){
    int n=readu();
    vector<U> x(n+1);
    vector<int> deg(n+1),child(n+1);
    vector<array<int,3>> e(n);
    for(auto &[a,b,w]:e) {
        a=readu();b=readu();w=readu();
        ++deg[a];++deg[b];
        x[a]^=(U(w)<<19)|b;
        x[b]^=(U(w)<<19)|a;
    }
    vector<int> leaves;
    leaves.reserve(n);
    for(int i=1;i<=n;++i) if(deg[i]==1) leaves.push_back(i);
    vector<I> down(n+1), second(n+1);
    wide.resize(n+1);
    for(size_t i=0;i<leaves.size();++i) {
        int v=leaves[i],u=x[v]&MASK,w=x[v]>>19;
        deg[v]=0;
        if(--deg[u]==1) leaves.push_back(u);
        x[u]^=(U(w)<<19)|v;
        I d=down[v]+w;
        if(d>down[u]) second[u]=down[u],down[u]=d,child[u]=v;
        else if(d>second[u]) second[u]=d;
    }
    vector<U> one(n+1), two(n+1);
    int root=0;
    for(auto [a,b,w]:e) if(deg[a] && deg[b]) {
        root=a;
        if(one[a]) two[a]=(U(w)<<19)|b;
        else one[a]=(U(w)<<19)|b;
        if(one[b]) two[b]=(U(w)<<19)|a;
        else one[b]=(U(w)<<19)|a;
    }
    vector<int> cycle;
    vector<I> coords;
    I length=0;
    int u=root,p=0;
    do {
        cycle.push_back(u);coords.push_back(length);
        U f=(one[u]&MASK)!=p?one[u]:two[u];
        p=u;u=f&MASK;length+=f>>19;
    } while(u!=root);
    pass(cycle,coords,length,down);
    reverse(cycle.begin()+1,cycle.end());
    reverse(coords.begin()+1,coords.end());
    for(size_t i=1;i<coords.size();++i) coords[i]=length-coords[i];
    pass(cycle,coords,length,down);
    for(auto it=leaves.rbegin();it!=leaves.rend();++it) {
        int v=*it,u=x[v]&MASK,w=x[v]>>19;
        wide[v]=w+max(wide[u],child[u]==v?second[u]:down[u]);
    }
    for(int i=1;i<=n;++i) putu(max(wide[i],down[i]),i==n?'\n':' ');
    flush();
}
