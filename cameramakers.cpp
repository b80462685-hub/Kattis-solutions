#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
using L=int64_t;using U=uint64_t;
constexpr int N=100005,Q=1024,B=32;
constexpr U S=1ull<<38,M=4*S-1;
int n,k,xx[N],yy[N],px[N],py[N],id[N],pc[N],from[N],to[N],gx[N],gy[N],nb[N][9],ns[N];
int dx[N],dy[N]; L dd[N];
U keys[N],aux[N],ev[2*N],sel[2*N];
int mx,my,shift,cells,pts;
L compBound[N];int cseen[N],cwalk[N];
L curU;
vector<int> tab;
vector<U> hkey;vector<int> hval;
bool dense,avx;
bool outlier[N],hot[N];
uint16_t sector[N],useSector=65535;
int anomalies;L cutR=0;
unsigned coarse[B];
double cm[16],sm[16],pcx[8],pcy[8];
int pure;bool avx512;
L exactPair=LLONG_MAX;
char input[2000048],*rd=input;
// Input has nonnegative integers only.
int readInt(){
    while(*rd<=' ')++rd;
    int x=0;do{x=x*10+*rd++-'0';}while(*rd>' ');
    return x;
}
L latticeLower=-1;
U spl(U x){
    x=(x|(x<<16))&0x0000ffff0000ffffULL;
    x=(x|(x<<8))&0x00ff00ff00ff00ffULL;
    x=(x|(x<<4))&0x0f0f0f0f0f0f0f0fULL;
    x=(x|(x<<2))&0x3333333333333333ULL;
    return (x|(x<<1))&0x5555555555555555ULL;
}
void radix(){
    U*a=keys,*b=aux;
    for(int s=17;s<57;s+=10){
        int bin[1024]={};
        for(int i=0;i<n;++i)++bin[(a[i]>>s)&1023];
        int q=0;for(int &x:bin){int t=x;x=q;q+=t;}
        for(int i=0;i<n;++i)b[bin[(a[i]>>s)&1023]++]=a[i];
        swap(a,b);
    }
}
U cellkey(int x,int y){return (U(x)<<20)|y;}
U hash64(U x){x^=x>>23;x*=0x9e3779b97f4a7c15ull;return x^(x>>32);}
int findc(int x,int y){
    if(x<0 || y<0 || x>mx || y>my)return -1;
    if(dense)return tab[x*(my+1)+y];
    U z=cellkey(x,y)+1,m=hkey.size()-1,i=hash64(z)&m;
    while(hkey[i] && hkey[i]!=z)i=(i+1)&m;
    return hkey[i]?hval[i]:-1;
}
void makegrid(L bound){
    U d=(2*bound+Q-1)/Q;
    shift=bit_width(bit_ceil(max<U>(1,d)))-1;
    curU=bound;cells=0;U last=~0ull;
    for(int i=0;i<n;++i){
        U z=keys[i]>>(17+2*shift);
        if(z!=last){
            from[cells]=i;
            gx[cells]=px[i]>>shift;gy[cells]=py[i]>>shift;
            last=z;++cells;
        }
        pc[i]=cells-1;to[cells-1]=i+1;
    }
    mx=my=0;for(int i=0;i<cells;++i){mx=max(mx,gx[i]);my=max(my,gy[i]);}
    dense=L(mx+1)*(my+1)<=max(300000,n*4);
    if(dense){
        tab.assign((mx+1)*(my+1),-1);
        for(int i=0;i<cells;++i)tab[gx[i]*(my+1)+gy[i]]=i;
    }else{
        int sz=bit_ceil(unsigned(cells*3));
        hkey.assign(sz,0);hval.resize(sz);
        for(int j=0;j<cells;++j){
            U z=cellkey(gx[j],gy[j])+1,i=hash64(z)&(sz-1);
            while(hkey[i])i=(i+1)&(sz-1);
            hkey[i]=z;hval[i]=j;
        }
    }
    for(int i=0;i<cells;++i){
        ns[i]=0;int x=gx[i],y=gy[i];
        for(int a=-1;a<=1;++a)for(int b=-1;b<=1;++b){
            if(k==2 && (a<0 || (!a && b<0)))continue;
            int z=findc(x+a,y+b);
            if(z>=0)nb[i][ns[i]++]=z;
        }
    }
}// Below the grid's build radius, a disk cannot join two cell components.
void comps(){
    if(k<8)return;
    fill_n(compBound,cells,0);
    fill_n(cseen,cells,0);
    for(int j=0;j<cells;++j)if(!cseen[j]){
        int sz=1,people=0,ct=0,who[205];L d=0;
        cwalk[0]=j;cseen[j]=1;
        for(int i=0;i<sz;++i){
            int c=cwalk[i],q=to[c]-from[c];
            people+=q;
            if(people<=k)for(int z=from[c];z<to[c];++z)who[ct++]=z;
            for(int t=0;t<ns[c];++t){
                int v=nb[c][t];
                if(!cseen[v])cseen[v]=1,cwalk[sz++]=v;
            }
        }
        if(people<k)d=LLONG_MAX;
        else if(people==k){
            for(int a=0;a<ct;++a)for(int b=0;b<a;++b){
                L x=L(px[who[a]])-px[who[b]],y=L(py[who[a]])-py[who[b]];
                d=max(d,x*x+y*y);
            }
        }
        for(int i=0;i<sz;++i)compBound[cwalk[i]]=d;
    }
}
void markHot(){
    if(latticeLower<0)return;
    fill_n(hot,cells,false);
    for(int p=0;p<n;++p)if(outlier[p]){
        int c=pc[p];
        for(int j=0;j<ns[c];++j)hot[nb[c][j]]=true;
    }
}

using C=array<long double,3>;
long double d2(C a,int j){long double x=a[0]-px[j],y=a[1]-py[j];return x*x+y*y;}
C diam(int a,int b){
    C z={(px[a]+px[b])*0.5L,(py[a]+py[b])*0.5L,0};
    z[2]=d2(z,a);return z;
}
C trio(int a,int b,int c){
    C r=diam(a,b),s=diam(a,c),t=diam(b,c);
    C out={0,0,1e50L};
    if(r[2]>=d2(r,c))out=r;
    if(s[2]>=d2(s,b) && s[2]<out[2])out=s;
    if(t[2]>=d2(t,a) && t[2]<out[2])out=t;
    if(out[2]<1e49L)return out;
    L x=L(px[b])-px[a],y=L(py[b])-py[a],u=L(px[c])-px[a],v=L(py[c])-py[a],den=2*(x*v-y*u);
    if(!den)return max({r,s,t},[](C a,C b){return a[2]<b[2];});
    L A=x*x+y*y,B=u*u+v*v;
    C z={px[a]+(A*v-B*y)/(long double)den,py[a]+(B*x-A*u)/(long double)den,0};
    z[2]=d2(z,a);return z;
}
mt19937 rng(392996911);
L warm(){
    int stride=max(1,k/4),st=0;
    L best=LLONG_MAX;
    for(int i=0;i+k<=n;i+=stride){
        int a=px[i],b=a,c=py[i],d=c;
        for(int j=i+1;j<i+k;++j){a=min(a,px[j]);b=max(b,px[j]);c=min(c,py[j]);d=max(d,py[j]);}
        L x=b-a,y=d-c,w=x*x+y*y;
        if(w<best)best=w,st=i;
    }
    if(k==2){exactPair=best;return ceil(sqrt((long double)best)*Q/2)+1;}
    int a[204];iota(a,a+k,st);shuffle(a,a+k,rng);
    C z={static_cast<long double>(px[a[0]]),static_cast<long double>(py[a[0]]),0};
    for(int i=1;i<k;++i)if(d2(z,a[i])>z[2]+1e-14L){
        z={static_cast<long double>(px[a[i]]),static_cast<long double>(py[a[i]]),0};
        for(int j=0;j<i;++j)if(d2(z,a[j])>z[2]+1e-14L){
            z=diam(a[i],a[j]);
            for(int w=0;w<j;++w)if(d2(z,a[w])>z[2]+1e-14L)z=trio(a[i],a[j],a[w]);
        }
    }
    long double ww=0;
    for(int j=st;j<st+k;++j)ww=max(ww,d2(z,j));
    return min((L)ceil(sqrt(ww)*Q)+1,(L)ceil(sqrt((long double)best)*Q/2)+1);
}
int gather(int p,L R){
    int c=pc[p],mx=px[p],my=py[p];L limit=4*R*R/(Q*Q);pts=0;
    for(int j=0;j<ns[c];++j){
        int v=nb[c][j],a=from[v],b=to[v];
        for(int i=a;i<b;++i){
            L x=px[i]-mx,y=py[i]-my,d=x*x+y*y;
            if(d && d<=limit){dx[pts]=x;dy[pts]=y;dd[pts++]=d;}
        }
    }
    return pts;
}
float cs[16],sn[16];uint16_t lmask[16];
bool filter2(L R);
__attribute__((target("avx2"))) bool filter2(L R){
    if(pts<k-1)return false;
    auto c0=_mm256_loadu_ps(cs),c1=_mm256_loadu_ps(cs+8),s0=_mm256_loadu_ps(sn),s1=_mm256_loadu_ps(sn+8);
    auto acc=_mm256_setzero_si256();
    auto lanes=_mm256_loadu_si256((__m256i*)lmask);
    float inv=float(Q)/(2*R);
    L limit=4*R*R/(Q*Q);
    for(int i=0;i<pts;++i)if(dd[i]<=limit){
        auto x=_mm256_set1_ps(dx[i]),y=_mm256_set1_ps(dy[i]);
        auto h=_mm256_set1_ps(dd[i]*inv-0.000002f*(abs(dx[i])+abs(dy[i])));
        auto a=_mm256_add_ps(_mm256_mul_ps(x,c0),_mm256_mul_ps(y,s0));
        auto b=_mm256_add_ps(_mm256_mul_ps(x,c1),_mm256_mul_ps(y,s1));
        unsigned m=_mm256_movemask_ps(_mm256_cmp_ps(a,h,_CMP_GE_OQ))|(_mm256_movemask_ps(_mm256_cmp_ps(b,h,_CMP_GE_OQ))<<8);
        if(!m){
            int z=int(atan2(double(dy[i]),double(dx[i]))*(8/acos(-1.0))+16)&15;
            m=(1u<<z)|(1u<<((z+1)&15))|(1u<<((z+15)&15));
        }else m|=(m>>1)|(m<<15);
        auto choose=_mm256_and_si256(lanes,_mm256_set1_epi16(m&useSector));
        auto no=_mm256_cmpeq_epi16(choose,_mm256_setzero_si256());
        acc=_mm256_sub_epi16(acc,_mm256_xor_si256(no,_mm256_set1_epi16(-1)));
        // At least one possible sector is enough; the exact sweep then handles the rest.
        if(_mm256_movemask_epi8(_mm256_cmpgt_epi16(acc,_mm256_set1_epi16(k-2))))return true;
    }
    return false;
}
inline U dir(double x,double y){
    bool u=signbit(x),v=signbit(y);
    double q=abs(y)/(abs(x)+abs(y));
    return U((2*v+((u^v)?2-q:q))*S+0.5)&M;
}
inline void putEvent(U u,U v,int&a,int *add,int *net,int &m){
    u=(u-1)&M;v=(v+1)&M;
    a+=u>v;
    ++add[u>>35];++net[u>>35];--net[v>>35];
    ev[m++]=u<<1;ev[m++]=v<<1|1;
}
__attribute__((target("avx2"),always_inline)) inline __m256d toDouble(__m256i a){
    auto magic=_mm256_set1_pd(4503599627370496.0);
    auto k=_mm256_castpd_si256(magic);
    auto hi=_mm256_srli_epi64(a,32);
    auto lo=_mm256_and_si256(a,_mm256_set1_epi64x(0xFFFFFFFFu));
    auto x=_mm256_sub_pd(_mm256_castsi256_pd(_mm256_or_si256(k,hi)),magic);
    auto y=_mm256_sub_pd(_mm256_castsi256_pd(_mm256_or_si256(k,lo)),magic);
    return _mm256_add_pd(_mm256_mul_pd(x,_mm256_set1_pd(4294967296.0)),y);
}
__attribute__((target("avx2"),always_inline)) inline __m256i dir4(__m256d x,__m256d y){
    auto sign=_mm256_set1_pd(-0.0),zero=_mm256_setzero_pd(),two=_mm256_set1_pd(2.0);
    auto a=_mm256_andnot_pd(sign,x),b=_mm256_andnot_pd(sign,y),xy=_mm256_xor_pd(x,y);
    auto q=_mm256_div_pd(b,_mm256_add_pd(a,b));
    auto z=_mm256_add_pd(_mm256_blendv_pd(zero,two,y),_mm256_blendv_pd(q,_mm256_sub_pd(two,q),xy));
    z=_mm256_add_pd(_mm256_mul_pd(z,_mm256_set1_pd(S)),_mm256_set1_pd(4503599627370496.0));
    return _mm256_and_si256(_mm256_castpd_si256(z),_mm256_set1_epi64x(M));
}
__attribute__((target("avx2"))) int makeEvents(L lim,int*add,int*net,int&base,int &m){
    int i=0;
    auto hi=_mm256_set1_epi64x(lim),zero=_mm256_setzero_si256();
    for(;i+4<=pts;i+=4){
        auto D=_mm256_loadu_si256((__m256i*)(dd+i));
        auto rr=_mm256_sub_epi64(hi,_mm256_slli_epi64(D,20));
        auto bad=_mm256_cmpgt_epi64(zero,rr);
        int bits=_mm256_movemask_pd(_mm256_castsi256_pd(bad))^15;
        if(!bits)continue;
        rr=_mm256_andnot_si256(bad,rr);
        auto x=_mm256_cvtepi32_pd(_mm_loadu_si128((__m128i*)(dx+i)));
        auto y=_mm256_cvtepi32_pd(_mm_loadu_si128((__m128i*)(dy+i)));
        auto d2=toDouble(D);
        if(pure){
            auto sgn=_mm256_set1_pd(-0.0);
            auto md=_mm256_add_pd(_mm256_andnot_pd(sgn,x),_mm256_andnot_pd(sgn,y));
            auto rhs=_mm256_sub_pd(_mm256_mul_pd(d2,_mm256_set1_pd(double(Q)/sqrt(double(lim)))),_mm256_mul_pd(md,_mm256_set1_pd(0.20001)));
            int m0=0;
            for(int j=0;j<pure;++j){
                auto t=_mm256_add_pd(_mm256_mul_pd(x,_mm256_set1_pd(pcx[j])),_mm256_mul_pd(y,_mm256_set1_pd(pcy[j])));
                m0|=_mm256_movemask_pd(_mm256_cmp_pd(t,rhs,_CMP_GE_OQ));
            }
            bits&=m0;if(!bits)continue;
        }
        auto d=_mm256_mul_pd(_mm256_sqrt_pd(d2),_mm256_set1_pd(Q));
        auto h=_mm256_sqrt_pd(toDouble(rr));
        auto a=_mm256_mul_pd(x,d),b=_mm256_mul_pd(y,d),u=_mm256_mul_pd(x,h),v=_mm256_mul_pd(y,h);
        alignas(32) U aa[4],bb[4];
        _mm256_store_si256((__m256i*)aa,dir4(_mm256_add_pd(a,v),_mm256_sub_pd(b,u)));
        _mm256_store_si256((__m256i*)bb,dir4(_mm256_sub_pd(a,v),_mm256_add_pd(b,u)));
        if(bits==15)for(int j=0;j<4;++j)putEvent(aa[j],bb[j],base,add,net,m);
        else for(int j=0;j<4;++j)if(bits>>j&1)putEvent(aa[j],bb[j],base,add,net,m);
    }
    return i;
}
#define V8 __attribute__((target("avx512f,avx512dq"),always_inline)) inline
V8 __m512i dir8(__m512d x,__m512d y){
    auto sign=_mm512_set1_pd(-0.0),zero=_mm512_setzero_pd(),two=_mm512_set1_pd(2.0);
    auto a=_mm512_andnot_pd(sign,x),b=_mm512_andnot_pd(sign,y),xy=_mm512_xor_pd(x,y);
    auto q=_mm512_div_pd(b,_mm512_add_pd(a,b));
    auto p=_mm512_movepi64_mask(_mm512_castpd_si512(y));
    auto r=_mm512_movepi64_mask(_mm512_castpd_si512(xy));
    auto z=_mm512_add_pd(_mm512_mask_blend_pd(p,zero,two),_mm512_mask_blend_pd(r,q,_mm512_sub_pd(two,q)));
    return _mm512_and_si512(_mm512_cvtpd_epu64(_mm512_mul_pd(z,_mm512_set1_pd(S))),_mm512_set1_epi64(M));
}
__attribute__((target("avx512f,avx512dq"))) int makeEvents8(L lim,int*add,int*net,int&base,int &m){
    int i=0;
    auto hi=_mm512_set1_epi64(lim),zero=_mm512_setzero_si512();
    auto sc=_mm512_set1_pd(double(Q)/sqrt(double(lim)));
    for(;i+8<=pts;i+=8){
        auto D=_mm512_loadu_si512(dd+i);
        auto rr=_mm512_sub_epi64(hi,_mm512_slli_epi64(D,20));
        auto bits=_mm512_cmpge_epi64_mask(rr,zero);
        if(!bits)continue;
        auto x=_mm512_cvtepi32_pd(_mm256_loadu_si256((__m256i*)(dx+i)));
        auto y=_mm512_cvtepi32_pd(_mm256_loadu_si256((__m256i*)(dy+i)));
        auto d2=_mm512_cvtepi64_pd(D);
        if(pure){
            auto sgn=_mm512_set1_pd(-0.0);
            auto md=_mm512_add_pd(_mm512_andnot_pd(sgn,x),_mm512_andnot_pd(sgn,y));
            auto rhs=_mm512_sub_pd(_mm512_mul_pd(d2,sc),_mm512_mul_pd(md,_mm512_set1_pd(0.20001)));
            int r=0;
            for(int j=0;j<pure;++j){
                auto z=_mm512_add_pd(_mm512_mul_pd(x,_mm512_set1_pd(pcx[j])),_mm512_mul_pd(y,_mm512_set1_pd(pcy[j])));
                r|=_mm512_cmp_pd_mask(z,rhs,_CMP_GE_OQ);
            }
            bits&=r;if(!bits)continue;
        }
        auto d=_mm512_mul_pd(_mm512_sqrt_pd(d2),_mm512_set1_pd(Q));
        auto h=_mm512_sqrt_pd(_mm512_cvtepi64_pd(_mm512_maskz_mov_epi64(bits,rr)));
        auto a=_mm512_mul_pd(x,d),b=_mm512_mul_pd(y,d),u=_mm512_mul_pd(x,h),v=_mm512_mul_pd(y,h);
        alignas(64) U aa[8],bb[8];
        _mm512_store_si512(aa,dir8(_mm512_add_pd(a,v),_mm512_sub_pd(b,u)));
        _mm512_store_si512(bb,dir8(_mm512_sub_pd(a,v),_mm512_add_pd(b,u)));
        if(bits==255)for(int j=0;j<8;++j)putEvent(aa[j],bb[j],base,add,net,m);
        else for(int j=0;j<8;++j)if(bits>>j&1)putEvent(aa[j],bb[j],base,add,net,m);
    }
    return i;
}
// Angle intervals are rounded outwards; a positive answer certifies R+1 tick.
bool decide(L R){
    if(avx && k<=50 && !filter2(R))return false;
    int m=0,base=1;
    int add[B]={},net[B]={},lo[B],up[B],pos[B];
    L lim=4*R*R;
    pure=0;
    if(__builtin_popcount(useSector)<=5)for(unsigned b=useSector;b;b&=b-1){
        int j=__builtin_ctz(b);pcx[pure]=cm[j];pcy[pure++]=sm[j];
    }
    int st=(avx && pts>=16)?(avx512?makeEvents8(lim,add,net,base,m):makeEvents(lim,add,net,base,m)):0;
    for(int i=st;i<pts;++i){
        L rr=lim-dd[i]*Q*Q;
        if(rr<0)continue;
        double d=sqrt(double(dd[i]))*Q,h=sqrt(double(rr));
        double a=dx[i]*d,b=dy[i]*d,x=dx[i]*h,y=dy[i]*h;
        putEvent(dir(a+y,b-x),dir(a-y,b+x),base,add,net,m);
    }
    if(base>=k && (useSector&coarse[0]))return true;
    if(m<2*(k-1))return false;
    int sz=0;
    for(int i=0;i<B;++i){
        if((useSector&coarse[i]) && base+net[i]>=k)return true;
        lo[i]=base;
        if((useSector&coarse[i]) && base+add[i]>=k){pos[i]=up[i]=sz;sz+=2*add[i]-net[i];}
        else pos[i]=-1;
        base+=net[i];
    }
    if(!sz)return false;
    if(sz>=m/2){
        sort(ev,ev+m);
        for(int i=0;i<m;++i){base+=(ev[i]&1)?-1:1;if(base>=k)return true;}
    }else{
        for(int j=0;j<m;++j){int i=ev[j]>>36;if(pos[i]>=0)sel[pos[i]++]=ev[j];}
        for(int i=0;i<B;++i)if(pos[i]>=0){
            sort(sel+up[i],sel+pos[i]);int s=lo[i];
            for(int j=up[i];j<pos[i];++j){s+=(sel[j]&1)?-1:1;if(s>=k)return true;}
        }
    }
    return false;
}
unsigned char seen[1000002];int freq[1000002];
int stepMode(const int *a){
    int lo=*min_element(a,a+n),hi=*max_element(a,a+n);
    if(lo==hi)return 0;
    memset(seen+lo,0,hi+1-lo);fill_n(freq,hi+1-lo,0);
    for(int i=0;i<n;++i)seen[a[i]]=1;
    int pre=lo,best=1;
    for(int i=lo+1;i<=hi;++i)if(seen[i]){
        int d=i-pre;
        if(++freq[d]>freq[best])best=d;
        pre=i;
    }
    return best;
}
int offset(const int *a,int d){
    if(d==1)return 0;
    fill_n(freq,d,0);int off=0;
    for(int i=0;i<n;++i){int u=a[i]%d;if(++freq[u]>freq[off])off=u;}
    return off;
}
bool present(int x,int y){
    if(x<0 || y<0 || x>1000000 || y>1000000)return false;
    U z=((spl(x)<<1)|spl(y))<<17;
    auto u=lower_bound(keys,keys+n,z);
    return u!=keys+n && *u>>17==z>>17;
}
L lattice(L R){
    if(n>2000){
        int u[384],v[384];L a=0,b=0;
        for(int i=0;i<384;++i){int j=rng()%n;u[i]=px[j];v[i]=py[j];a=gcd(a,L(u[i])-px[0]);b=gcd(b,L(v[i])-py[0]);}
        if(a<=1 || b<=1){
            sort(u,u+384);sort(v,v+384);
            int c=0,d=0;
            for(int i=1;i<384;++i){c+=u[i]==u[i-1];d+=v[i]==v[i-1];}
            if(c<8 && d<8)return R;
        }
    }
    int A=stepMode(px),B=stepMode(py);
    if(!A || !B)return R;
    int ra=(2*R/Q)/A,rb=(2*R/Q)/B;
    if(L(2*ra+1)*(2*rb+1)>30000)return R;
    int a=offset(px,A),b=offset(py,B);
    anomalies=0;
    for(int i=0;i<n;++i){outlier[i]=px[i]%A!=a || py[i]%B!=b;anomalies+=outlier[i];}
    if(anomalies>n/10)return R;
    pts=0;L lim=4*R*R/(Q*Q);
    for(int i=-ra;i<=ra;++i)for(int j=-rb;j<=rb;++j){
        L x=L(i)*A,y=L(j)*B,z=x*x+y*y;
        if(z && z<=lim){dx[pts]=x;dy[pts]=y;dd[pts++]=z;}
    }
    if(!decide(R)){latticeLower=R;return R;}
    L l=0,h=R+1;
    while(h-l>2){
        L z=(l+h)/2;
        if(decide(z))h=z+1;
        else l=z;
    }
    latticeLower=l;
    if(h>=R)return R;
    int na=(h+L(Q)*A-1)/(L(Q)*A)+1,nb=(h+L(Q)*B-1)/(L(Q)*B)+1;
    for(int m=0;m<36;++m){
        int p=rng()%n;bool ok=!outlier[p];
        for(int i=-na;i<=na && ok;++i)for(int j=-nb;j<=nb;++j){
            if(!present(px[p]+i*A,py[p]+j*B)){ok=false;break;}
        }
        if(ok)return h;
    }
    return R;
}
vector<int> pre2,rowpre,region;
// Count points whose tiles can intersect a disk with center in each tile.
bool screen(L R){
    int lo=*min_element(px,px+n),hi=*max_element(px,px+n);
    int bot=*min_element(py,py+n),top=*max_element(py,py+n);
    int s=max<L>(1,R/Q/(k<40?3:26));
    int r=R/(L(Q)*s)+1;
    lo-=r*s;bot-=r*s;
    int w=(hi-lo)/s+1+r,h=(top-bot)/s+1+r;
    if(L(w)*h>1200000)return false;
    int W=w+1,sz=(h+1)*W;
    pre2.assign(sz,0);rowpre.resize(sz);region.assign(sz,0);
    vector<int> reach(r+1);
    for(int y=0;y<=r;++y){
        L d=L(max(0,y-1))*s*Q,a=(R*R-d*d)/(Q*Q);
        if(d>R){reach[y]=-1;continue;}
        L z=sqrt(double(a));
        while((z+1)*(z+1)<=a)++z;
        while(z*z>a)--z;
        reach[y]=z/s+1;
    }
    for(int i=0;i<n;++i)++pre2[((py[i]-bot)/s+1)*W+((px[i]-lo)/s+1)];
    for(int y=0;y<h;++y){
        int c=(y+1)*W,z=0;
        rowpre[c]=0;
        for(int x=1;x<=w;++x){z+=pre2[c+x];rowpre[c+x]=z;pre2[c+x]=pre2[c+x-W]+z;}
    }
    vector<pair<int,int>> warm;
    for(int y=0;y<h;++y){
        int l=max(0,y-r),u=min(h,y+r+1),up=u*W,low=l*W;
        for(int x=0;x<w;++x){
            int a=max(0,x-r),b=min(w,x+r+1);
            if(pre2[up+b]-pre2[up+a]-pre2[low+b]+pre2[low+a]<k)continue;
            int c=0;
            for(int j=l;j<u;++j){
                int f=reach[abs(j-y)];
                if(f<0)continue;
                int q=(j+1)*W;
                c+=rowpre[q+min(w,x+f+1)]-rowpre[q+max(0,x-f)];
                if(c>=k)break;
            }
            if(c<k)continue;
            warm.emplace_back(x,y);
        }
    }
    if(warm.empty()){fill_n(sector,n,0);cutR=0;return true;}
    // A center of a below-incumbent disk is in a hot tile. A boundary anchor
    // must also lie in the appropriate annulus of that tile.
    cutR=R*97/100;
    vector<tuple<int,int,unsigned>> of;
    double tau=2*acos(-1.0),e=sqrt(2.0)*s*Q/cutR;
    double da=e<1?asin(e)+1e-8:tau;
    for(int y=-r;y<=r;++y)for(int x=-r;x<=r;++x){
        L A=L(max(0,abs(x)-1))*s*Q,B=L(max(0,abs(y)-1))*s*Q;
        L C=L(abs(x)+1)*s*Q,D=L(abs(y)+1)*s*Q;
        if(A*A+B*B>R*R || C*C+D*D<cutR*cutR)continue;
        double a=atan2(double(y),double(x));
        int l=floor((a-da)*(16/tau)),u=floor((a+da)*(16/tau));
        unsigned m=0;for(int j=l;j<=u;++j)m|=1u<<(j&15);
        of.push_back({x,y,m});
    }
    if(L(of.size())*warm.size()<=3000000){
        for(auto [x,y]:warm)for(auto [a,b,m]:of){
            int u=x-a,v=y-b;
            if((unsigned)u<(unsigned)w && (unsigned)v<(unsigned)h)region[v*W+u]|=m;
        }
        for(int i=0;i<n;++i)sector[i]=region[((py[i]-bot)/s)*W+(px[i]-lo)/s];
    }else{
        cutR=0;
        for(auto [x,y]:warm){
            int a=max(0,x-r),b=min(w,x+r+1),l=max(0,y-r),u=min(h,y+r+1);
            ++region[l*W+a];--region[u*W+a];--region[l*W+b];++region[u*W+b];
        }
        for(int y=0;y<h;++y){
            int q=y*W,z=0;
            for(int x=0;x<w;++x){z+=region[q+x];region[q+x]=(y?region[q+x-W]:0)+z;}
        }
        for(int i=0;i<n;++i)sector[i]=region[((py[i]-bot)/s)*W+(px[i]-lo)/s]?65535:0;
    }
    return true;
}
using Box=array<L,4>;
inline L pgap(L x,L a,L b){return max({L(0),a-x,x-b});}
inline L minD(L x,L y,Box z){
    L a=pgap(x,z[0],z[1]),b=pgap(y,z[2],z[3]);return a*a+b*b;
}
inline pair<Box,Box> splitBox(Box q){
    Box b=q;
    if(q[1]-q[0]>=q[3]-q[2]){L m=(q[0]+q[1])/2;b[0]=m;q[1]=m;}
    else{L m=(q[2]+q[3])/2;b[2]=m;q[3]=m;}
    return {q,b};
}
bool fitAxis(const int* arr,int& start,int&step,int&num,int&error){
    int lo=*min_element(arr,arr+n),hi=*max_element(arr,arr+n);
    memset(seen+lo,0,hi+1-lo);
    for(int i=0;i<n;++i)seen[arr[i]]=1;
    int a=lo,b=lo;
    vector<int> knots;
    for(int i=lo+1;i<=hi;++i)if(seen[i]){
        if(i-b>8){knots.push_back((a+b)/2);a=i;}
        b=i;if(b-a>8)return false;
    }
    knots.push_back((a+b)/2);
    num=knots.size();if(num<3)return false;
    start=knots[0];step=(knots.back()-start+(num-1)/2)/(num-1);
    if(step<32)return false;
    error=0;
    for(int i=0;i<n;++i){
        int j=(arr[i]-start+step/2)/step;
        if(j<0||j>=num)return false;
        int e=abs(arr[i]-start-j*step);
        if(e>4)return false;
        error=max(error,e);
    }
    return true;
}
L xxq[N],yyq[N];
int pwork[40][300];
int pbudget;
bool localBox(Box q,const int* a,int m,L lim,int depth){
    if(--pbudget<0)return false;
    int* b=pwork[depth];int u=0,v=0;
    L x=(q[0]+q[1])/2,y=(q[2]+q[3])/2;
    for(int i=0;i<m;++i){
        int j=a[i];
        if(minD(xxq[j],yyq[j],q)<=lim){
            b[u++]=j;L d=xxq[j]-x,e=yyq[j]-y;
            v+=d*d+e*e<=lim;
            if(v>=k)return true;
        }
    }
    if(u<k)return false;
    if(q[1]-q[0]<=1 && q[3]-q[2]<=1)return true;
    auto [s,t]=splitBox(q);
    return localBox(s,b,u,lim,depth+1) || localBox(t,b,u,lim,depth+1);
}
L skew(L R){
    int gy=stepMode(py);
    if(gy<8)return R;
    int bot=*min_element(py,py+n),a=-1,b=-1;
    for(int i=0;i<n;++i){if(py[i]==bot)a=i;if(py[i]==bot+gy)b=i;}
    if(a<0||b<0)return R;
    L g=0;int x=px[a];
    for(int i=0;i<n;++i)if(py[i]==bot)g=gcd(g,L(px[i])-x);
    if(g<8)return R;
    int h=(px[b]-x)%g;
    if(h>g/2)h-=g;if(h<-g/2)h+=g;
    if(!h)return R;
    for(int i=0;i<n;++i){
        L y=py[i]-bot;
        if(y%gy || (px[i]-x-(y/gy)*h)%g)return R;
    }
    int ra=(2*R/Q)/gy,rb=(2*R/Q+ra*abs(h))/g;
    if(L(2*ra+1)*(2*rb+1)>30000)return R;
    pts=0;L lim=4*R*R/(Q*Q);
    for(int j=-ra;j<=ra;++j)for(int i=-rb;i<=rb;++i){
        L x=i*g+L(j)*h,y=L(j)*gy,z=x*x+y*y;
        if(z && z<=lim){dx[pts]=x;dy[pts]=y;dd[pts++]=z;}
    }
    if(!decide(R)){
        latticeLower=R;anomalies=0;fill_n(outlier,n,false);return R;
    }
    L l=0,u=R+1;
    while(u-l>2){L r=(u+l)/2;if(decide(r))u=r+1;else l=r;}
    int b0=(u+L(Q)*gy-1)/(L(Q)*gy)+1;
    int a0=(u+L(Q)*g-1)/(L(Q)*g)+(L(b0)*abs(h)+g-1)/g+1;
    for(int j=0;j<32;++j){
        int p=rng()%n;bool ok=true;
        for(int b=-b0;b<=b0 && ok;++b)for(int a=-a0;a<=a0;++a){
            if(!present(px[p]+a*g+L(b)*h,py[p]+b*gy)){ok=false;break;}
        }
        if(ok){latticeLower=l;anomalies=0;fill_n(outlier,n,false);return min(R,u);}
    }
    return R;
}
// Search in a fundamental domain of jitter boxes before checking actual
// translations of the surviving center regions.
bool periodic(L &R){
    if(n<1000 || k<8)return false;
    int ax,ay,gx,gy,W,H,ex,ey;
    if(!fitAxis(px,ax,gx,W,ex) || !fitAxis(py,ay,gy,H,ey) || L(W)*H<n || L(W)*H>2*n || (!ex && !ey))return false;
    vector<int> map(W*H,-1);
    L X=L(gx)*Q,Y=L(gy)*Q;
    for(int p=0;p<n;++p){
        int i=(px[p]-ax+gx/2)/gx,j=(py[p]-ay+gy/2)/gy;
        int t=i*H+j;
        if(map[t]>=0)return false;
        map[t]=p;xxq[p]=(L(px[p])-ax)*Q;yyq[p]=(L(py[p])-ay)*Q;
    }
        int u=(R+ex*Q)/X+2,v=(R+ey*Q)/Y+2;
    if(L(2*u+1)*(2*v+1)>20000 || L(W+2*u)*(H+2*v)>L(n)*2)return false;
    vector<pair<int,int>> cells;
    for(int i=-u;i<=u;++i)for(int j=-v;j<=v;++j)cells.push_back({i,j});
    vector<vector<int>> inc;
    vector<Box> boxes;
    int nodes=0;
    L lim=(R-3)*(R-3),gran=Q*max(4,ex+ey+2);
    auto rec=[&](auto &f,Box box,const vector<int>& a)->bool{
        if(++nodes>2500 || boxes.size()>48)return false;
        vector<int>b;b.reserve(a.size());
        for(int i:a){
            auto [x,y]=cells[i];
            L dx=max(L(0),pgap(x*X,box[0],box[1])-ex*Q);
            L dy=max(L(0),pgap(y*Y,box[2],box[3])-ey*Q);
            if(dx*dx+dy*dy<=lim)b.push_back(i);
        }
        if((int)b.size()<k)return true;
        if(box[1]-box[0]<=gran && box[3]-box[2]<=gran){
            if(b.size()>size_t(k+12))return false;
            sort(b.begin(),b.end(),[&](int a,int r){
                auto [x,y]=cells[a];auto [u,v]=cells[r];
                return minD(x*X,y*Y,box)>minD(u*X,v*Y,box);
            });
            boxes.push_back(box);inc.push_back(move(b));return true;
        }
        auto [p,q]=splitBox(box);
        return f(f,p,b) && f(f,q,b);
    };
    vector<int> all(cells.size());iota(all.begin(),all.end(),0);
    if(!rec(rec,{0,X,0,Y},all))return false;
    if(boxes.empty())return true;
    // Translations that are within the expanded lattice rectangle, including edges.
    for(int b=0;b<(int)boxes.size();++b){
        auto box=boxes[b];auto &lst=inc[b];int P=lst.size();
        int minX=0,maxX=0,minY=0,maxY=0;
        for(int c:lst){auto [x,y]=cells[c];minX=min(minX,x);maxX=max(maxX,x);minY=min(minY,y);maxY=max(maxY,y);}
        for(int i=-maxX;i<W-minX;++i)for(int j=-maxY;j<H-minY;++j){
            Box z={box[0]+i*X,box[1]+i*X,box[2]+j*Y,box[3]+j*Y};
            L r=R-3,lim=r*r;
            int a[240],m=0,miss=P-k;
            bool mid=(i+minX>=0 && i+maxX<W && j+minY>=0 && j+maxY<H);
            for(int q:lst){
                auto [x,y]=cells[q];x+=i;y+=j;
                if(mid || ((unsigned)x<(unsigned)W && (unsigned)y<(unsigned)H)){
                    int p=map[x*H+y];
                    if(p>=0 && minD(xxq[p],yyq[p],z)<=lim){a[m++]=p;continue;}
                }
                if(--miss<0)break;
            }
            if(m<k)continue;
            pbudget=1500;
            if(!localBox(z,a,m,lim,0)){if(pbudget<0)return false;continue;}
            L l=0,h=R-1;
            while(h-l>4){
                L r=(h+l)/2;
                pbudget=1500;
                if(localBox(z,a,m,r*r,0))h=r+2;
                else if(pbudget<0)return false;
                else l=r;
            }
            R=h;
        }
    }
    return true;
}
bool collinear(){
    L x=L(xx[1])-xx[0],y=L(yy[1])-yy[0];
    for(int i=2;i<n;++i)if(x*(yy[i]-yy[0])!=y*(xx[i]-xx[0]))return false;
    if(x)sort(xx,xx+n);else sort(yy,yy+n);
    auto a=x?xx:yy;
    int z=1000001;
    for(int i=k-1;i<n;++i)z=min(z,a[i]-a[i-k+1]);
    long double q=x?abs(x):abs(y);
    cout<<fixed<<setprecision(7)<<z*hypotl(x,y)/(2*q)<<'\n';
    return true;
}
int main(){
    fread(input,1,sizeof input,stdin);
    n=readInt();k=readInt();
    for(int i=0;i<n;++i){xx[i]=readInt();yy[i]=readInt();keys[i]=(((spl(xx[i])<<1)|spl(yy[i]))<<17)|i;}
    if(collinear())return 0;
    radix();
    for(int i=0;i<n;++i){int v=keys[i]&131071;px[i]=xx[v];py[i]=yy[v];id[i]=i;}
    L R=warm();
    if(k==2){
        if(exactPair==1){cout<<"0.5000000\n";return 0;}
        makegrid(R);
        L best=exactPair;
        for(int c=0;c<cells && best>1;++c)for(int j=0;j<ns[c];++j){
            int v=nb[c][j];
            for(int a=from[c];a<to[c];++a){
                for(int b=v==c?a+1:from[v];b<to[v];++b){
                    L x=px[a]-px[b],y=py[a]-py[b],d=x*x+y*y;
                    best=min(best,d);
                }
            }
        }
        cout<<fixed<<setprecision(7)<<sqrt((long double)best)/2<<'\n';return 0;
    }
#ifndef SCALAR_TEST
    avx=__builtin_cpu_supports("avx2");
#ifndef AVX2_TEST
    avx512=__builtin_cpu_supports("avx512f")&&__builtin_cpu_supports("avx512dq");
#endif
#endif
    for(int j=0;j<16;++j){
        double x=acos(-1.0)*j/8;
        cs[j]=cos(x);sn[j]=sin(x);lmask[j]=1<<j;
        cm[j]=cos(x+acos(-1.0)/16);sm[j]=sin(x+acos(-1.0)/16);
    }
    for(int j=0;j<16;++j){
        double u=acos(-1.0)*j/8,v=acos(-1.0)*(j+1)/8;
        U a=dir(cos(u),sin(u)),b=(j==15?M:dir(cos(v),sin(v)));
        int l=a>>35,r=b>>35;
        for(int t=l;t<=r;++t)coarse[t]|=1u<<j;
        coarse[(l+B-1)%B]|=1u<<j;coarse[(r+1)%B]|=1u<<j;
    }
    R=lattice(R);
    if(latticeLower>=0 && latticeLower<R-2)R=skew(R);
    if(latticeLower>=R-2 && !anomalies){cout<<fixed<<setprecision(7)<<double(R)/Q<<'\n';return 0;}
    makegrid(R);comps();markHot();
    shuffle(id,id+n,rng);
    bool screened=false;int probes=min(320,n/25),passed=0,retries=0;L last=0;
    int pv=0;
    for(int p:span(id,n)){
        if(++pv==17 && periodic(R))break;
        if(k>=12 && passed++==probes && latticeLower<R-2){screened=screen(R-2);last=R;}
        useSector=(screened && R-2>=cutR)?sector[p]:65535;
        if(!useSector)continue;
        if(latticeLower>=R-2 && !hot[pc[p]])continue;
        if(compBound[pc[p]]>4*(R-2)*(R-2)/(Q*Q))continue;
        if(gather(p,R)<k-1 || !decide(R-2))continue;
        L l=0,h=R-1;
        while(h-l>2){
            L z=(l+h)/2;
            useSector=(screened && z>=cutR)?sector[p]:65535;
            if(decide(z))h=z+1;
            else l=z;
        }
        R=h;
        if(4*R<curU){makegrid(R);comps();markHot();}
        if(screened && R-2<cutR && retries++<2){screened=screen(R-2);last=R;}
        if(!screened && passed>probes && R*10<last*9 && retries++<2){screened=screen(R-2);last=R;}
    }
    cout<<fixed<<setprecision(7)<<double(R)/Q<<'\n';
}
