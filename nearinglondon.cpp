#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
using U=uint32_t;
using L=uint64_t;
constexpr U mod=1000000007;
constexpr int N=100005;
char buf[1<<16],out[N*11]; int pbuf,lbuf,op;
char gc(){
    if(pbuf==lbuf){lbuf=fread(buf,1,sizeof buf,stdin);pbuf=0;if(!lbuf)return 0;}
    return buf[pbuf++];
}
U rd(){char c; do c=gc();while(c<'0');U x=0;do{x=x*10+c-'0'; c=gc();}while(c>='0');return x;}
void wr(U x){char s[10];int k=0;do{s[k++]=char('0'+x%10);x/=10;}while(x);while(k)out[op++]=s[--k];out[op++]='\n';}
inline U mul(U a,U b){return L(a)*b%mod;}
U pw(U x,U e){U z=1;for(;e;e>>=1,x=mul(x,x))if(e&1)z=mul(z,x);return z;}
U a[N],pr[3520],prsq[3520],ql[N],qr[N],qh[N],qn[N],ans[N],bit[N];
alignas(64) U inv32[3520],lim[3520],limU[3520];
U h[N],stk[N],se[N],et[N*18],en[N*18],ev[N*18],vf[N*18]; int ec;
int shortQ;
L obase[N*9], oaux[N*9],*occ=obase; U maxp,used;
unsigned char vexp[N+16],vpre[N],vsuf[N],sp[14][N/16+2],shortMax[4][N+16];
// Answer one frequent prime directly: static exponent RMQ.
void hear(U start,U end,U n,U q,U p){
    U fp[30];
    fp[0]=1;
    U mx=0;
    memset(vexp,0,n+1);
    for(U t=start;t<end;++t){
        U i=(occ[t]>>5)&131071,e=occ[t]&31;
        for(;mx<e;++mx)fp[mx+1]=fp[mx]*p;
        vexp[i]=e;
        a[i]/=fp[e];
    }
    if(mx==1){
        for(U i=1,j=0;i<=n;++i){if(vexp[i])j=i;stk[i]=j;}
        for(U j=1;j<=q;++j)if(stk[qr[j]]>=ql[j])ans[j]=mul(ans[j],p);
        return;
    }
    U bcount=(n+16)>>4;
    for(U i=1;i<=n;++i)vpre[i]=(i&15)?max(vpre[i-1],vexp[i]):vexp[i];
    for(U i=n;i;--i)vsuf[i]=((i&15)!=15)?max(vsuf[i+1],vexp[i]):vexp[i];
    for(U i=0;i<bcount;++i)sp[0][i]=vpre[min(n,16*i+15)];
    for(U t=1;(1u<<t)<=bcount;++t){
        for(U i=0;i+(1u<<t)<=bcount;++i)sp[t][i]=max(sp[t-1][i],sp[t-1][i+(1u<<(t-1))]);
    }
    bool prep=shortQ > int(q/6);
    if(prep){
        memcpy(shortMax[0],vexp,n+1);
        for(int t=1;t<=3;++t){
            int d=1<<(t-1);
            for(U k=1;k<=n;++k)shortMax[t][k]=max(shortMax[t-1][k],shortMax[t-1][k+d]);
        }
    }
    for(U j=1;j<=q;++j){
        U i=ql[j],k=qr[j],bi=i>>4,bk=k>>4;U mx=0;
        if(bi==bk){
            if(prep){
                U s=31-__builtin_clz(k-i+1);
                if(s==4)mx=vpre[k];
                else mx=max(shortMax[s][i],shortMax[s][k-(1u<<s)+1]);
            }else for(;i<=k;++i)mx=max(mx,U(vexp[i]));
        }
        else{
            mx=max(vsuf[i],vpre[k]);
            if(bk>bi+1){
                U s=31-__builtin_clz(bk-bi-1);
                mx=max(mx,U(max(sp[s][bi+1],sp[s][bk-(1u<<s)])));
            }
        }
        ans[j]=mul(ans[j],fp[mx]);
    }
}
__attribute__((always_inline)) inline void add(U p,U i,U e){maxp=max(maxp,p);occ[used++]=(L(p)<<22)|(L(i)<<5)|e;}
// For each x and a residue, list offsets k with (a+k)^2-x square modulo P.
template<int P> constexpr auto masks(){
    array<array<L,P>,P> ans{};
    bool sq[P]{};
    for(int a=0;a<P;++a)sq[a*a%P]=true;
    for(int x=0;x<P;++x)for(int a=0;a<P;++a){
        L z=0;
        for(int k=0;k<64;++k){
            int d=(a+k)*(a+k)%P+P-x;
            if(d>=P)d-=P;
            z|=L(sq[d])<<k;
        }
        ans[x][a]=z;
    }
    return ans;
}
constexpr auto mask63=masks<63>();
constexpr auto maskp64=masks<64>();
constexpr auto mask65=masks<65>();
// Called after testing the first 64 odd primes: any factor found here is prime.
bool fermat(U x,U i){
    U a=(U)sqrt((double)x);
    if(a*a<x)++a;
    const auto &m63=mask63[x%63];const auto &m65=mask65[x%65];
    L m64=maskp64[x&63][a&63];
    U a63=a%63,a65=a%65;
    for(int t=0;t<4;++t){
        L mask=m64 & m63[a63] & m65[a65];
        while(mask){
            U b=a+__builtin_ctzll(mask);
            U z=b*b-x,c=(U)sqrt((double)z);
            if(c*c==z){
                if(c){add(b-c,i,1);add(b+c,i,1);}
                else add(b,i,2);
                return true;
            }
            mask&=mask-1;
        }
        ++a63;if(a63==63)a63=0;
        if(!a65)a65=65;
        --a65;
        a+=64;
    }
    return false;
}
// A common upper cutoff and vector minima reject whole late trial blocks.
// Recover candidates only on hits, then recheck the prime-specific cutoff.
template<int Blocks> __attribute__((target("avx2"),always_inline)) inline void try2(U& x,U i,int j){
    auto v=_mm256_set1_epi32(x^0x80000000u);
    #define T(k) _mm256_mullo_epi32(v,_mm256_load_si256((__m256i*)(inv32+j+k)))
    auto a=T(0),b=T(8),c=T(16),d=T(24);
    auto e=_mm256_setzero_si256(),f=e,g=e,h=e;
    if constexpr(Blocks==2){e=T(32);f=T(40);g=T(48);h=T(56);}
    #undef T
    auto p=_mm256_min_epi32(_mm256_min_epi32(a,b),_mm256_min_epi32(c,d));
    auto q=_mm256_min_epi32(_mm256_min_epi32(e,f),_mm256_min_epi32(g,h));
    if constexpr(Blocks==2) p=_mm256_min_epi32(p,q);
    auto cap=_mm256_set1_epi32(lim[j]);
    if(!_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(cap,p))))return;
    #define M(z) U(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(cap,z))))
    U m=M(a)|(M(b)<<8)|(M(c)<<16)|(M(d)<<24),o=M(e)|(M(f)<<8)|(M(g)<<16)|(M(h)<<24);
    #undef M
    for(int k=0;k<Blocks;++k,m=o,j+=32){
        while(m){
            int t=j+__builtin_ctz(m);
            if(prsq[t]>x)return;
            U d=pr[t],e=0,inv=inv32[t],w;
            w=x*inv;
            if(w<limU[t]){
                do{x=w;++e;w=x*inv;}while(w<limU[t]);
                add(d,i,e);
            }
            m&=m-1;
        }
    }
}
template<int Groups> __attribute__((target("avx2"),always_inline)) inline void small(U& x,U i,int j){
    auto v=_mm256_set1_epi32(x^0x80000000u);
    U m=0;
    for(int k=0;k<Groups;++k){
        auto r=_mm256_mullo_epi32(v,_mm256_load_si256((__m256i*)(inv32+j+8*k)));
        auto t=_mm256_cmpgt_epi32(_mm256_load_si256((__m256i*)(lim+j+8*k)),r);
        m|=U(_mm256_movemask_ps(_mm256_castsi256_ps(t)))<<(8*k);
    }
    while(m){
        int t=j+__builtin_ctz(m);
        if(prsq[t]>x)break;
        U d=pr[t],e=0,inv=inv32[t],w;
        do{x*=inv;++e;w=x*inv;}while(w<limU[t]);
        add(d,i,e);m&=m-1;
    }
}
// Exact direct-mapped memo of high residuals. After the first 64 odd primes,
// each factor is at least 317; hence at most 3 occurrences (317^4 > 1e9).
// Store the start/count of an immutable segment of the input occurrence buffer.
U cacheKey[1<<17],cachePacked[1<<17];
__attribute__((target("avx2"))) void fac(U x,U i,int np){
    if(!(x&1)){
        int e=__builtin_ctz(x); add(2,i,e); x>>=e;
    }
    if(x>=9)small<1>(x,i,0);
    if(prsq[8]<=x)small<1>(x,i,8);
    if(prsq[16]<=x)small<4>(x,i,16);
    if(prsq[48]<=x)small<2>(x,i,48);
    U k=0,m=used,key=x;
    if(x>64000000){
        k=((x^(x>>16))*0x9e3779b9U)>>15;
        if(cacheKey[k]==x){
            U z=cachePacked[k];
            for(U c=z&3,t=z>>2;c;--c,++t)add(occ[t]>>22,i,occ[t]&31);
            return;
        }
    }
    if(!(x>64000000 && fermat(x,i))){
        for(int j=64;j<np && prsq[j]<=x;j+=64)try2<2>(x,i,j);
        if(x>1)add(x,i,1);
    }
    
    if(key>64000000)cacheKey[k]=key,cachePacked[k]=(m<<2)|(used-m);
}
// The inverse product is the quotient exactly when below the prime's cap.
template<int Blocks> __attribute__((target("avx512f"),always_inline)) inline void tryblock(U& x,U i,int j){
    auto v=_mm512_set1_epi32(x);
    __mmask16 m0,m1,m2,m3,m4=0,m5=0,m6=0,m7=0;
    #define P(k) _mm512_mullo_epi32(v,_mm512_load_si512(inv32+j+k))
    #define M(k) _mm512_cmp_epu32_mask(P(k),_mm512_load_si512(limU+j+k),_MM_CMPINT_LT)
    if constexpr(Blocks==1){
        m0=M(0);m1=M(16);m2=M(32);m3=M(48);
        if(_kortestz_mask16_u8(m0|m1,m2|m3))return;
    }else{
        auto a=P(0),b=P(16),c=P(32),d=P(48),e=P(64),f=P(80),g=P(96),h=P(112);
        auto p=_mm512_min_epu32(_mm512_min_epu32(a,b),_mm512_min_epu32(c,d));
        auto q=_mm512_min_epu32(_mm512_min_epu32(e,f),_mm512_min_epu32(g,h));
        auto nm=_mm512_min_epu32(p,q),cap=_mm512_set1_epi32(limU[j]);
        if(!_mm512_cmp_epu32_mask(nm,cap,_MM_CMPINT_LT))return;
        #define CMP(x) _mm512_cmp_epu32_mask(x,cap,_MM_CMPINT_LT)
        m0=CMP(a);m1=CMP(b);m2=CMP(c);m3=CMP(d);m4=CMP(e);m5=CMP(f);m6=CMP(g);m7=CMP(h);
        #undef CMP
    }
    #undef M
    #undef P
    L p=L(m0)|(L(m1)<<16)|(L(m2)<<32)|(L(m3)<<48),q=L(m4)|(L(m5)<<16)|(L(m6)<<32)|(L(m7)<<48);
    for(int k=0;k<Blocks;++k,p=q,j+=64){
        while(p){
            int t=j+__builtin_ctzll(p);
            if(prsq[t]>x)return;
            U d=pr[t],e=0,inv=inv32[t],w;
            w=x*inv;
            if(w<limU[t]){
                do{x=w;++e;w=x*inv;}while(w<limU[t]);
                add(d,i,e);
            }
            p&=p-1;
        }
    }
}
__attribute__((target("avx512f"))) void fac512(U x,U i,int np){
    if(!(x&1)){
        int e=__builtin_ctz(x); add(2,i,e); x>>=e;
    }
    if(x>=9)tryblock<1>(x,i,0);
    U k=0,m=used,key=x;
    if(x>64000000){
        k=((x^(x>>16))*0x9e3779b9U)>>15;
        if(cacheKey[k]==x){
            U z=cachePacked[k];
            for(U c=z&3,t=z>>2;c;--c,++t)add(occ[t]>>22,i,occ[t]&31);
            return;
        }
    }
    if(!(x>64000000 && fermat(x,i))){
        for(int j=64;j<np && prsq[j]<=x;j+=128)tryblock<2>(x,i,j);
        if(x>1)add(x,i,1);
    }
    if(key>64000000)cacheKey[k]=key,cachePacked[k]=(m<<2)|(used-m);
}
void simple_fac(U x,U i,int np){
    if(!(x&1)){
        int e=__builtin_ctz(x); add(2,i,e); x>>=e;
    }
    for(int j=0;prsq[j]<=x;j++)if(x*inv32[j]<(lim[j]^0x80000000u)){
        U d=pr[j],e=0;
        do{x/=d;++e;}while(x%d==0);
        add(d,i,e);
    }
    if(x>1)add(x,i,1);
}
void radix(){
    L* tmp=oaux;
    U cnt[3][1024]={};
    int it=maxp<1024 ? 1 : maxp<(1u<<20) ? 2 : 3;
    for(U t=0;t<used;++t){
        L z=occ[t]>>22;
        ++cnt[0][z&1023];
        if(it>=2)++cnt[1][(z>>10)&1023];
        if(it>=3)++cnt[2][z>>20];
    }
    for(int k=0;k<it;++k){
        U* ct=cnt[k];
        U a=0;
        for(int j=0;j<1024;++j){U w=ct[j];ct[j]=a;a+=w;}
        int sh=22+10*k;
        for(U t=0;t<used;++t){L z=occ[t];tmp[ct[(z>>sh)&1023]++]=z;}
        swap(occ,tmp);
    }
}
int main(){
    U n=rd(),q=rd();
    static bool comp[31624]; int np=0;
    for(U p=3;p<=31623;p+=2)if(!comp[p]){
        if(p*p<=31623)for(U d=p*p;d<=31623;d+=2*p)comp[d]=1;
        U r=p; for(int j=0;j<5;j++)r*=2-p*r;
        pr[np]=p;prsq[np]=p*p;inv32[np]=r;limU[np]=UINT_MAX/p+1;lim[np]=limU[np]^0x80000000u;++np;
    }
    for(int j=np;j<3520;j++){pr[j]=50000;prsq[j]=2500000000U;inv32[j]=0;lim[j]=0x80000000u;}
#if defined(SCALAR_TEST)
    auto factor=simple_fac;
#elif defined(AVX2_TEST)
    auto factor=__builtin_cpu_supports("avx2") ? fac : simple_fac;
#else
    auto factor=__builtin_cpu_supports("avx512f") ? fac512 : __builtin_cpu_supports("avx2") ? fac : simple_fac;
#endif
    for(U i=1;i<=n;i++){a[i]=rd();factor(a[i],i,np);}
    for(U j=1;j<=q;j++){ql[j]=rd();U r=rd();qr[j]=r;shortQ+=(r>>4)==(ql[j]>>4);qn[j]=qh[r];qh[r]=j;ans[j]=1;}
    if(used)radix();
    for(U t=0,z;t<used;t=z){
        U p=occ[t]>>22;
        z=t+1;while(z<used && occ[z]>>22==p)++z;
        if(t+1==z)continue;
        if(z-t>q/7 && z-t>n/12){hear(t,z,n,q,p);continue;}
        U ip=pw(p,mod-2),powers[30]={1,ip},forward[30]={1,p};
        int mx=1,top=0;
        for(U j=t;j<z;j++){
            U i=(occ[j]>>5)&131071,e=occ[j]&31,covered=0;
            while(top && covered<e){
                U q=se[top], take=min(e,q)-covered, old=stk[top];
                while(mx<(int)take){powers[mx+1]=mul(powers[mx],ip);forward[mx+1]=forward[mx]*p;++mx;}
                U evt=h[i];
                while(evt && et[evt]!=old)evt=en[evt];
                if(evt){
                    ev[evt]=mul(ev[evt],powers[take]);vf[evt]*=forward[take];
                }else{
                    ++ec; et[ec]=old; ev[ec]=powers[take]; vf[ec]=forward[take]; en[ec]=h[i]; h[i]=ec;
                }
                if(q>e)break;
                covered=q;--top;
            }
            stk[++top]=i;se[top]=e;
        }
    }
    fill(bit+1,bit+n+1,1);
    auto upd=[n](U i,U x){for(;i<=n;i+=i&-i)bit[i]=mul(bit[i],x);};
    for(U i=1;i<=n;i++){
        // Adjacent Fenwick paths cancel from their first common ancestor.
        U x=n+1-i,z=h[i];
        if(z && !en[z] && (a[i]==vf[z] || i-et[z]<64)){
            U left=a[i]/vf[z];
            if(left!=1)upd(x,left);
            U y=n+1-et[z];
            while(x!=y){
                if(x<y){bit[x]=mul(bit[x],vf[z]);x+=x&-x;if(x>n)x=n+1;}
                else{bit[y]=mul(bit[y],ev[z]);y+=y&-y;if(y>n)y=n+1;}
            }
        }else{
            if(a[i]!=1)upd(x,a[i]);
            for(;z;z=en[z])upd(n+1-et[z],ev[z]);
        }
        for(U j=qh[i];j;j=qn[j]){
            U z=1;
            for(U k=n+1-ql[j];k;k&=k-1)z=mul(z,bit[k]);
            ans[j]=mul(ans[j],z);
        }
    }
    for(U j=1;j<=q;j++)wr(ans[j]);
    fwrite(out,1,op,stdout);
}
