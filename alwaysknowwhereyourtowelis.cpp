#include <bits/stdc++.h>
using namespace std;
using I = long long;
using U = unsigned long long;
using Row = array<U,3>;

vector<Row> a;
I original[42], weights[42], pref[43], divis[43];
U witnessA, witnessB;
int n;
I answer;

bool report(U x,U y) {
    U p=0,m=0;
    for(U q=x&~y;q;q&=q-1) {
        auto z=a[__builtin_ctzll(q)];
        p|=z[1];m|=z[2];
    }
    for(U q=y&~x;q;q&=q-1) {
        auto z=a[__builtin_ctzll(q)];
        p|=z[2];m|=z[1];
    }
    I s=0;
    for(U q=p;q;q&=q-1)s+=original[__builtin_ctzll(q)];
    witnessA=p;witnessB=m;
    answer=s;
    return true;
}

bool normalize() {
    for(;;) {
        sort(a.begin(),a.end());
        int k=a.size();
        for(int i=1;i<k;++i)if(a[i-1][0]==a[i][0])
            return report(1ULL<<(i-1),1ULL<<i);
        U s=0,g=0;
        for(int i=0;i<k;++i) {
            s+=a[i][0];g=gcd(g,a[i][0]);
            if(i+1<k && s<=(2ULL<<i)-2) {
                a.resize(i+1);k=i+1;
                break;
            }
        }
        if(g>1) {for(auto &r:a)r[0]/=g;continue;}
        U b=a[k-1][0],c=a[k-2][0];
        if(2*b==s)return report(1ULL<<(k-1),(1ULL<<(k-1))-1);
        if(s-2*c<=(1ULL<<(k-1))-2) {
            Row z=a.back(),w=a[k-2];
            a.resize(k-2);
            a.push_back({z[0]-w[0],z[1]|w[2],z[2]|w[1]});
            continue;
        }
        U stride=0;
        for(int i=1;i<k;++i)stride=gcd(stride,a[i][0]-a[0][0]);
        if(stride>1 && k>=4) {
            vector<Row> v;
            U total=0;
            for(int j=k-1;j>=1;j-=2) {
                auto p=a[j],q=a[j-1];
                U x=(p[0]-q[0])/stride;
                v.push_back({x,p[1]|q[2],p[2]|q[1]});total+=x;
            }
            if(total<=(1ULL<<v.size())-2) {a=move(v);continue;}
        }
        bool shrunk=false;
        for(U d:{2ULL,3ULL,4ULL,5ULL,7ULL,8ULL,11ULL,16ULL}) {
            int deferred[16];
            fill_n(deferred,d,-1);
            vector<Row> v;
            U total=0;
            for(int j=k-1;j>=0;--j) {
                auto z=a[j];
                int r=z[0]%d;
                if(!r) {
                    z[0]/=d; total+=z[0];v.push_back(z);
                } else if(deferred[r]<0) deferred[r]=j;
                else {
                    auto w=a[deferred[r]];
                    deferred[r]=-1;
                    U x=(w[0]-z[0])/d;
                    v.push_back({x,w[1]|z[2],w[2]|z[1]});total+=x;
                }
            }
            U scale=0;
            for(auto &r:v)scale=gcd(scale,r[0]);
            if(v.size()>1 && total/scale<=(1ULL<<v.size())-2) {
                a=move(v);shrunk=true;break;
            }
        }
        if(!shrunk)break;
    }
    n=a.size();
    for(int i=0;i<n;++i) {
        weights[i]=a[i][0];
        pref[i+1]=pref[i]+weights[i];
        divis[i+1]=gcd(divis[i],weights[i]);
    }
    return false;
}

constexpr int SmallBits=15, RandBits=20;
array<U,2> smalltab[1<<SmallBits], randtab[1<<RandBits];
inline U mix(U x) {
    x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
    x=(x^(x>>27))*0x94d049bb133111ebULL;
    return x^(x>>31);
}
template<int B>
bool insertSum(array<U,2> *tab,U key,U mask) {
    U z=key+1;
    unsigned h=mix(key)>>(64-B);
    while(tab[h][0] && tab[h][0]!=z)h=(h+1)&((1U<<B)-1);
    if(!tab[h][0]) {tab[h]={z,mask};return false;}
    return tab[h][1]!=mask && report(mask,tab[h][1]);
}
bool sparse() {
    for(int i=0;i<n;++i) {
        U x=1ULL<<i;
        if(insertSum<SmallBits>(smalltab,weights[i],x))return true;
        for(int j=0;j<i;++j) {
            U y=x|(1ULL<<j);
            if(insertSum<SmallBits>(smalltab,weights[i]+weights[j],y))return true;
            for(int k=0;k<j;++k)
                if(insertSum<SmallBits>(smalltab,weights[i]+weights[j]+weights[k],y|(1ULL<<k)))return true;
        }
    }
    return false;
}

I chunk[6][256];
void makeChunks(int lo,int hi) {
    for(int j=0;j<6;++j)for(int mask=1;mask<256;++mask) {
        int i=lo+8*j+__builtin_ctz((unsigned)mask);
        chunk[j][mask]=chunk[j][mask&(mask-1)]+(i<hi?weights[i]:0);
    }
}
inline I byChunks(U x) {
    return chunk[0][x&255]+chunk[1][x>>8&255]+chunk[2][x>>16&255]
          +chunk[3][x>>24&255]+chunk[4][x>>32&255]+chunk[5][x>>40&255];
}
bool birthday(int attempts) {
    U all=(1ULL<<n)-1, seed=mix(pref[n]);
    for(int i=0;i<n;++i)seed=seed*0x85ebca6b27d4eb2fULL+weights[i];
    makeChunks(0,n);
    for(int i=0;i<attempts;++i) {
        seed+=0x9e3779b97f4a7c15ULL;
        U x=mix(seed)&all;
        if(insertSum<RandBits>(randtab,byChunks(x),x))return true;
    }
    return false;
}

constexpr int Tern=59049, PairBits=18, ResBits=16, PairLimit=112000;
I ss[4][Tern];
int groupSize[4], grp[4][10], len[4];
int hres[2][1<<ResBits], nextRes[2][Tern];
array<U,2> pairTable[1<<PairBits];
int stampPair[1<<PairBits], epoch=0;

bool decode(int x,int y,int z,int w) {
    U p=0,m=0;
    int which[]={x,y,z,w};
    for(int k=0;k<4;++k) {
        int c=which[k];
        for(int j=0;c;c/=3,++j) {
            U bit=1ULL<<grp[k][j];
            if(c%3==1)p|=bit;
            if(c%3==2)m|=bit;
        }
    }
    return report(p,m);
}

template<bool odd>
bool wagner(bool shuffled) {
    if(n<21)return false;
    ++epoch;
    int order[42];
    iota(order,order+n,0);
    reverse(order,order+n);
    if(shuffled) {
        U seed=mix(pref[n]);
        for(int i=n-1;i>0;--i) {
            seed+=0x9e3779b97f4a7c15ULL;
            swap(order[i],order[mix(seed)%(i+1)]);
        }
    }
    fill_n(groupSize,4,0);
    for(int i=0;i<min(n,40);++i) {
        int k=i&3;
        grp[k][groupSize[k]++]=order[i];
    }
    for(int k=0;k<4;++k) {
        int s=1;ss[k][0]=0;
        for(int j=0;j<groupSize[k];++j) {
            I v=weights[grp[k][j]];
            for(int i=0;i<s;++i) {
                ss[k][i+s]=ss[k][i]+v;
                ss[k][i+2*s]=ss[k][i]-v;
                if(!ss[k][i+s] || !ss[k][i+2*s]) {
                    int code=!ss[k][i+s] ? i+s : i+2*s;
                    int x[4]={};x[k]=code;
                    return decode(x[0],x[1],x[2],x[3]);
                }
            }
            s*=3;
        }
        len[k]=s;
    }
    int resBits=max(8,min(ResBits,(n+2)/3+1)), residues=1<<resBits, mask=residues-1;
    constexpr int primes[]={251,509,1021,2039,4093,8191,16381,32749,65521};
    int mod=odd ? primes[resBits-8] : residues;
    auto residue=[&](I x) {
        if constexpr(!odd)return int(x&mask);
        int y=x%mod;
        return y<0 ? y+mod : y;
    };
    for(int g=0;g<2;++g) {
        fill_n(hres[g],mod,-1);
        for(int c=0;c<len[2*g+1];++c) {
            int r=residue(ss[2*g+1][c]);
            nextRes[g][c]=hres[g][r];hres[g][r]=c;
        }
    }
    int cnt=0;
    for(int x=0;x<len[0] && cnt<PairLimit;++x) {
        I base=ss[0][x];
        for(int y=hres[0][residue(-base)];y>=0 && cnt<PairLimit;y=nextRes[0][y],++cnt) {
            I s=base+ss[1][y];
            if(!s && (x||y))return decode(x,y,0,0);
            U z=odd ? U(s) : U(s>>resBits);
            unsigned h=mix(z)>>(64-PairBits);
            while(stampPair[h]==epoch && pairTable[h][0]!=z)h=(h+1)&((1U<<PairBits)-1);
            if(stampPair[h]!=epoch) {
                stampPair[h]=epoch;pairTable[h]={z,(U(x)<<16)|unsigned(y)};
            }
        }
    }

    cnt=0;
    for(int x=0;x<len[2] && cnt<PairLimit;++x) {
        I base=ss[2][x];
        for(int y=hres[1][residue(-base)];y>=0 && cnt<PairLimit;y=nextRes[1][y],++cnt) {
            I s=base+ss[3][y];
            if(!s && (x||y))return decode(0,0,x,y);
            U z=odd ? U(-s) : U((-s)>>resBits);
            unsigned h=mix(z)>>(64-PairBits);
            while(stampPair[h]==epoch && pairTable[h][0]!=z)h=(h+1)&((1U<<PairBits)-1);
            if(stampPair[h]==epoch && (z || x || y)) {
                U c=pairTable[h][1];
                return decode(c>>16,c&65535,x,y);
            }
        }
    }
    return false;
}

int leftSearch;
bool signSearch(int i,I target,U plus,U minus) {
    if(!target)return report(plus,minus);
    if(--leftSearch<0 || !i || target>pref[i] || target<-pref[i])return false;
    if(divis[i]>1 && target%divis[i])return false;
    U bit=1ULL<<(i-1);
    I w=weights[i-1];
    if(target>0) {
        if(signSearch(i-1,target-w,plus|bit,minus))return true;
        if(signSearch(i-1,target,plus,minus))return true;
        return signSearch(i-1,target+w,plus,minus|bit);
    }
    if(signSearch(i-1,target+w,plus,minus|bit))return true;
    if(signSearch(i-1,target,plus,minus))return true;
    return signSearch(i-1,target-w,plus|bit,minus);
}
bool direct() {
    for(int i=n-1;i>=max(1,n-7);--i) {
        leftSearch=9000;
        if(signSearch(i,weights[i],0,1ULL<<i))return true;
    }
    return false;
}

vector<U> sortedSums(int lo,int hi) {
    int b=hi-lo;
    vector<U> x(1ULL<<b), y(1ULL<<b);
    int m=1;
    for(int i=lo;i<hi;++i) {
        U bump=(U(weights[i])<<b)+(1ULL<<(i-lo));
        int j=0,k=0,z=0;
        while(j<m && k<m) {
            U l=x[j],r=x[k]+bump;
            if((l>>b)==(r>>b)) {
                report((l&((1ULL<<b)-1))<<lo,(r&((1ULL<<b)-1))<<lo);
                return {};
            }
            if(l<r)y[z++]=l,++j;
            else y[z++]=r,++k;
        }
        while(j<m)y[z++]=x[j++];
        while(k<m)y[z++]=x[k++]+bump;
        m*=2;x.swap(y);
    }
    return x;
}

// Hybrid counting: a high subset indexed by q has sum in
// [step*q+errorLo, step*q+errorHi]. Count only the ambiguous q.
int split,lb,rb;
I step,errorLo,errorHi;
vector<U> leftList,rightList;

array<I,4> bestFit(int k) {
    if(k==n)return {1,1,0,0};
    array<I,4> res{LLONG_MAX,1,0,0};
    I pow=1LL<<(n-k-1);
    for(I b:{1LL<<k,weights[k],max(1LL,(weights[n-1]+pow/2)/pow)}) {
        if(b>(1LL<<(45-n+k)))continue;
        I low=0,high=0;
        for(int i=k;i<n;++i) {
            I e=weights[i]-(b<<(i-k));
            low+=min(0LL,e);high+=max(0LL,e);
        }
        I width=min(1LL<<(n-k), (pref[k]+high-low+b-1)/b+1);
        if(width<res[0])res={width,b,low,high};
    }
    return res;
}
pair<I,I> interval(I t) {
    I cap=1LL<<(n-split), safe=t-pref[split]-errorHi;
    I lo=safe>=0 ? min(cap,safe/step+1) : 0;
    I hi=t>=errorLo ? min(cap,(t-errorLo)/step+1) : 0;
    return {lo,hi};
}
I prefixCount(I target) {
    if(target<0)return 0;
    if(target>=pref[split])return 1LL<<split;
    if(!rb) {
        U threshold=(U(target)<<lb)+((1ULL<<lb)-1);
        return upper_bound(leftList.begin(),leftList.end(),threshold)-leftList.begin();
    }
    if(!lb) {
        U threshold=(U(target)<<rb)+((1ULL<<rb)-1);
        return upper_bound(rightList.begin(),rightList.end(),threshold)-rightList.begin();
    }
    I count=0;
    int j=rightList.size();
    for(U x:leftList) {
        I t=target-I(x>>lb);
        while(j && I(rightList[j-1]>>rb)>t)--j;
        if(!j)break;
        count+=j;
    }
    return count;
}
I countAt(I t) {
    auto [lo,hi]=interval(t);
    I count=lo<<split;
    for(I q=lo;q<hi;++q)count+=prefixCount(t-byChunks(q));
    return count;
}
I transition(auto count) {
    I lo=-1,hi=pref[n];
    while(hi-lo>1) {
        I mid=(lo+hi)>>1;
        if(count(mid)>mid+1)hi=mid;
        else lo=mid;
    }
    return hi;
}
bool locate(I target) {
    auto [lo,hi]=interval(target);
    U one=0;
    bool seen=false;
    for(I q=lo;q<hi;++q) {
        I t=target-byChunks(q);
        if(t<0 || t>pref[split])continue;
        int j=int(rightList.size())-1;
        U maskl=(1ULL<<lb)-1,maskr=(1ULL<<rb)-1;
        for(U x:leftList) {
            while(j>=0 && I(x>>lb)+I(rightList[j]>>rb)>t)--j;
            if(j<0)break;
            if(I(x>>lb)+I(rightList[j]>>rb)==t) {
                U z=(U(q)<<split)|((rightList[j]&maskr)<<lb)|(x&maskl);
                if(seen)return report(one,z);
                one=z;seen=true;
            }
        }
        // A completely counted prefix might contain an exact endpoint.
    }
    // q<lo can match only when its upper bound is attained exactly.
    if(lo) {
        I q=lo-1;
        if(target==byChunks(q)+pref[split]) {
            U z=(U(q)<<split)|((1ULL<<split)-1);
            if(seen)return report(one,z);
        }
    }
    return false;
}
bool countSolve(bool cheapOnly) {
    I best=LLONG_MAX;
    for(int k=0;k<=n;++k) {
        auto f=bestFit(k);
        I l=1LL<<(k/2),r=1LL<<((k+1)/2);
        I cost=f[0]*(l+r+9);
        if(k<=14)cost=min(cost,f[0]*(k+9)+(1LL<<k)/15);
        if(cost<best) {
            best=cost;split=k;step=f[1];errorLo=f[2];errorHi=f[3];
        }
    }
    if(cheapOnly && best>48000)return false;
    lb=split/2;rb=split-lb;
    if(split<=14)lb=split,rb=0;
    leftList=sortedSums(0,lb);
    if(answer)return true;
    rightList=sortedSums(lb,split);
    if(answer)return true;
    makeChunks(split,n);
    I s=transition(countAt);
    return locate(s);
}
int main() {
    int k;
    if(scanf("%d",&k)!=1)return 0;
    for(int i=0;i<k;++i) {
        if(scanf("%lld",&original[i])!=1)return 0;
        a.push_back({U(original[i]),1ULL<<i,0});
    }
    if(!normalize() && !sparse() && !direct() && !countSolve(true) &&
       !wagner<false>(false) && !wagner<true>(true) &&
       !wagner<false>(true) && !birthday(420000)) {
        bool ok=countSolve(false);
        if(!ok)abort();
    }
    printf("%lld\n",answer);
#ifdef WITNESS
    fprintf(stderr,"%llu %llu\n",witnessA,witnessB);
#endif
}
