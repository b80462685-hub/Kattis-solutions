#include <bits/stdc++.h>
#if defined(__x86_64__)
#include <emmintrin.h>
#endif
using namespace std;
using U=uint32_t;
using W=uint64_t;
constexpr int N=500,M=2000,H=1024;
constexpr U MOD=2147483647;
string word[N];
int n,len[N],lcp[N],indeg[N],best[N],order[N];
int qmax;
U letter[26],selfLoop[26],at[H],cached[N];
bool pref3[32768],suff3[32768],wSuff[32768];
int seenS[32768];
unsigned char bloom[1<<14];
int lookup[1<<14],bucketN[N+1],bucket[N+1][4],sigWord[N],nb;
uint16_t remain[N][N+1];int asked[N+1];W demand[N+1][4],hashMul;
U X[H],ph[N],sh[N],p[M+1];
W want[N][8];
uint16_t edge[N][N];
alignas(64) unsigned char leftCh[M+1][512];
alignas(64) uint16_t rightCh[M+1][512];
W mixer(W x){x^=x>>30;x*=0xbf58476d1ce4e5b9ull;x^=x>>27;x*=0x94d049bb133111ebull;return x^(x>>31);}
inline U red(W p){U x=(p&MOD)+(p>>31);return x>=MOD?x-MOD:x;}
inline U mul(U a,U b){return red(W(a)*b);}
inline U sub(U a,U b){U z=a+MOD-b;return z>=MOD?z-MOD:z;}
U inv(U x){U a=1;for(U y=MOD-2;y;y>>=1,x=mul(x,x))if(y&1)a=mul(a,x);return a;}
U slot(U h){return (W(h)*hashMul)>>54;}
U mark8(U h){return (h^(h>>13))&255;}
int key3(const char* x){return (x[0]&31)|((x[1]&31)<<5)|((x[2]&31)<<10);}
inline int sig16(const char* x){
    W a,b;memcpy(&a,x,8);memcpy(&b,x+8,8);
    W z=(a^rotl(b,29))*0xd6e8feb86659fd93ull;
    return int((z^(z>>28))>>50);
}
inline W mask64(const unsigned char* p){
    W z=0;
#if defined(__x86_64__) && !defined(FORCE_PORTABLE)
    for(int k=0;k<64;k+=16)z|=W(_mm_movemask_epi8(_mm_load_si128((const __m128i*)(p+k))))<<k;
#else
    for(int k=0;k<64;k+=8){
        W w;memcpy(&w,p+k,8);
#if __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
        w=__builtin_bswap64(w);
#endif
        z|=(((w&0x8080808080808080ull)*0x0002040810204081ull)>>56)<<k;
    }
#endif
    return z;
}
inline W mask64(const uint16_t* p){
    W z=0;
#if defined(__x86_64__) && !defined(FORCE_PORTABLE)
    for(int k=0;k<64;k+=16){
        auto a=_mm_load_si128((const __m128i*)(p+k)),b=_mm_load_si128((const __m128i*)(p+k+8));
        z|=W(_mm_movemask_epi8(_mm_packs_epi16(a,b)))<<k;
    }
#else
    for(int k=0;k<64;k+=4){
        W w;memcpy(&w,p+k,8);
#if __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
        w=__builtin_bswap64(w);
        w=((w&0xff00ff00ff00ff00ull)>>8)|((w&0x00ff00ff00ff00ffull)<<8);
#endif
        z|=(((w&0x8000800080008000ull)*0x0000200040008001ull)>>60)<<k;
    }
#endif
    return z;
}
int par[N],endp[N];
int root(int x){while(x!=par[x])x=par[x]=par[par[x]];return x;}
const char* inf="Shakespeare, who?";
bool quick(){
    for(int i=0;i<n;++i){
        int a=word[i].front()-'a',b=word[i].back()-'a';
        if(a==b){
            if(++selfLoop[a]>=2)return true;
        }else letter[a]|=1u<<b;
    }
    for(int k=0;k<26;++k)for(int j=0;j<26;++j)if(letter[j]>>k&1u)letter[j]|=letter[k];
    for(int k=0;k<26;++k)if(letter[k]>>k&1u)return true;
    return false;
}
bool addEdges(int i,int l,int r,int k){
    int a=l>>6,b=r>>6;
    W first=-1ull<<(l&63),last=-1ull>>(63-(r&63));
    W* v=want[i];
    W check=0;
    if(a==b)check=v[a]&first&last;
    else{
        check=(v[a]&first)|(v[b]&last);
        for(int u=a+1;u<b&&!check;++u)check=v[u];
    }
    if(!check){cached[i]=1u+(l<<9)+r;return false;}
    if(memcmp(word[i].data()+len[i]-k,word[l].data(),k)!=0)return false;
    cached[i]=1u+(l<<9)+r;
    for(int u=a;u<=b;++u){
        W m=v[u]&(u==a?first:-1ull)&(u==b?last:-1ull);
        v[u]^=m;
        while(m){
            int j=64*u+__builtin_ctzll(m);
            if(edge[j][i])return true;
            edge[i][j]=k;++indeg[j];
            if(sigWord[j])--remain[i][sigWord[j]];
            m&=m-1;
        }
    }
    return false;
}
bool finish(){
    W seed=chrono::steady_clock::now().time_since_epoch().count();
    hashMul=mixer(seed+0x9e3779b97f4a7c15ull)|1;
#ifdef FORCE_COLLISIONS
    U b=1,iv=1;
#else
    U b=256+mixer(seed)%(MOD-512),iv=inv(b);
#endif
    p[0]=1;for(int k=1;k<=qmax;++k)p[k]=mul(p[k-1],b);
    int minLen=qmax;
    for(int j=0;j<n;++j){
        int l=word[j].size();minLen=min(minLen,l);
        if(l<3)continue;
        const char* x=word[j].data();
        int a=key3(x),c=key3(x+l-3);
        pref3[a]=suff3[c]=true;
        if(l>=16){
            int ap=sig16(x),bp=sig16(x+l-16);
            int id=lookup[ap];
            if(!id)id=lookup[ap]=++nb;
            sigWord[j]=id;
            if(bucketN[id]<4)bucket[id][bucketN[id]]=j;
            ++bucketN[id];
            bloom[ap]|=1;bloom[bp]|=2;
            if(seenS[c]&&seenS[c]!=bp+1)wSuff[c]=true;
            seenS[c]=bp+1;
        }
    }
    for(int j=0;j<n;++j){
        auto&s=word[j];len[j]=s.size();
        U h=0,e=0,f=0;
        for(int k=1;k<=len[j];++k){
            const char *q=s.data();
            U a=q[k-1]&31,first=q[len[j]-k]&31;
            h=red(W(h)*b+a);
            e=(e>>5)|(a<<10);f=((f<<5)&32767)|first;
            bool P=true,S=true;int bid=0;
            if(k>=3){
                P=suff3[e];S=pref3[f];
                if(k>=16){
                    if(P&&wSuff[e])P=bloom[sig16(q+k-16)]&2;
                    if(S){bid=lookup[sig16(q+len[j]-k)];S=bid!=0;}
                }
            }
            if(k>=16&&bucketN[sigWord[j]]<=4)P=false;
            leftCh[k][j]=a|(P?128:0);rightCh[k][j]=first|(bid<<5)|(S?32768:0);
        }
        ph[j]=sh[j]=h;
        if(j){
            const auto&t=word[j-1];int k=0,z=min(len[j],len[j-1]);
            while(k<z&&s[k]==t[k])++k;
            lcp[j]=k;
        }
        for(int i=0;i<n;++i)if(i!=j)want[j][i>>6]|=1ull<<(i&63);
        for(int i=1;i<=nb;++i)remain[j][i]=bucketN[i]-(sigWord[j]==i);
    }
    int ord[N],next=1,blocks=(n+63)>>6;
    iota(ord,ord+n,0);
    sort(ord+1,ord+n,[](int a,int b){return lcp[a]>lcp[b];});
    iota(par,par+n,0);iota(endp,endp+n,0);
    for(int k=qmax;k>0;--k){
        while(next<n&&lcp[ord[next]]>=k){
            int i=ord[next++],a=root(i-1),b=root(i);
            par[b]=a;endp[a]=endp[b];
        }
        U mark=U(k)<<18;
        int needed[N],cnt=0;
        for(int w=0;w<blocks;++w)for(W d=mask64(rightCh[k]+64*w);d;d&=d-1){
            int i=64*w+__builtin_ctzll(d),t=(rightCh[k][i]>>5)&1023;
            if(k>=16){
                if(!remain[i][t])continue;
                if(bucketN[t]<=4){
                    U h=sh[i];
                    for(int j=0;j<bucketN[t];++j){
                        int e=bucket[t][j];
                        if(len[e]<k||ph[e]!=h)continue;
                        int a=root(e),b=endp[a];
                        if(cached[i]!=U((a<<9)+b+1)&&addEdges(i,a,b,k))return true;
                    }
                    continue;
                }
                if(asked[t]!=k){
                    asked[t]=k;
                    demand[t][0]=demand[t][1]=demand[t][2]=demand[t][3]=0;
                }
                U bit=mark8(sh[i]);demand[t][bit>>6]|=1ull<<(bit&63);
            }
            needed[cnt++]=i;
        }
        if(cnt){
            int nextWord=0;
            for(int w=0;w<blocks;++w){
                if(nextWord>=64*w+64)continue;
                W d=mask64(leftCh[k]+64*w);
                if(nextWord>64*w)d&=-1ull<<(nextWord-64*w);
                while(d){
                    int i=64*w+__builtin_ctzll(d),j=endp[i];
                    U h=ph[i],bit=mark8(h);int a=sigWord[i];
                    if(k<16||(asked[a]==k&&(demand[a][bit>>6]>>(bit&63)&1))){
                        U t=slot(h);
                        while(at[t]>>18==U(k))t=(t+1)&(H-1);
                        at[t]=mark|(i<<9)|j;X[t]=h;
                    }
                    nextWord=j+1;
                    if(nextWord>=64*w+64)break;
                    d&=-1ull<<(nextWord-64*w);
                }
            }
            U negative=MOD;
            for(int u=0;u<cnt;++u){
                int i=needed[u];U h=sh[i];
                if(h==negative)continue;
                U t=slot(h);bool got=false;
                while(at[t]>>18==U(k)){
                    U z=at[t];
                    if(X[t]==h){
                        got=true;
                        if(cached[i]!=(z&((1u<<18)-1))+1&&addEdges(i,(z>>9)&511,z&511,k))return true;
                    }
                    t=(t+1)&(H-1);
                }
                if(!got)negative=h;
            }
        }
        if(k<=minLen)for(int i=0;i<n;++i){
            ph[i]=mul(sub(ph[i],leftCh[k][i]&31),iv);
            sh[i]=sub(sh[i],mul(p[k-1],rightCh[k][i]&31));
        }else for(int i=0;i<n;++i)if(len[i]>=k){
            ph[i]=mul(sub(ph[i],leftCh[k][i]&31),iv);
            sh[i]=sub(sh[i],mul(p[k-1],rightCh[k][i]&31));
        }
    }
    return false;
}
int main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    if(!(cin>>n))return 0;
    for(int i=0;i<n;++i){cin>>word[i];qmax=max(qmax,int(word[i].size()));}
    if(n==1){puts("0");return 0;}
    if(quick()){puts(inf);return 0;}
    sort(word,word+n);
    if(finish()){puts(inf);return 0;}
    int n0=0,m=0;
    for(int i=0;i<n;++i)if(!indeg[i])order[n0++]=i;
    for(int k=0;k<n0;++k){
        int i=order[k];m=max(m,best[i]);
        for(int j=0;j<n;++j)if(edge[i][j]){
            best[j]=max(best[j],best[i]+edge[i][j]);
            if(!--indeg[j])order[n0++]=j;
        }
    }
    if(n0!=n)puts(inf);else printf("%d\n",m);
}
