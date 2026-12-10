#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
const int C=1<<18;
static vector<array<int,3>> nodes{{0,0,26}};
static vector<int> table(1<<14);
static vector<array<U,2>> facts{{0,0}};
static U ck[C];
static int cv[C],vars[26];
static char ib[3000000],out[160000];
static char *tok[20005];
static int nt,it,op;

static inline U mix(U x){
    x=(x^(x>>29))*0xbf58476d1ce4e5b9ULL;
    return x^(x>>28);
}
static inline unsigned hashN(int l,int h,int v,unsigned mask){
    return mix((U(l)<<32)|h|((U)v<<26))&mask;
}
static inline void grow(){
    vector<int> b(table.size()*2);
    unsigned mask=b.size()-1;
    for(unsigned i=1;i<nodes.size();++i){
        auto [l,r,v]=nodes[i];unsigned h=hashN(l,r,v,mask);
        while(b[h])h=(h+1)&mask;
        b[h]=i;
    }
    table.swap(b);
}
static inline int mk(int l,int h,int v){
    if(l==h)return l;
    int inv=l&1;l^=inv;h^=inv;
    unsigned mask=table.size()-1,p=hashN(l,h,v,mask);
    while(table[p]){
        auto &n=nodes[table[p]];
        if(n[0]==l && n[1]==h && n[2]==v)return (table[p]<<1)|inv;
        p=(p+1)&mask;
    }
    int i=nodes.size();
    table[p]=i;nodes.push_back({l,h,v});facts.push_back({~0ULL,~0ULL});
    if(nodes.size()*2>table.size())grow();
    return (i<<1)|inv;
}
static int both(int a,int b){
    if(a==b)return a;
    if(!a||!b||(a^b)==1)return 0;
    if(a==1)return b;
    if(b==1)return a;
    if(a>b)swap(a,b);
    U key=(U(a)<<32)|b;
    unsigned p=mix(key)&(C-1);
    if(ck[p]==key)return cv[p];
    auto [al,ar,av]=nodes[a>>1];
    auto [bl,br,bv]=nodes[b>>1];
    if(av<bv)bl=br=b;
    else{bl^=b&1;br^=b&1;}
    if(bv<av)al=ar=a;
    else{al^=a&1;ar^=a&1;}
    int l=both(al,bl),h=both(ar,br);
    int c=mk(l,h,min(av,bv));
    ck[p]=key;cv[p]=c;
    return c;
}
static U needs(int a){
    U &p=facts[a>>1][a&1];
    if(p!=~0ULL)return p;
    auto [l,r,v]=nodes[a>>1];
    l^=a&1;r^=a&1;
    if(!l)return p=needs(r)|(1ULL<<v);
    if(!r)return p=needs(l)|(1ULL<<(v+26));
    return p=needs(l)&needs(r);
}
static int expr(char *&p);
static inline int atom(char *&p){
    int s=0;
    while(*p=='~')++p,s^=1;
    if(*p=='('){
        ++p;int a=expr(p);++p;return a^s;
    }
    return vars[*p++-'A']^s;
}
static int sub(char *&p){
    int v=atom(p);
    while(*p=='&'){++p;v=both(v,atom(p));}
    return v;
}
static int expr(char *&p){
    int v=sub(p);
    while(*p=='|'){++p;v=both(v^1,sub(p)^1)^1;}
    return v;
}

static constexpr U NO=~0ULL;
static constexpr unsigned VMASK=(1U<<26)-1;
static U pats[6][26],ext[26];
static pair<unsigned,unsigned> signs(const char *p,const char *q){
    unsigned a=0,b=0;
    U st=1;bool neg=false,outer=false;
    for(;p<q;++p){
        char c=*p;
        if(c=='~'){neg=!neg;continue;}
        if(c=='('){st=(st<<1)|outer;outer^=neg;}
        else if(c==')'){outer=st&1;st>>=1;}
        else if(c>='A' && c<='Z'){
            if(neg^outer)b|=1U<<(c-'A');else a|=1U<<(c-'A');
        }
        neg=false;
    }
    return {a,b};
}
static U valexpr(const char *&p,const U *a);
static inline U valatom(const char *&p,const U *a){
    U z=0;
    while(*p=='~')++p,z^=~0ULL;
    if(*p=='('){++p;U v=valexpr(p,a);++p;return v^z;}
    return a[*p++-'A']^z;
}
static inline U valand(const char *&p,const U *a){
    U v=valatom(p,a);
    while(*p=='&'){++p;v&=valatom(p,a);}
    return v;
}
static U valexpr(const char *&p,const U *a){
    U v=valand(p,a);
    while(*p=='|'){++p;v|=valand(p,a);}
    return v;
}
static inline U combine(U a,U b,bool conj){
    if(conj)return (a==NO||b==NO)?NO:a|b;
    if(a==NO)return b;
    if(b==NO)return a;
    return a&b;
}
static unsigned maskOf(const char *p,const char *q){
    unsigned r=0;
    for(;p<q;++p)if(*p>='A' && *p<='Z')r|=1U<<(*p-'A');
    return r;
}
static inline int signlit(const char *&p){
    int s=0;
    while(*p=='~')++p,s^=1;
    if(*p<'A'||*p>'Z')return -1;
    return 2*(*p++-'A')+s;
}
static inline U violated(int v){
    return 1ULL<<((v>>1)+((v&1)?0:26));
}
static bool twocnf(const char *p,U &yes,U &no,U known){
    U reach[52]={},verts=0;
    no=NO;yes=known;bool impossible=false;
    while(true){
        bool par=(*p=='(');
        if(par)++p;
        int a=signlit(p),b=a;
        if(a<0)return false;
        if(*p=='|'){
            if(!par)return false;
            ++p;b=signlit(p);
            if(b<0)return false;
        }
        if(par && *p++!=')')return false;
        if((a^b)!=1 && !(known&(violated(a^1)|violated(b^1)))){
            no=combine(no,known|violated(a)|violated(b),false);
            bool x=bool(known&violated(a)),y=bool(known&violated(b));
            if(x&&y)impossible=true;
            else{
                if(x)a=b;
                if(y)b=a;
                reach[a^1]|=1ULL<<b;reach[b^1]|=1ULL<<a;
                verts|=3ULL<<(a&~1);verts|=3ULL<<(b&~1);
            }
        }
        if(!*p)break;
        if(*p++!='&')return false;
    }
    if(impossible){yes=NO;return true;}
    for(U v=verts;v;v&=v-1){
        int j=__builtin_ctzll(v);U z=reach[j],bit=1ULL<<j;
        if(z)for(U w=verts;w;w&=w-1){
            int k=__builtin_ctzll(w);
            if(reach[k]&bit)reach[k]|=z;
        }
    }
    for(int i=0;i<26;++i){
        bool a=reach[2*i]>>(2*i+1)&1,b=reach[2*i+1]>>(2*i)&1;
        if(a&&b){yes=NO;return true;}
        if(a)yes|=1ULL<<(26+i);
        if(b)yes|=1ULL<<i;
    }
    return true;
}
static pair<U,U> standalone(char *p,char *q,int c,U known){
    char *h=p;
    while(*h=='~')++h;
    if(*h=='(' && q[-1]==')'){
        int d=1;char *r=h+1;
        while(r<q && d){d+=(*r=='(')-(*r==')');++r;}
        if(r==q){
            q[-1]=0;
            auto ans=standalone(h+1,q-1,c,known);
            q[-1]=')';
            if((h-p)&1)swap(ans.first,ans.second);
            return ans;
        }
    }
    auto [a,b]=signs(p,q);
    unsigned kt=known&VMASK,kf=(known>>26)&VMASK,ku=kt|kf,unk=VMASK^ku;
    a&=unk;b&=unk;unsigned full=a|b;
    if(!(a&b)){
        U z[26];
        for(int i=0;i<26;++i){
            if(ku>>i&1)z[i]=(kt>>i&1)?~0ULL:0;
            else z[i]=ext[i]^((b>>i&1)?~0ULL:0);
        }
        const char *op=p;
        U w=valexpr(op,z);
        unsigned ft=(~w)&VMASK,ff=(w>>27)&VMASK;
        U yes=(w>>26&1)?(known|(a&ft)|(U(b&ft)<<26)):NO;
        U no=(w>>53&1)?NO:(known|(b&ff)|(U(a&ff)<<26));
        return {yes,no};
    }
    U yes,no;
    if(twocnf(p,yes,no,known))return {yes,no};
    char *split[128];int ns=0,d=0;
    bool useOr=false;
    for(char *w=p;w<q;++w){
        if(*w=='(')++d;else if(*w==')')--d;
        if(!d && *w=='|')useOr=true;
    }
    char op=useOr?'|':'&';
    for(char *w=p;w<q;++w){
        if(*w=='(')++d;else if(*w==')')--d;
        if(!d && *w==op)split[ns++]=w;
    }
    if(ns){
        split[ns]=q;
        int parent[128],len[128]={},group[128],num=0;
        unsigned support[128]={};
        char *lo=p;
        for(int i=0;i<=ns;++i){
            unsigned w=maskOf(lo,split[i])&unk;lo=split[i]+1;parent[i]=i;
            for(int j=0;j<i;++j)if(parent[j]==j && (w&support[j]))parent[j]=i,w|=support[j];
            support[i]=w;
        }
        for(int i=0;i<=ns;++i){
            int j=i;
            while(j!=parent[j])j=parent[j];
            group[i]=j;++len[j];
            if(i==j)++num;
        }
        if(num>1){
            U y=useOr?NO:known,n=useOr?known:NO;
            for(int i=0;i<=ns;++i)if(len[i]){
                pair<U,U> z;
                if(len[i]==1){
                    char k=*split[i];*split[i]=0;
                    z=standalone(i?split[i-1]+1:p,split[i],c,known);
                    *split[i]=k;
                }else{
                    char data[130],*head=data;
                    for(int j=0;j<=ns;++j)if(group[j]==i){
                        char *at=j?split[j-1]+1:p;
                        size_t m=split[j]-at;
                        if(head!=data)*head++=op;
                        memcpy(head,at,m);head+=m;
                    }
                    *head=0;z=standalone(data,head,c,known);
                }
                y=combine(y,z.first,!useOr);n=combine(n,z.second,useOr);
            }
            return {y,n};
        }
    }
    if(__builtin_popcount(full)>=7){
        unsigned y=full,n=full;
        for(int j=0;j<6 && (y||n);++j){
            const char *op=p;U u;
            if(!ku)u=valexpr(op,pats[j]);
            else{
                U pat[26];
                for(int i=0;i<26;++i)pat[i]=(ku>>i&1)?((kt>>i&1)?~0ULL:0):pats[j][i];
                u=valexpr(op,pat);
            }
            unsigned g=y|n;
            while(g){
                int i=__builtin_ctz(g);g&=g-1;
                U z=pats[j][i];unsigned m=1U<<i;
                if((u&z) && (u&~z))y&=~m;
                if((~u&z) && (~u&~z))n&=~m;
            }
        }
        if(!y && !n)return {known,known};
    }
    int k=expr(p);
    int l=both(c,k),h2=both(c,k^1);
    return {l?needs(l):NO,h2?needs(h2):NO};
}
static inline void output(U z){
    out[op++]='>';
    if(z==NO)memcpy(out+op,"unreachable",11),op+=11;
    else for(int i=0;i<26;++i){
        if(z>>i&1)out[op++]='A'+i;
        if(z>>(i+26)&1)out[op++]='a'+i;
    }
    out[op++]='\n';
}
static inline void checkpoint(int a){output(a?needs(a):NO);}
static bool cube(int x){
    if(!x)return false;
    while(x>1){
        auto n=nodes[x>>1];
        int a=n[0]^(x&1),b=n[1]^(x&1);
        if(a&&b)return false;
        x=a|b;
    }
    return true;
}
static void limitedSupport(int x,unsigned &u){
    if(x<2 || __builtin_popcount(u)>2)return;
    const auto &v=nodes[x>>1];
    u|=1U<<v[2];
    limitedSupport(v[0],u);limitedSupport(v[1],u);
}
static int contexts(int c,int *ctx){
    if(cube(c)){ctx[0]=c;return 1;}
    if(c==0)return 0;
    unsigned vs=0;limitedSupport(c,vs);
    if(__builtin_popcount(vs)!=2)return 0;
    int a=__builtin_ctz(vs),b=31-__builtin_clz(vs),n=0;
    for(int j=0;j<4;++j){
        int x=c;
        while(x>=2){
            const auto &t=nodes[x>>1];
            x=t[t[2]==a?(j&1):(j>>1)]^(x&1);
        }
        if(x)ctx[n++]=both(vars[a]^((j&1)^1),vars[b]^((j>>1)^1));
    }
    return n;
}
static void block(int c){
    while(it<nt){
        char t=tok[it][0];
        if(t=='e'||t=='f')return;
        if(t=='c'){++it;checkpoint(c);continue;}
        char *p=tok[it+1];it+=3;
        int ctx[4],sc=tok[it][0]=='c'?contexts(c,ctx):0;
        if(sc){
            int a=it,b;
            while(tok[a][0]=='c')++a;
            b=a;
            if(tok[b][0]=='e'){
                ++b;
                while(tok[b][0]=='c')++b;
            }
            if(tok[b][0]=='f'){
                U y=NO,n=NO;
                char *e=p+strlen(p);
                for(int j=0;j<sc;++j){
                    auto [s,t]=standalone(p,e,ctx[j],needs(ctx[j]));
                    y=combine(y,s,false);n=combine(n,t,false);
                }
                while(it<a){output(y);++it;}
                if(a<b) for(it=a+1;it<b;++it)output(n);
                it=b+1;continue;
            }
        }
        int v=c?expr(p):0;
        block(both(c,v));
        if(tok[it][0]=='e'){
            ++it;block(both(c,v^1));
        }
        ++it;
    }
}
int main(){
    static char raw[1<<16];
    int p=0;
    bool active=false;
    for(int n;(n=fread(raw,1,sizeof(raw),stdin));){
        for(int i=0;i<n;++i){
            char c=raw[i];
            if((unsigned char)c>32){
                if(!active){active=true;tok[nt++]=ib+p;}
                ib[p++]=c;
            }else if(active){active=false;ib[p++]=0;}
        }
    }
    U rng=0x27bb2ee687b0b0fd;
    for(int i=0;i<26;++i){
        vars[i]=mk(0,1,i);
        ext[i]=(((1ULL<<27)-1)^(1ULL<<i))|(1ULL<<(i+27));
        for(int j=0;j<6;++j){rng+=0x9e3779b97f4a7c15ULL;pats[j][i]=mix(rng);}
    }
    block(1);
    fwrite(out,1,op,stdout);
}
