#include <bits/stdc++.h>
using namespace std;
using I=int64_t;
using U=uint64_t;
using W=__int128_t;
constexpr int MAX=100000;
int n,m;
I K;
I A[MAX],tmpA[MAX],B[MAX],C[MAX],qB[MAX],rB[MAX],capB[MAX],lim[MAX],req[MAX+1],mul[MAX+1];
int mult[MAX+1],live[MAX+1];
I tot[MAX+1];
int hist[4][1024];
unsigned char reader[(1<<17)+32];
int at=0,en=0;
void more(){
    int left=en-at;
    memmove(reader,reader+at,left);
    int got=int(fread(reader+left,1,(1<<17)-left,stdin));
    at=0;en=left+got;
    memset(reader+en,0,24);
}
#ifndef PORTABLE
#ifdef __x86_64__
#include <emmintrin.h>
#endif
#endif
U dec8(U x){
    x=(x*10+(x>>8))&0x00ff00ff00ff00ffULL;
    x=(x*100+(x>>16))&0x0000ffff0000ffffULL;
    return uint32_t(x*10000+(x>>32));
}
I input(){
    for(;;){
        if(at>=en-16){more();if(at==en)return 0;}
        if(reader[at]>32)break;
        ++at;
    }
#if defined(__x86_64__)&&!defined(PORTABLE)
    const auto *p=reader+at;
    __m128i q=_mm_loadu_si128((const __m128i*)p);
    unsigned mask=unsigned(_mm_movemask_epi8(_mm_cmpgt_epi8(q,_mm_set1_epi8(32))))^65535u;
    if(mask){
        int l=__builtin_ctz(mask);
        U v=0;
        if(l<=8){
            memcpy(&v,p,8);
            v&=0x0f0f0f0f0f0f0f0fULL;
            v=(v<<(8*(8-l)));
            v=dec8(v);
        }else{
            U w;
            memcpy(&v,p,8);
            memcpy(&w,p+l-8,8);
            v&=0x0f0f0f0f0f0f0f0fULL;
            w&=0x0f0f0f0f0f0f0f0fULL;
            v=dec8(v<<(8*(16-l)))*100000000ULL+dec8(w);
        }
        at+=l+1;
        if(at>en)at=en;
        return I(v);
    }
#endif
    I x=0;
    while(true){
        if(at>=en){more();if(!en)break;}
        int c=reader[at++]-'0';
        if(unsigned(c)>9)break;
        x=x*10+c;
    }
    return x;
}

I *radix() {
    I *a=A,*b=tmpA;
    for(int p=0;p<4;++p){
        int t=0,k=0;
        for(int &h:hist[p]){
            k+=h!=0;
            int x=h;h=t;t+=x;
        }
        if(k<=1)continue;
        int shift=p*10;
        for(int i=0;i<n;++i)b[hist[p][(a[i]>>shift)&1023]++]=a[i];
        swap(a,b);
    }
    return a;
}
using Cut=tuple<int,I,int>;
#ifdef TRACE
int tests=0,projections=0, fallback=0;
#endif
// Return a violated cut with the greatest local extrapolated step.
Cut check(I Y,bool find=true){
#ifdef TRACE
    ++tests;
#endif
    fill_n(mult,n+1,0);fill_n(live,n+1,0);fill_n(tot,n+1,0);
    I q=Y/K,r=Y%K;
    for(int j=0;j<m;++j){
        if(Y<C[j]){
            I b=q-qB[j]-(r<rB[j]);
            if(b>=n)continue;
            ++mult[b];++live[b];tot[b]+=Y-B[j];
        }else{
            I b=capB[j];
            if(b>=n)continue;
            ++mult[b];tot[b]+=lim[j];
        }
    }
    int ns=m,free=0,scoreS=0,scoreN=1;
    I cs=0,scoreD=0;
    for(int s=1;s<=n;++s){
        ns-=mult[s-1];free+=live[s-1];cs+=tot[s-1];
        I d=req[s]-(cs+ns*mul[s]);
        if(d>0){
            if(!find)return {s,d,free};
            if(W(d)*scoreN>W(scoreD)*free)scoreS=s,scoreD=d,scoreN=free;
        }
    }
    return {scoreS,scoreD,scoreN};
}

I ceildiv(I a,I b){return a/b+(a%b!=0);}
I project(I Y,int s,I deficit,int slope){
#ifdef TRACE
    ++projections;
#endif
    I jump=ceildiv(deficit,slope),cap=mul[s];
    I smallest=LLONG_MAX;
    for(int j=0;j<m;++j)
        if(C[j]>Y&&B[j]+cap>Y)smallest=min(smallest,min(C[j],B[j]+cap)-Y);
    if(smallest>=jump)return Y+jump;
    int l=0,r=0,above=0;
    I fixed=0;
    for(int j=0;j<m;++j){
        I x=min(C[j],B[j]+cap)-Y;
        if(x>0)tmpA[r++]=x;
    }
    while(l<r){
        int mid=(l+r)/2;
        nth_element(tmpA+l,tmpA+mid,tmpA+r);
        I lo=0;
        for(int i=l;i<mid;++i)lo+=tmpA[i];
        I v=tmpA[mid];
        if(fixed+lo+v*(above+r-mid)<deficit){fixed+=lo+v;l=mid+1;}
        else{above+=r-mid;r=mid;}
    }
    return Y+ceildiv(deficit-fixed,above);
}
int main(){
    n=int(input()); m=int(input())-1; K=input();
    I bank=0,maxBob=0;
    for(int i=0;i<n;++i){
        I v=input(); A[i]=v;bank+=v;maxBob+=min(v,K);
        ++hist[0][v&1023];++hist[1][(v>>10)&1023];++hist[2][(v>>20)&1023];++hist[3][v>>30];
    }
    I bob=input(),bobCap=input();
    maxBob=min(maxBob,bobCap-bob);
    I cash=0,Y=0,Ubound=0,G=bank-maxBob,per=min(G,I(n)*K);
    for(int j=0;j<m;++j){
        B[j]=input();C[j]=input();
        cash+=B[j];Y=max(Y,B[j]);Ubound=max(Ubound,min(C[j],B[j]+per));
    }
    if(!G){printf("%lld\n",(long long)(bob+maxBob-Y));return 0;}
    for(int j=0;j<m;++j){
        qB[j]=B[j]/K;rB[j]=B[j]%K;
        lim[j]=C[j]-B[j];capB[j]=lim[j]/K;
    }
    auto v=radix();
    I ps=0;
    for(int i=1;i<=n;++i){
        mul[i]=mul[i-1]+K;
        ps+=v[n-i];req[i]=ps-min(maxBob,mul[i]);
    }
    Y=max(Y,ceildiv(G+cash,m));
#ifndef FORCE_BISECT
    for(int k=0;k<8&&Y<Ubound;++k){
        auto [s,d,f]=check(Y);
        if(!s){Ubound=Y;break;}
        Y=project(Y,s,d,f);
    }
#endif
    if(Y<Ubound){
#ifdef TRACE
        ++fallback;
#endif
        while(Y<Ubound){
            I mid=Y+(Ubound-Y)/2;
            if(get<0>(check(mid,false)))Y=mid+1;
            else Ubound=mid;
        }
    }
    printf("%lld\n",(long long)(bob+maxBob-Y));
#ifdef TRACE
    fprintf(stderr,"%d checks, %d projections, %d bisections\n",tests,projections,fallback);
#endif
}
