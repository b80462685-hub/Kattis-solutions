#include <bits/stdc++.h>
using namespace std;
using I=int64_t;
using U=uint32_t;
constexpr int N=100005,R=23,S=1<<R, D=2*R;
static int x[N],p[N],nearL[N],lastGap[N];
static uint64_t mask[N];
static bool dense;
static bool removed[N];
static int active[N],activeN;
static vector<U> margins;
static vector<I> prefix;
static U L[N],RR[N],ls[N],rs[N],single[N];
static I values[N];
static int sizes[N],ids[N];
static int n,k;
static int phase,tests;
static char buf[3400000];
static char* s=buf;
inline int rd() {
    while(*s<=' ') ++s;
    int a=0;
    while(*s>' ') a=10*a+*s++-'0';
    return a;
}
inline U shift(U a,int b) {return a>>min(b,31);}
void overlaps() {
    for(int i=1,j=0;i<=n;++i) {
        while(x[j]<x[i]-R)++j;
        L[i]=p[i]*S+shift(L[i-1],x[i]-x[i-1]);
        ls[i]=shift(L[j-1],x[i]-x[j-1]);
    }
    for(int i=n,j=n+1;i>0;--i) {
        while(x[j]>x[i]+R)--j;
        RR[i]=p[i]*S+shift(RR[i+1],x[i+1]-x[i]);
        rs[i]=shift(RR[j+1],x[j+1]-x[i]);
        single[i]=L[i]+RR[i]-p[i]*S-ls[i]-rs[i];
    }
    uint64_t bits=0;
    for(int i=1,f=1,br=1;i<=n;++i) {
        while(x[i]-x[f]>D)++f;
        nearL[i]=f;
        int d=x[i]-x[i-1];
        if(d!=1)br=i;
        lastGap[i]=br;
        bits=(d>D?0:bits<<d)|1;
        mask[i]=bits;
    }
}
#pragma GCC push_options
#pragma GCC target("popcnt")
template<bool Dense>
inline U overlap(int j,int i) {
    if (Dense || j>=lastGap[i]) {
        int g=i-j;
        int a=(g+1)>>1,b=(g>>1)+1,t=i-a;
        return (L[t]>>a)+(RR[t+1]>>b)-ls[i]-rs[j];
    } else {
        int a=(x[i]-x[j]+1)>>1;
        int t=i-__builtin_popcountll(mask[i]&((uint64_t(1)<<a)-1));
        U left=shift(L[t],x[i]-x[t])-ls[i];
        U right=shift(RR[t+1],x[t+1]-x[j])-rs[j];
        return left+right;
    }
}
void decompose() {
    // At distance >2R the truncated support of any two stations is disjoint.
    for(int a=1,b;a<=n;a=b) {
        b=a+1;
        while(b<=n && x[b]-x[b-1]<=D)++b;
        int m=b-a;
        if(m>8) {
            for(int i=a;i<b;++i)active[activeN++]=i;
            continue;
        }
        // Every possible last predecessor in this short component.
        U cost[8][8];
        for(int i=1;i<m;++i)
            for(int j=0;j<i;++j)
                cost[i][j]=(x[a+i]-x[a+j]<=D)?overlap<false>(a+j,a+i):0;
        I best[9]={};
        I val[256]={};
        for(int s=1;s<(1<<m);++s) {
            int last=31-__builtin_clz(s);
            int rem=s^(1<<last);
            I q=val[rem]+single[a+last];
            if(rem)q-=cost[last][31-__builtin_clz(rem)];
            val[s]=q;
            int c=__builtin_popcount(s);
            best[c]=max(best[c],q);
        }
        for(int j=1;j<=m;++j)margins.push_back(best[j]-best[j-1]);
    }
    if(activeN==0)return;
    sort(margins.begin(),margins.end(),greater<U>());
    prefix.resize(margins.size()+1);
    for(size_t i=0;i<margins.size();++i)prefix[i+1]=prefix[i]+margins[i];
}
template<bool Dense>
pair<int,I> penalty(I tax) {
    int tail=0,head=0;
    ids[0]=0; values[0]=0;sizes[0]=0;
    for(int j=0;j<activeN;++j) {
        int i=Dense?j+1:active[j];
        I gain=single[i]-tax;
        if(gain<=0)continue;
        int f=nearL[i];
        while(head<tail && ids[head+1]<f) ++head;
        I best=values[head];
        int arg=head;
        if(ids[head]>=f)best-=overlap<Dense>(ids[head],i);
        I threshold=max(best,values[tail]-gain);
        for(int u=tail;u>head && values[u]>threshold;--u) {
            I v=values[u]-overlap<Dense>(ids[u],i);
            if(v>threshold) {best=v;arg=u;threshold=v;}
        }
        I score=best+gain;
        if(score>values[tail]) {
            head=arg;
            ids[++tail]=i;values[tail]=score;sizes[tail]=sizes[arg]+1;
        }
    }
    if constexpr(Dense)return {sizes[tail],values[tail]+tax*sizes[tail]};
    int c=lower_bound(margins.begin(),margins.end(),tax,greater<I>())-margins.begin();
    return {sizes[tail]+c,values[tail]+tax*sizes[tail]+(margins.empty()?0:prefix[c])};
}
#pragma GCC pop_options
int main() {
    fread(buf,1,sizeof buf-1,stdin);
    n=rd();k=rd();
    I pop=0;
    bool separate=1,uniform=1,equalPop=1;
    x[0]=-R-1;x[n+1]=9000000;
    for(int i=1;i<=n;++i) {
        p[i]=rd();x[i]=rd();
        pop+=p[i];
        if(i>1 && x[i]-x[i-1]<=D)separate=false;
        if(p[i]!=p[1])equalPop=false;
        if(p[i]!=p[1] || (i>2 && x[i]-x[i-1]!=x[2]-x[1]))uniform=false;
    }
    if(k>=n) {printf("%lld\n",(long long)pop);return 0;}
    if(separate) {
        int freq[101]={};
        for(int i=1;i<=n;++i)++freq[p[i]];
        int ans=0;
        for(int i=100;i>0 && k;--i) {
            int r=min(freq[i],k);
            k-=r;ans+=i*r;
        }
        printf("%d\n",ans);
        return 0;
    }
    if(uniform) {
        int g=x[2]-x[1];
        auto block=[&](int len) {
            I v=S;
            for(int j=1;j<=R/g;++j) {
                int a=(len-1)/2>=j, b=len/2>=j;
                v+=I(a+b)<<(R-j*g);
            }
            return p[1]*v;
        };
        printf("%.12f\n",double((k-n%k)*block(n/k)+I(n%k)*block(n/k+1))/S);
        return 0;
    }
    if(k==n-1) {
        I loss=I(1)<<60;
        for(int i=1;i<=n;++i) {
            int g=min(x[i]-x[i-1],x[i+1]-x[i]);
            if(i==1)g=x[2]-x[1];
            if(i==n)g=x[n]-x[n-1];
            loss=min(loss,I(p[i])*(S-(g>R?0:S>>g)));
        }
        printf("%.12f\n",double(pop*S-loss)/S);
        return 0;
    }
    if(k>n*9/10) {
        vector<pair<U,int>> loss(n);
        for(int i=1;i<=n;++i) {
            int g=min(i==1?D+1:x[i]-x[i-1],i==n?D+1:x[i+1]-x[i]);
            loss[i-1]={U(p[i])*(S-(g>R?0:S>>g)),i};
        }
        int m=n-k;
        nth_element(loss.begin(),loss.begin()+m,loss.end());
        for(int i=0;i<m;++i)removed[loss[i].second]=true;
        I cost=0;
        bool cert=true;
        for(int r=0;r<m;++r) {
            auto [w,i]=loss[r];
            int g=min(i==1||removed[i-1]?D+1:x[i]-x[i-1],i==n||removed[i+1]?D+1:x[i+1]-x[i]);
            cert&=U(p[i])*(S-(g>R?0:S>>g))==w;
            cost+=w;
        }
        if(cert) {printf("%.12f\n",double(pop*S-cost)/S);return 0;}
    }
    dense=x[n]-x[1]==n-1;
    overlaps();
    if(k==1) {
        printf("%.12f\n",double(*max_element(single+1,single+n+1))/S);
        return 0;
    }
    U maxSingle=*max_element(single+1,single+n+1);
    // If disjoint witness stations all achieve the individual upper bound,
    // the sum of their utilities is the global upper bound as well.
    if(k<=n/12) {
        int have=0,last=-D-1;
        for(int i=1;i<=n;++i)
            if(single[i]==maxSingle && x[i]-last>D) {
                last=x[i];
                if(++have==k) {printf("%.12f\n",double(I(k)*maxSingle)/S);return 0;}
            }
    }
    if(dense) {
        activeN=n; iota(active,active+n,1);
    } else {
        decompose();
        if(activeN==0) {
            nth_element(margins.begin(),margins.begin()+k,margins.end(),greater<U>());
            I v=accumulate(margins.begin(),margins.begin()+k,I(0));
            printf("%.12f\n",double(v)/S);
            return 0;
        }
    }
    int lc=n,rc=0;
    I lt=0,rt=I(maxSingle)+1,lv=pop*S,rv=0;
    I upper=lv;
    I guess=0;
    bool rapid=!equalPop && (dense?k>=n/3:
        (x[n]-x[1]>n*6/5 && x[n]-x[1]<=n*5 && k<=n/2));
    int calls=0,lastC=0;
    I lastTax=0;
    if(x[n]-x[1]<=n*6/5 || equalPop) {
        int len=n/k;
        int g=max(1,(x[n]-x[1]+(n-1)/2)/(n-1));
        I util=S;
        for(int j=1;j<=R/g;++j) {
            int a=(len-1)/2>=j, b=len/2>=j;
            util+=I(a+b)<<(R-j*g);
        }
        int t=(len+1)/2*g;
        I diff=t>R?0:S>>t;
        guess=(util-len*diff)*pop/n;
    }
    while(rt-lt>1) {
#ifndef EXACT
        I lower=rv+I(((__int128)(lv-rv)*(k-rc))/(lc-rc));
        if(upper-lower<=lower/750000) {
            printf("%.12f\n",double(upper+lower)/(2*S));return 0;
        }
#endif
        I tax=clamp(guess?exchange(guess,0):(lv-rv)/(lc-rc),lt+1,rt-1);
        auto [c,v]=dense?penalty<true>(tax):penalty<false>(tax);
#ifdef TRACE
        fprintf(stderr,"%d %lld\n",c,(long long)tax);
#endif
        upper=min(upper,v+tax*(k-c));
        if(c==k) {printf("%.12f\n",double(v)/S);return 0;}
        ++calls;
        if((rapid || equalPop || x[n]-x[1]<=n*6/5) && calls==1 && abs(c-k)*3<=k)guess=tax*c/k;
        if((rapid || equalPop || x[n]-x[1]<=n*6/5) && calls>=2 && calls<=(rapid?4:2) && (c>k)==(lastC>k) && abs(c-k)*3<=k && (rapid || lastC!=c)) {
            I step=lastC!=c?(1+rapid)*(lastTax-tax)*(k-c)/(lastC-c):(c>k?1:-1)*abs(lastTax-tax);
            guess=tax+clamp(step,-tax/4,tax/4);
        }
        lastC=c;lastTax=tax;
        if(c>k) {lc=c;lv=v;lt=tax;}
        else {rc=c;rv=v;rt=tax;}
    }
    I ans=min(lv+lt*(k-lc),rv+rt*(k-rc));
    printf("%.12f\n",double(ans)/S);
}
