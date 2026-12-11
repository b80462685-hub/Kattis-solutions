#include <bits/stdc++.h>
#ifdef __x86_64__
#include <tmmintrin.h>
#endif
using namespace std;
using U=uint64_t;
static unsigned char ib[1<<18],*in=ib,*limit=ib,shuffles[17][16];
static char ob[1<<17],*out=ob;
static inline void flush(){
    fwrite(ob,1,out-ob,stdout);out=ob;
}
static inline void putu(U x){
    if(ob+sizeof(ob)-out<24)flush();
    out=to_chars(out,out+24,x).ptr;*out++='\n';
}
static inline void refill(){
    size_t left=limit-in;memmove(ib,in,left);
    in=ib;limit=ib+left+fread(ib+left,1,sizeof(ib)-32-left,stdin);
    memset(limit,0,16);
}
static inline void startToken(){
    if(limit-in>=32 && *in>32)return;
    if(limit-in<32)refill();
    while(*in<=32){++in;if(in==limit)refill();}
    if(limit-in<16)refill();
}
static U readLong(){
    U x=0;
    for(;;){
        while(in<limit && *in>32)x=x*10+(*in++-'0');
        if(in<limit)return x;
        refill();
        if(in==limit)return x;
    }
}
static U readu(){
    startToken();return readLong();
}
#ifdef __x86_64__
__attribute__((target("ssse3"),always_inline))
static inline U readfast(){
    startToken();
    auto y=_mm_loadu_si128((const __m128i*)in);
    auto mask=unsigned(_mm_movemask_epi8(_mm_cmpgt_epi8(y,_mm_set1_epi8(32))));
    unsigned leng=countr_zero(~mask);
    if(leng>=16)return readLong();
    in+=leng+1;
    auto d=_mm_shuffle_epi8(_mm_and_si128(y,_mm_set1_epi8(15)),_mm_loadu_si128((const __m128i*)shuffles[leng]));
    auto p=_mm_maddubs_epi16(d,_mm_set1_epi16(266));
    auto q=_mm_madd_epi16(p,_mm_set1_epi32(65636));
    auto h=_mm_madd_epi16(_mm_packs_epi32(q,q),_mm_set1_epi32(75536));
    U z=_mm_cvtsi128_si64(h);
    return U(uint32_t(z))*100000000+uint32_t(z>>32);
}
#endif
template<bool cutoff>
static inline U gcdx(U a,U b,U floor=0){
    if(a==b)return a;
    if(a>16*b){
        a%=b;if(!a)return b;
    }else if(b>16*a){
        b%=a;if(!b)return a;
    }
    if constexpr(cutoff)if(min(a,b)<=floor)return 0;
    int x=countr_zero(a),y=countr_zero(b),z=min(x,y);
    a>>=x;b>>=y;
    if constexpr(cutoff)floor>>=z;
    for(;;){
        U d=a>b?a-b:b-a;
        if(!d)return a<<z;
        b=min(a,b);a=d>>countr_zero(d);
        if constexpr(cutoff)if(a<=floor || b<=floor)return 0;
    }
}
constexpr int N=100000,H=1<<17,bl=5,B=1<<bl;
static U a[N],blocks[2*H/B],best;
static unsigned generation[2*H/B],gen;
static const U* aa;
static uint16_t inverses[4096];
static uint8_t minimumQ[4096];
static void initRatios(){
    memset(minimumQ,32,sizeof minimumQ);
    for(unsigned z=1;z<4096;z+=2){
        unsigned x=z;
        x*=2-z*x;x*=2-z*x;
        inverses[z]=x&4095;
    }
    for(unsigned u=1;u<32;++u)for(unsigned v=1;v<32;v+=2){
        unsigned z=(u*inverses[v])&4095;
        minimumQ[z]=min<unsigned>(minimumQ[z],max(u,v));
    }
}
// Normalize the common power of two. A feasible pair of reduced quotients
// is smaller than the dyadic width; hence its residue must be in the table.
static inline bool possible(U u,U v,int width){
    int sh=countr_zero(u|v);u>>=sh;v>>=sh;
    if(!(v&1))swap(u,v);
    unsigned z=(u*inverses[v&4095])&4095;
    return minimumQ[z]<width;
}
static U block(int i){
    if(generation[i]==gen)return blocks[i];
    U g;
    if(i<H/B){
        g=block(i*2);if(g!=1)g=gcdx<false>(g,block(i*2+1));
    }else{
        const U* p=aa+(i-H/B)*B;g=*p++;
        for(int k=1;k<B && g>1;++k)g=gcdx<false>(g,*p++);
    }
    generation[i]=gen;return blocks[i]=g;
}
template<int sign>
static inline int collect(int p,int n,int len,U g,U threshold,U* gs,int* ns){
    int j=0;
    for(int i=p+sign*len;len<n;i+=sign){
        int edge=i+(sign<0);
        if(n-len>=B && (edge&(B-1))==0){
            int level=min(countr_zero(unsigned(edge)),int(bit_width(unsigned(n-len)))-1);
            bool skip=false;
            for(;level>=bl;--level){
                int width=1<<level;
                int id=(H+(sign>0?edge:edge-width))>>level;
                U z=block(id);
                bool divides=has_single_bit(g)?(z&(g-1))==0:gcdx<false>(g,z)==g;
                if(divides){
                    len+=width;i+=sign*(width-1);skip=true;break;
                }
            }
            if(skip)continue;
        }
        U v=aa[i],d;
        if(has_single_bit(g))d=min(g,U(1)<<countr_zero(v));
        else d=v==g?g:gcdx<false>(g,v);
        if(d!=g){
            gs[j]=g;ns[j++]=len;
            if(d<=threshold)return j;
            g=d;
        }
        ++len;
    }
    gs[j]=g;ns[j++]=len;return j;
}
static U required(int l,int r,U g,U threshold){
    while(l<r){
        U x;
        if(r-l>=B && (l&(B-1))==0){
            int level=min(countr_zero(unsigned(l)),int(bit_width(unsigned(r-l)))-1);
            x=block((H+l)>>level);l+=1<<level;
        }else x=aa[l++];
        g=has_single_bit(g)?min(g,U(1)<<countr_zero(x)):gcdx<true>(g,x,threshold);
        if(g<=threshold)return 0;
    }
    return g;
}
// Whenever g * length can beat the current answer, both arms may have
// mandatory minimum lengths. Start their GCD chains at those lengths.
static void crossing(int l,int m,int r,U g,U threshold){
    int L=m-l,R=r-m,x=1,y=1;
    if(max(L,R)>=16 && g*(max(L,R)+4)<=best){
        int need=int(best/g)+1;
        if(need>L+R)return;
        x=max(1,need-R);y=max(1,need-L);
        g=required(m-x,m+y,g,threshold);
        if(!g)return;
    }
    U lhs[41],rhs[41];int li[41],ri[41];
    int nl=collect<-1>(m-1,L,x,g,threshold,lhs,li),nr=collect<1>(m,R,y,g,threshold,rhs,ri);
    for(int i=0;i<nl;++i){
        U x=lhs[i];
        if(x*(li[nl-1]+ri[nr-1])<=best)break;
        if(x*(li[i]+ri[nr-1])<=best)continue;
        for(int j=0;j<nr;++j){
            U y=rhs[j];
            if(y*(li[i]+ri[nr-1])<=best)break;
            int k=li[i]+ri[j];
            if(min(x,y)*k>best)best=max(best,(x==y?x:gcdx<false>(x,y))*k);
        }
    }
}
// Every nonsingleton interval crosses exactly one split of its smallest
// enclosing aligned dyadic block. Process those splits bottom-up.
static U core(const U* arr,int n,U initial){
    if(n<=1)return initial;
    aa=arr;best=initial;
    if(++gen==0){memset(generation,0,sizeof generation);++gen;}
    for(int m=1;m<n;m+=2)if(aa[m-1]==aa[m])best=max(best,2*aa[m]);
    for(int h=2,log=2;h<n;h*=2,++log){
        U b=best,floor=b>>log;
        for(int m=h;m<n;m+=2*h){
            U x=aa[m-1],y=aa[m];
            if(min(x,y)<=floor)continue;
            U g=0;
            if(h==2){
                if(x>y)swap(x,y);
                if(x==y || 2*x==y || 3*x==y)g=x;
                else if(3*x==2*y)g=x/2;
            }else{
                if(h<=16 && !possible(x,y,2*h))continue;
                g=gcdx<true>(x,y,floor);
            }
            if(g<=floor)continue;
            crossing(m-h,m,min(n,m+h),g,floor);
            if(best!=b)b=best,floor=b>>log;
        }
    }
    return best;
}
static bool chain(int n){
    U seen[128]{},keys[40];int count=0;
    for(int i=0;i<n;++i){
        U x=a[i];
        unsigned h=(x*0x9e3779b97f4a7c15ULL)>>57;
        while(seen[h] && seen[h]!=x)h=(h+1)&127;
        if(!seen[h]){
            if(count==40)return false;
            int l=lower_bound(keys,keys+count,x)-keys;
            if((l && x%keys[l-1]) || (l<count && keys[l]%x))return false;
            for(int j=count;j>l;--j)keys[j]=keys[j-1];
            seen[h]=keys[l]=x;++count;
        }
    }
    return true;
}
template<bool two>
static U histogram(const U* arr,int n,U initial,U odd=1){
    U heights[41];int starts[41],r=0;
    for(int i=0;i<=n;++i){
        U x=0;
        if(i<n){
            if constexpr(two)x=odd<<countr_zero(arr[i]);
            else x=arr[i];
        }
        int st=i;
        while(r && heights[r-1]>x){
            --r;st=starts[r];initial=max(initial,heights[r]*(i-st));
        }
        if(x && (!r || heights[r-1]!=x))heights[r]=x,starts[r++]=st;
    }
    return initial;
}
// If the normalized odd parts are pairwise coprime, only equal-odd runs
// can have a nontrivial odd GCD. Validate the condition on every value.
static U coprimeOdds(int n,U initial,U odd,U inv){
    U seen=0,baseHeight[41],runHeight[41],prev=0;
    auto valid=[](U q){
        for(;q;q&=q-1){
            unsigned x=countr_zero(q);
            for(U r=q&(q-1);r;r&=r-1)if(gcd(x,unsigned(countr_zero(r)))!=1)return false;
        }
        return true;
    };
    for(int i=0;i<min(n,256);++i){
        U x=a[i],o=(x*inv)>>countr_zero(x);
        if(o>=64)return 0;
        seen|=U(1)<<o;
    }
    if(!valid(seen&~U(2)))return 0;
    int baseStart[41],runStart[41],b=0,r=0;
    for(int i=0;i<=n;++i){
        U x=i<n?a[i]:0,o=0,y=0;
        if(x){
            int z=countr_zero(x);
            y=odd<<z;o=(x*inv)>>z;
            if(o>=64)return 0;
            seen|=U(1)<<o;
        }
        int st=i;
        while(b && baseHeight[b-1]>y){
            --b;st=baseStart[b];initial=max(initial,baseHeight[b]*(i-st));
        }
        if(y && (!b || baseHeight[b-1]!=y))baseHeight[b]=y,baseStart[b++]=st;
        if(o!=prev){
            while(r){
                --r;initial=max(initial,runHeight[r]*(i-runStart[r]));
            }
            prev=o;
        }else if(o>1){
            if(!r)runHeight[r]=a[i-1],runStart[r++]=i-1;
            st=i;
            while(r && runHeight[r-1]>x){
                --r;st=runStart[r];initial=max(initial,runHeight[r]*(i-st));
            }
            if(!r || runHeight[r-1]!=x)runHeight[r]=x,runStart[r++]=st;
        }
    }
    return valid(seen&~U(2))?initial:0;
}
static U solve(int n,U mx,U mn){
    if(mx==mn)return mx*n;
    if(n>=64 && chain(n))return histogram<false>(a,n,mx);
    if(n>=64){
        unsigned x=71299;
        U sample[32],odd=0;
        for(int i=0;i<32;++i){
            x=x*1664525u+1013904223u;
            U y=a[(U(x)*n)>>32];
            sample[i]=y>>countr_zero(y);
            if(!odd)odd=sample[i];
            else if(odd!=1)odd=gcdx<false>(odd,sample[i]);
        }
        int singles=0;
        for(U y:sample)singles+=y==odd;
        bool splitPairs=*max_element(sample,sample+32)<=odd*64;
        if(singles>=4 || splitPairs){
            bool certified=true;
            U inv=1;
            if(odd!=1){
                // For odd d, multiplication by d^-1 (mod 2^64) maps
                // its integer multiples bijectively to [0, floor((2^64-1)/d)].
                inv=odd;U lim=UINT64_MAX/odd;
                for(int j=0;j<4;++j)inv*=2-odd*inv;
                inv*=2-odd*inv;
                for(int i=0;i<n;++i)if(inv*a[i]>lim){certified=false;break;}
            }
            if(certified && splitPairs){
                U ans=coprimeOdds(n,mx,odd,inv);
                if(ans)return ans;
            }
            if(certified && singles>=4 && odd==1){
                U ans=histogram<true>(a,n,mx);
                for(int i=0;i<n;){
                    if(has_single_bit(a[i])){++i;continue;}
                    int j=i+1;U v=a[i];
                    while(j<n && !has_single_bit(a[j]))v=max(v,a[j++]);
                    if(v*(j-i)>ans)ans=core(a+i,j-i,ans);
                    i=j;
                }
                return ans;
            }
            if(certified && singles>=4){
                auto oddPart=[&](U y){return (y*inv)>>countr_zero(y);};
                U ans=histogram<true>(a,n,mx,odd);
                for(int i=0;i<n;){
                    U o=oddPart(a[i]);
                    if(o==1){++i;continue;}
                    int j=i+1;U v=a[i];bool equal=true;
                    while(j<n){
                        U y=a[j],q=oddPart(y);
                        if(q==1)break;
                        equal &= q==o;
                        v=max(v,y);++j;
                    }
                    if(v*(j-i)>ans)
                        ans=equal?histogram<false>(a+i,j-i,ans):core(a+i,j-i,ans);
                    i=j;
                }
                return ans;
            }
        }
    }
    U all=a[0],lim=mx/n;
    if(n>=32){
        for(int i=1;i<n && all>lim;++i)all=gcdx<true>(all,a[i],lim);
        mx=max(mx,all*n);
    }
    return core(a,n,mx);
}
static int slow(){
    int t=readu();
    while(t--){
        int n=readu();U mx=0,mn=UINT64_MAX;
        for(int i=0;i<n;++i){U x=a[i]=readu();mx=max(mx,x);mn=min(mn,x);}
        putu(solve(n,mx,mn));
    }
    return 0;
}
#ifdef __x86_64__
static inline void singleFast(){
    startToken();
    auto y=_mm_loadu_si128((const __m128i*)in);
    auto mask=unsigned(_mm_movemask_epi8(_mm_cmpgt_epi8(y,_mm_set1_epi8(32))));
    unsigned leng=countr_zero(~mask);
    if(leng>=16){putu(readLong());return;}
    auto q=in;in+=leng+1;
    while(leng>1 && *q=='0'){++q;--leng;}
    if(ob+sizeof(ob)-out<24)flush();
    uint64_t a,b;memcpy(&a,q,8);memcpy(&b,q+8,8);
    memcpy(out,&a,8);memcpy(out+8,&b,8);out+=leng;*out++='\n';
}
__attribute__((target("ssse3")))
static int fast(){
    for(int len=0;len<=16;++len)
        for(int i=0;i<16;++i)shuffles[len][i]=i<16-len?128:i-(16-len);
    int t=readfast();
    while(t--){
        int n;
        if(limit-in>=2 && in[0]=='1' && in[1]<=32)n=1,in+=2;
        else n=readfast();
        if(n==1){singleFast();continue;}
        U mx=0,mn=UINT64_MAX;
        for(int i=0;i<n;++i){U x=a[i]=readfast();mx=max(mx,x);mn=min(mn,x);}
        putu(solve(n,mx,mn));
    }
    return 0;
}
#endif
int main(){
    initRatios();
#if defined(__x86_64__) && !defined(MAGICAL_SCALAR)
    if(__builtin_cpu_supports("ssse3"))fast();else
#endif
    slow();
    flush();
}
