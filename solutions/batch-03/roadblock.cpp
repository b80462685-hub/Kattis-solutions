#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
using L=int64_t;
constexpr int N=300005, mask=(1<<19)-1;
static char buf[(1<<18)+64],out[16*N],*r=buf,*be=buf,*w=out;
static unsigned shortlen[1000];
static uint32_t three[1000],shortdig[1000];
static int deg[N],Q[N],start[N+1],lab[N],pending[N];
static array<int,2> edge[N];
static U bits[N]; // packed degree and incidence XOR
static L people[N];
constexpr U unit=U(1)<<38;
static U route[2*N],memo[N];
constexpr U extra=U(1)<<38;
static L sum[N],ans[N];
static U info[N];
static array<int,4> T[N]; // parent, jump, depth, root child
inline void refill() {
    if(be-r>=40)return;
    int n=be-r;
    memmove(buf,r,n);r=buf;
    be=buf+n+fread(buf+n,1,(1<<18)-n,stdin);
    *be=0;
}
inline unsigned rd() {
    while (*r<=' ') ++r;
    U z; memcpy(&z,r,8);
    U e=(~z)&0x1010101010101010ULL;
    int k=e ? __builtin_ctzll(e)>>3 : 8;
    r+=k;
    z=(z&0x0f0f0f0f0f0f0f0fULL)<<(8*(8-k));
    z=((z*2561)>>8)&0x00ff00ff00ff00ffULL;
    z=((z*6553601)>>16)&0x0000ffff0000ffffULL;
    unsigned x=(z*42949672960001ULL)>>32;
    if (k==8) while (*r>' ') x=10*x+(*r++-'0');
    ++r;
    return x;
}
inline void putshort(unsigned x) {
    unsigned q=x/1000,b=x%1000;
    unsigned a=q?q:b,l=shortlen[a];
    U v=shortdig[a];
    if(q) v|=U(three[b])<<(8*l),l+=3;
    memcpy(w,&v,8); w+=l;
}
inline void wr(U x) {
    if(x<10) {*w++='0'+x;*w++='\n';return;}
    if (x>=1000000) {
        U q=x/1000000;
        unsigned r=x%1000000;
        if(q>=1000000) {
            unsigned q1=q/1000;
            putshort(q1);
            uint32_t a=three[q%1000];memcpy(w,&a,4);w+=3;
        }else putshort(q);
        U v=U(three[r/1000]) | (U(three[r%1000])<<24);
        memcpy(w,&v,8); w+=6;
    } else putshort(x);
    *w++='\n';
}
void materialize(int u) {
    int p=0;
    while(u && !T[u][2]) { pending[p++]=u; u=T[u][0]; }
    while(p) {
        int i=pending[--p],a=T[i][0],b=T[a][1],c=T[b][1];
        T[i][1]=(T[a][2]-T[b][2]==T[b][2]-T[c][2]) ? c:a;
        T[i][2]=T[a][2]+1;
    }
}
// Materialize jump metadata only for LCA queries within a root-child branch.
inline int lca(int u,int v) {
    if(u==v) return u;
    if(T[u][3]!=T[v][3]) return 0;
    if(!T[u][2]) materialize(u);
    if(!T[v][2]) materialize(v);
    if(T[u][2]<T[v][2]) swap(u,v);
    while(T[u][2]>T[v][2]) {
        int j=T[u][1];
        u=T[j][2]>=T[v][2] ? j : T[u][0];
    }
    if(u==v) return u;
    if(u>v) swap(u,v);
    int h=T[u][0],k=T[v][0]; if(h>k) swap(h,k);
    if(h==k) return h;
    U old=memo[h];
    if(old>>32==unsigned(k)) {
        memo[u]=(U(v)<<32)|uint32_t(old);
        return uint32_t(old);
    }
    int a=u,b=v;
    while(a!=b) {
        int j=T[a][1],q=T[b][1];
        if(j!=q) a=j,b=q;
        else a=T[a][0],b=T[b][0];
    }
    memo[u]=(U(v)<<32)|a;
    return a;
}
bool sparse_core(int n,int m,int root) {
    // Only use the reduction when there are at most 64 compressed paths.
    vector<int> hub={0,root};
    for(int u=1;u<=n;++u) if(u!=root && (bits[u]>>38)!=2 && bits[u]) {
        hub.push_back(u);
        if(int(hub.size())-1+m-n>64) return false;
    }
    for(int u=1;u<int(hub.size());++u) lab[hub[u]]=u;
    vector<array<U,2>> ports;
    for(int e=1;e<=m;++e) {
        auto [a,b]=edge[e];
        int x=lab[a],y=lab[b];
        if(!(x|y) || !bits[a] || !bits[b]) continue;
        U k=U(e)<<19;
        if(x) ports.push_back({U(a),k|b});
        if(y) ports.push_back({U(b),k|a});
    }
    vector<array<int,4>> chains;
    int pos=0;
    for(auto [u0,k0]:ports) {
        if(deg[k0>>19]) continue;
        int u=u0,l=pos; U k=k0;
        do {
            int v=k&mask,e=k>>19;
            Q[pos]=e; sum[pos++]=people[v];
            k=(bits[v]&(unit-1))^((U(e)<<19)|u);
            u=v;
        } while(!lab[u]);
        deg[Q[l]]=deg[Q[pos-1]]=1;
        chains.push_back({lab[u0],lab[u],l,pos});
    }
    int h=hub.size(), k=chains.size();
    int d[64], seen[64]{};
    U mandatory[64]{};
    fill(d,d+h,INT_MAX);
    d[1]=0;
    for(int turn=1;turn<h;++turn) {
        int u=0;
        for(int v=1;v<h;++v) if(!seen[v] && d[v]<d[u]) u=v;
        seen[u]=1;
        for(int i=0;i<k;++i) {
            auto [a,b,l,r]=chains[i];
            int v=a==u?b:b==u?a:0;
            if(v && !seen[v]) {
                int z=d[u]+r-l;
                U nc=mandatory[u]|(U(1)<<i);
                if(z<d[v]) d[v]=z,mandatory[v]=nc;
                else if(z==d[v]) mandatory[v]&=nc;
            }
        }
    }
    L totals[64]{};
    auto add=[&](U s,L x) {
        for(;s;s&=s-1) totals[__builtin_ctzll(s)]+=x;
    };
    for(int u=1;u<h;++u) add(mandatory[u],people[hub[u]]);
    for(auto [a,b,l,r]:chains) {
        int len=r-l;
        // Internal position i takes the left entrance iff 2*i < bound.
        int bound=len+d[b]-d[a];
        int i1=(bound-1)/2, i2=bound/2+1;
        L x=0;
        for(int i=i1;i>=1;--i) {
            x+=sum[l+i-1]; ans[Q[l+i-1]]=x;
        }
        add(mandatory[a],x);
        x=0;
        for(int i=i2;i<len;++i) {
            x+=sum[l+i-1]; ans[Q[l+i]]=x;
        }
        add(mandatory[b],x);
        if(!(bound&1) && bound>0 && bound<2*len)
            add(mandatory[a]&mandatory[b],sum[l+bound/2-1]);
    }
    for(int i=0;i<k;++i)
        if(L x=totals[i])
            for(int j=chains[i][2];j<chains[i][3];++j) ans[Q[j]]+=x;
    return true;
}

// If present, one incidence leads to a shared degree-two sink in the
// current two-city frontier; the other is the arm's continuation.
inline pair<U,U> arm(int u,int v,int e) {
    int b=start[u];
    if(start[u+1]-b!=3)return {};
    U x=route[b],y=route[b+1],z=route[b+2],tail=0;
    if((x>>38)==unsigned(v))tail=x;
    else if((y>>38)==unsigned(v))tail=y;
    else if((z>>38)==unsigned(v))tail=z;
    if(!tail)return {};
    U prior=((x>>19)&mask)==unsigned(e)?x:((y>>19)&mask)==unsigned(e)?y:z;
    if(prior==tail)return {};
    return {x^y^z^prior^tail,tail};
}
int main() {
    refill();
    int n=rd(),m=rd();
    L total=0;
    for(int u=1;u<=n;++u) {refill();total+=(people[u]=rd());}
    for(int i=1;i<=m;++i) {
        refill();
        int a=rd(),b=rd(); edge[i]={a,b};
        U e=U(i)<<19;
        bits[a]=(bits[a]+unit)^(e|b);
        bits[b]=(bits[b]+unit)^(e|a);
    }
    int tail=0;
    for(int u=2;u<=n;++u) if((bits[u]>>38)==1) Q[tail++]=u;
    for(int p=0;p<tail;++p) {
        int u=Q[p];
        U key=bits[u]&(unit-1);
        int e=key>>19,v=key&mask;
        bits[u]=0;
        ans[e]=people[u];
        people[v]+=people[u];
        U t=(bits[v]^((U(e)<<19)|u))-unit;
        bits[v]=t;
        if((t>>38)==1 && v!=1) Q[tail++]=v;
    }
    if (m==n) {
        // Peel leaves, then walk the root stem and the one cycle.
        int u=1, prev=0, len=0;
        U rev=0, key=bits[u]&(unit-1);
        if (bits[u]>>38==1) {
            do {
                prev=u;u=key&mask;int e=key>>19;
                Q[len]=u;lab[len++]=e;
                rev=(U(e)<<19)|prev;
                key=(bits[u]&(unit-1))^rev;
            } while (bits[u]>>38==2);
        }
        int hub=u;
        for(int i=1;i<=m;++i) {
            if(i+12<=m) {
                auto [a,b]=edge[i+12];
                __builtin_prefetch(deg+a,1);
                __builtin_prefetch(deg+b,1);
            }
            auto [a,b]=edge[i];
            int v=(a==hub)?b:(b==hub?a:0);
            if(v && v!=prev && bits[v]) { key=(U(i)<<19)|v; break; }
        }
        int cycle=0;
        L total=0;
        do {
            prev=u;u=key&mask;int e=key>>19;
            deg[cycle]=u;start[cycle++]=e;
            rev=(U(e)<<19)|prev;
            key=(bits[u]&(unit-1))^rev;
            total+=people[u];
        } while(u!=hub);
        L cut=0;
        for(int i=(cycle-1)/2;i>=1;--i) {
            cut+=people[deg[i-1]];
            ans[start[i-1]]=cut;
        }
        cut=0;
        for(int i=cycle/2+1;i<cycle;++i) {
            cut+=people[deg[i-1]];
            ans[start[i]]=cut;
        }
        for(int i=len;i-->0;) {
            ans[lab[i]]=total;
            if(i) total+=people[Q[i-1]];
        }
    } else if (tail<n-1) {
        int root=1;
        if((bits[root]>>38)==1) {
            U key=bits[root]&(unit-1);
            do {
                int next=key&mask,e=key>>19,old=root;
                bits[old]=0;
                total-=people[old];
                ans[e]=total;
                root=next;
                U z=bits[next]^((U(e)<<19)|old);
                if((z>>38)!=2) {bits[next]=z-unit;break;}
                key=z&(unit-1);
            }while(true);
        }
        if(m-n>=64 || !sparse_core(n,m,root)) {
            for(int u=1;u<=n;++u) {
                int d=bits[u]>>38;
                if(d==2 && u!=root) {
                    start[u+1]=start[u]; deg[u]=-2-int(bits[u]&mask);
                } else {
                    start[u+1]=start[u]+d; deg[u]=d ? start[u] : -1;
                }
            }
            for(int i=1;i<=m;++i) {
                if(i+12<=m) {
                    auto [a,b]=edge[i+12];
                    __builtin_prefetch(deg+a,1);
                    __builtin_prefetch(deg+b,1);
                }
                auto [a,b]=edge[i];
                int x=deg[a],y=deg[b];
                U id=U(i)<<19;
                if(x>=0 && y!=-1) {
                    route[x]=id|b|(y<0?U((-2-y)^a)<<38:0);
                    deg[a]=x+1;
                }
                if(y>=0 && x!=-1) {
                    route[y]=id|a|(x<0?U((-2-x)^b)<<38:0);
                    deg[b]=y+1;
                }
            }
            Q[1]=root;lab[root]=1; int end=2,p=1;
            while(p<end) {
                if(end-p==2) {
                    int common=-1;
                    L paid=0,shared=0;
                    while(end-p==2) {
                        U s=info[p],t=info[p+1];
                        int e=(s>>19)&mask,f=(t>>19)&mask;
                        if(!e || !f)break;
                        int u=Q[p],v=Q[p+1];
                        auto [x,z]=arm(u,v,e);
                        if(!z)break;
                        auto [y,w]=arm(v,u,f);
                        if(!w || ((z^w)&mask))break;
                        int a=x&mask,b=y&mask;
                        if(a==b || lab[a] || lab[b])break;
                        int q=s&mask,r=t&mask;
                        if(common<0)common=lca(q,r);
                        L h=people[u],k=people[v],c=people[z&mask];
                        sum[p]+=h;sum[p+1]+=k;
                        shared+=c;paid+=h+k+c;
                        T[p][0]=q;T[p][3]=q?T[q][3]:p;
                        T[p+1][0]=r;T[p+1][3]=r?T[r][3]:p+1;
                        info[p]=(U(e)<<19)|p;
                        info[p+1]=(U(f)<<19)|(p+1);
                        lab[a]=end;lab[b]=end+1;
                        Q[end]=a;Q[end+1]=b;
                        info[end]=(U(u)<<38)|(x&(extra-1)&~U(mask))|p;
                        info[end+1]=(U(v)<<38)|(y&(extra-1)&~U(mask))|(p+1);
                        end+=2;p+=2;
                    }
                    if(common>0)sum[common]+=shared;
                    total-=paid;
                }
                int first=p,boundary=end;
                for(;p<boundary;++p) {
                    if(p+8<boundary) {
                        int u=Q[p+8], v=Q[p+4];
                        __builtin_prefetch(start+u);
                        __builtin_prefetch(people+u);
                        __builtin_prefetch(route+start[v]);
                    }
                    int u=Q[p];
                    U z=info[p];
                    int a=z&mask,e=(z>>19)&mask,pred=z>>38;
                    // With no other pending frontier, this corridor is
                    // mandatory for every remaining vertex.
                    if(e>0 && first+1==boundary) {
                        // This frontier separates all remaining employees.
                        // Account for its entire inherited chain once, then
                        // treat the other side as a fresh dominator root.
                        if(a)sum[a]+=total;
                        a=0;
                        int origin=u;
                        while((bits[u]>>38)==2) {
                            U k=(bits[u]&(unit-1))^((U(e)<<19)|pred);
                            int v=k&mask;
                            if(lab[v]) break;
                            ans[e]=total;
                            total-=people[u];
                            e=k>>19; pred=u; u=v;
                        }
                        if(u!=origin) lab[u]=lab[pred]=p;
                        ans[e]=total;
                        e=pred=0;
                        Q[p]=u;info[p]=0;
                    }
                    if(first+1==boundary) {
                        if(a)sum[a]+=total;
                        a=0;
                        while(start[u]<start[u+1]) {
                            U q0=0,q1=0;
                            int j=start[u], h=start[u+1];
                            for(;j<h;++j) {
                                U q=route[j];
                                if(lab[q&mask])continue;
                                if(!q0)q0=q;
                                else if(!q1)q1=q;
                                else break;
                            }
                            if(j<h || !q0)break;
                            if(!q1) {
                                int v=q0&mask,e=(q0>>19)&mask,prev=u;
                                total-=people[u];
                                while(1) {
                                    ans[e]=total;
                                    u=v;lab[u]=p;
                                    if(deg[u]>=-1)break;
                                    U q=(bits[u]&(unit-1))^((U(e)<<19)|prev);
                                    v=q&mask;
                                    if(lab[v])break;
                                    total-=people[u];prev=u;e=q>>19;
                                }
                            } else {
                                int w=q0>>38;
                                if(!w || w!=int(q1>>38) || lab[w])break;
                                int x=q0&mask,y=q1&mask;
                                ans[(q0>>19)&mask]=people[x];
                                ans[(q1>>19)&mask]=people[y];
                                total-=people[u]+people[x]+people[y];
                                lab[x]=lab[y]=lab[w]=p;
                                u=w;
                            }
                        }
                        Q[p]=u;pred=0;
                    }
                    if(e) {
                        T[p][0]=a;
                        T[p][3]=a?T[a][3]:p;
                        a=p;
                    }
                    info[p]=(U(e)<<19)|a;
                    L resident=people[u];
                    if(a)sum[a]+=resident;
                    total-=resident;
                    auto visit=[&](U r) {
                        int v=r&mask,k=lab[v];
                        if(!k) {
                            if(int other=r>>38) {
                                int j=lab[other];
                                if(first<=j && j<boundary) {
                                    if(j<p) {
                                        L c=people[v];
                                        if(int p=lca(a,info[j]&mask))sum[p]+=c;
                                        total-=c;
                                    }
                                    return;
                                }
                            }
                            lab[v]=end;Q[end]=v;info[end++]=(U(u)<<38)|(r&(extra-1)&~U(mask))|a;
                        }else if(k>=boundary) {
                            U z=info[k];
                            int c=(z>>19)&mask ? 2 : (z>>38)+1;
                            info[k]=(U(c)<<38)|lca(a,z&mask);
                        }
                    };
                    if(u!=root && (bits[u]>>38)==2) {
                        if(e) {
                            U key=(bits[u]&(unit-1))^((U(e)<<19)|pred);
                            int v=key&mask;
                            if(deg[v]<-1) key|=U((-2-deg[v])^u)<<38;
                            visit(key);
                        }
                    } else {
                        int l=start[u],h=start[u+1];
                        if(!e && pred==h-l) continue;
                        for(int j=l;j<h;++j) visit(route[j]);
                    }
                }
            }
            for(int k=end;k-->1;) if(int e=(info[k]>>19)&mask;e>0) {
                ans[e]=sum[k];
                if(int p=T[k][0])sum[p]+=sum[k];
            }
        }
    }
    for(unsigned i=0;i<1000;++i) {
        unsigned a=(i/100)+'0',b=(i/10%10)+'0',c=(i%10)+'0';
        unsigned len=i<10?1:i<100?2:3;
        three[i]=a|(b<<8)|(c<<16); shortlen[i]=len;
        shortdig[i]=three[i]>>(8*(3-len));
    }
    for(int i=1;i<=m;++i) wr(ans[i]);
    fwrite(out,1,w-out,stdout);
}
