#include <bits/stdc++.h>
#include <immintrin.h>
#define INIT16
#define BASEPARSE
using namespace std;
using U=uint64_t;
using I64=int64_t;
constexpr int MAX=1024, INF=1<<27;
static int16_t c[MAX][MAX];
static int price[MAX],assignRow[MAX],assignCol[MAX],mx[MAX];
static char in[17500100],*ip=in;
int rows,cols,customers,gifts;
bool transpose;

__attribute__((always_inline)) inline unsigned num(){
    while(*ip<=' ')++ip;
    U a;memcpy(&a,ip,8);
    if constexpr(endian::native==endian::little){
        unsigned n=countr_zero((~a)&0x1010101010101010ull)/8;
        ip+=n+1;
        a=(a<<((8-n)*8))&0x0f0f0f0f0f0f0f0full;
        a=(a*10+(a>>8))&0x00ff00ff00ff00ffull;
        a=(a*100+(a>>16))&0x0000ffff0000ffffull;
        return uint32_t(a*10000+(a>>32));
    }else{
        unsigned a=0;
        while(*ip>='0'&&*ip<='9')a=a*10+(*ip++-'0');
        return a;
    }
}
inline unsigned decode4(unsigned a){
    a&=0x0f0f0f0fu;
    a=(a*10+(a>>8))&0x00ff00ffu;
    return uint16_t(a*100+(a>>16));
}
template<bool Five> __attribute__((always_inline)) inline unsigned smallNum(){
    if constexpr(endian::native!=endian::little)return num();
    while(*ip<=' ')++ip;
    if constexpr(Five){
        U a;memcpy(&a,ip,8);
        unsigned n=countr_zero((~a)&0x1010101010101010ull)/8;
        ip+=n+1;
        if(n==5)return decode4(unsigned(a))*10+((a>>32)&15u);
        return decode4(unsigned(a)<<((4-n)*8));
    }else{
        unsigned a;memcpy(&a,ip,4);
        unsigned n=countr_zero((~a)&0x10101010u)/8;
        ip+=n+1;
        return decode4(a<<((4-n)*8));
    }
}
inline void store(int i,int j,int p){
    if(transpose)swap(i,j);
    --i;--j;
    c[i][j]=-p;
    mx[i]=max(mx[i],p);
}
void parseScalar(int k){
    for(int q=0;q<k;++q){int i=smallNum<false>(),j=smallNum<false>(),p=smallNum<true>();store(i,j,p);}
}
void parseSSE2(int k){
    auto ws=_mm_set1_epi8(' '),nl=_mm_set1_epi8('\n');
    for(int q=0;q<k;++q){
        while(*ip<=' ')++ip;
        auto raw=_mm_loadu_si128((const __m128i*)ip);
        unsigned space=_mm_movemask_epi8(_mm_cmpeq_epi8(raw,ws));
        unsigned ending=_mm_movemask_epi8(_mm_cmpeq_epi8(raw,nl));
        unsigned a=countr_zero(space),b=countr_zero(space&(space-1)),e=countr_zero(ending);
        unsigned u=a,v=b-a-1,w=e-b-1;
        if(!u||u>4||!v||v>4||!w||w>5||e>=16||ip[e-1]=='\r'){
            int i=smallNum<false>(),j=smallNum<false>(),p=smallNum<true>();store(i,j,p);continue;
        }
        unsigned j,p;
        memcpy(&j,ip+a+1,4);memcpy(&p,ip+b+1,4);
        unsigned i=unsigned(_mm_cvtsi128_si32(raw));
        i=decode4(i<<((4-u)*8));
        j=decode4(j<<((4-v)*8));
        p=w==5?decode4(p)*10+(ip[b+5]-'0'):decode4(p<<((4-w)*8));
        store(i,j,p);
        ip+=e+1;
    }
}
constexpr auto masks=[]{
    array<array<unsigned char,16>,160> tab{};
    for(int a=1;a<=4;++a)for(int b=1;b<=4;++b)for(int cc=1;cc<=5;++cc){
        auto& m=tab[(a-1)*25+(b-1)*5+cc-1];
        for(auto& d:m)d=128;
        for(int i=0;i<a;++i)m[4-a+i]=i;
        for(int i=0;i<b;++i)m[8-b+i]=a+1+i;
        for(int i=0;i<cc;++i)m[16-cc+i]=a+b+2+i;
    }
    return tab;
}();
__attribute__((target("ssse3,bmi")))
void parseNative(int k){
    auto ws=_mm_set1_epi8(' '),nl=_mm_set1_epi8('\n'),base=_mm_set1_epi8(15);
    auto ten=_mm_setr_epi8(10,1,10,1,10,1,10,1,10,1,10,1,10,1,10,1);
    auto hun=_mm_setr_epi16(100,1,100,1,100,1,100,1);
    for(int q=0;q<k;++q){
        while(*ip<=' ')++ip;
        auto raw=_mm_loadu_si128((const __m128i*)ip);
        unsigned space=_mm_movemask_epi8(_mm_cmpeq_epi8(raw,ws));
        unsigned ending=_mm_movemask_epi8(_mm_cmpeq_epi8(raw,nl));
        unsigned a=_tzcnt_u32(space),b=_tzcnt_u32(space&(space-1)),e=_tzcnt_u32(ending);
        unsigned u=a,v=b-a-1,w=e-b-1;
        if(!u||u>4||!v||v>4||!w||w>5||e>=16||ip[e-1]=='\r'){
            int i=num(),j=num(),p=num();store(i,j,p);continue;
        }
        auto mask=_mm_loadu_si128((const __m128i*)masks[(u-1)*25+(v-1)*5+w-1].data());
        auto val=_mm_shuffle_epi8(_mm_and_si128(raw,base),mask);
        auto val2=_mm_maddubs_epi16(val,ten);
        auto val4=_mm_madd_epi16(val2,hun);
        alignas(16) int d[4];
        _mm_store_si128((__m128i*)d,val4);
        store(d[0],d[1],d[2]*10000+d[3]);
        ip+=e+1;
    }
}

int tryOrdered(int k){
    if(k!=customers*gifts||k<4000||endian::native!=endian::little)return k;
    U tag[MAX]={};
    unsigned bytes[MAX]{};
    for(int t=1;t<=cols;++t){
        char txt[8];
        auto res=to_chars(txt,txt+8,t);
        *res.ptr++=' ';
        unsigned z=res.ptr-txt;
        memcpy(tag+t,txt,z);bytes[t]=z;
    }
    int done=0;
    for(int i=1;i<=customers;++i)for(int j=1;j<=gifts;++j){
        unsigned x=bytes[i],y=bytes[j];
        unsigned z=x+y;
        U present;
        memcpy(&present,ip,8);
        if(z<=8){
            U mask=~U(0)>>(64-z*8);
            U need=tag[i]|(tag[j]<<(x*8));
            if((present&mask)!=need)return k-done;
        }else{
            U first=0,second=0;
            memcpy(&first,ip,x);memcpy(&second,ip+x,y);
            if((first&(~U(0)>>(64-x*8)))!=tag[i]||
               (second&(~U(0)>>(64-y*8)))!=tag[j])return k-done;
        }
        ip+=z;int p=smallNum<true>();store(i,j,p);++done;
    }
    return 0;
}

bool monotone(const int* ir,const int* jc,int kind){
    // kind = 1 for increasing optimal matching, -1 for decreasing.
    for(int i=1;i<rows;++i){
        auto x=c[ir[i-1]],y=c[ir[i]];
        for(int j=1;j<cols;++j){
            int a=jc[j-1],b=jc[j];
            if(kind*((int)x[a]+y[b]-x[b]-y[a])>0)return false;
        }
    }
    return true;
}
void monotoneSolve(const int* ir,const int* jc,int sign){
    if(rows==cols){
        for(int i=0;i<rows;++i)assignRow[ir[i]]=jc[sign>0?i:cols-1-i];
        return;
    }
    static int dp[MAX+1],dpNext[MAX+1];
    static unsigned char chosen[MAX][MAX+1];
    fill(dp,dp+cols+1,0);
    for(int i=0;i<rows;++i){
        dpNext[0]=INF;
        auto r=c[ir[i]];
        for(int j=1;j<=cols;++j){
            int z=dp[j-1]==INF?INF:dp[j-1]+r[jc[sign>0?j-1:cols-j]];
            bool yes=z<dpNext[j-1];
            chosen[i][j]=yes;
            dpNext[j]=yes?z:dpNext[j-1];
        }
        copy(dpNext,dpNext+cols+1,dp);
    }
    for(int i=rows-1,j=cols;i>=0;--i){
        while(!chosen[i][j])--j;
        assignRow[ir[i]]=jc[sign>0?j-1:cols-j];--j;
    }
}

bool detectOrderedMonge(){
    int ir[MAX],jc[MAX];
    iota(ir,ir+rows,0);iota(jc,jc+cols,0);
    int order=0;
    // Most non-Monge inputs fail on a pair of signs after a few columns.
    for(int i=1;i<rows;++i){
        auto x=c[i-1],y=c[i];
        for(int j=1;j<cols;++j){
            int d=(int)x[j-1]+y[j]-x[j]-y[j-1];
            int dir=(d<0)-(d>0);
            if(dir&&order&&dir!=order)return false;
            if(dir)order=dir;
        }
    }
    monotoneSolve(ir,jc,order?order:1);
    return true;
}

int contrastFar(int r,const vector<int>& pick){
    int best=-1,who=0;
    for(int i=0;i<rows;++i){
        int lo=INF,hi=-INF;
        auto a=c[r],b=c[i];
        if(pick.empty()){
            for(int j=0;j<cols;++j){
                int z=a[j]-b[j];lo=min(lo,z);hi=max(hi,z);
            }
        }else for(int j:pick){
            int z=a[j]-b[j];lo=min(lo,z);hi=max(hi,z);
        }
        if(hi-lo>best)best=hi-lo,who=i;
    }
    return who;
}
int contrast(int a,int b,const vector<int>& pick){
    int lo=INF,hi=-INF;
    auto x=c[a],y=c[b];
    for(int j:pick){int v=x[j]-y[j];lo=min(lo,v);hi=max(hi,v);}
    return hi-lo;
}
void makeOrder(int a,int b,int* ir,int* jc){
    iota(jc,jc+cols,0);iota(ir,ir+rows,0);
    auto ca=c[a],cb=c[b];
    sort(jc,jc+cols,[&](int i,int j){return ca[i]-cb[i]<ca[j]-cb[j];});
    int j=jc[0],k=jc[cols-1];
    sort(ir,ir+rows,[&](int x,int y){return c[x][k]-c[x][j]>c[y][k]-c[y][j];});
}
void integerRankFit(int s,int t,int* ir,int* jc){
    alignas(16) int16_t dir[MAX]={};
    alignas(16) int sums[MAX]={},prod[MAX]={};
    int direction[MAX],x[MAX];
    double mean=0,large=0;
    for(int j=0;j<cols;++j){direction[j]=int(c[s][j])-c[t][j];mean+=direction[j];}
    mean/=cols;
    for(int j=0;j<cols;++j)large=max(large,abs(direction[j]-mean));
    double sc=large?60/large:0;
    for(int j=0;j<cols;++j)dir[j]=int16_t(lround((direction[j]-mean)*sc));
    double meanX=0,maxX=0;
    for(int i=0;i<rows;++i){
        __m128i total=_mm_setzero_si128();
        auto r=c[i];
        for(int j=0;j<cols;j+=8){
            auto a=_mm_loadu_si128((const __m128i*)(r+j));
            auto b=_mm_load_si128((const __m128i*)(dir+j));
            total=_mm_add_epi32(total,_mm_madd_epi16(a,b));
        }
        total=_mm_add_epi32(total,_mm_shuffle_epi32(total,_MM_SHUFFLE(1,0,3,2)));
        total=_mm_add_epi32(total,_mm_shuffle_epi32(total,_MM_SHUFFLE(2,3,0,1)));
        x[i]=_mm_cvtsi128_si32(total);meanX+=x[i];
    }
    meanX/=rows;
    for(int i=0;i<rows;++i)maxX=max(maxX,abs(x[i]-meanX));
    double as=0,am=0;
    double va[MAX];
    sc=maxX?60/maxX:0;
    for(int i=0;i<rows;++i){
        va[i]=(x[i]-meanX)*sc;
        int q=lround(va[i]);as+=q*q;am+=q;
        auto mul=_mm_set1_epi16(q); auto r=c[i];
        for(int j=0;j<cols;j+=8){
            auto z=_mm_loadu_si128((const __m128i*)(r+j)),neg=_mm_srai_epi16(z,15);
            auto lo=_mm_mullo_epi16(z,mul),hi=_mm_mulhi_epi16(z,mul);
            auto r0=_mm_load_si128((const __m128i*)(sums+j));
            auto r1=_mm_load_si128((const __m128i*)(sums+j+4));
            _mm_store_si128((__m128i*)(sums+j),_mm_add_epi32(r0,_mm_unpacklo_epi16(z,neg)));
            _mm_store_si128((__m128i*)(sums+j+4),_mm_add_epi32(r1,_mm_unpackhi_epi16(z,neg)));
            auto p0=_mm_load_si128((const __m128i*)(prod+j));
            auto p1=_mm_load_si128((const __m128i*)(prod+j+4));
            _mm_store_si128((__m128i*)(prod+j),_mm_add_epi32(p0,_mm_unpacklo_epi16(lo,hi)));
            _mm_store_si128((__m128i*)(prod+j+4),_mm_add_epi32(p1,_mm_unpackhi_epi16(lo,hi)));
        }
    }
    am/=rows;as-=am*am*rows;
    if(as<1e-8){
        fill(price,price+cols,0);
        return;
    }
    double v[MAX];
    for(int j=0;j<cols;++j)v[j]=(prod[j]-am*sums[j])/as;
    sort(ir,ir+rows,[&](int i,int j){return x[i]>x[j];});
    sort(jc,jc+cols,[&](int i,int j){return v[i]<v[j];});
    price[jc[0]]=0;
    double z=0;
    for(int k=0;k<cols-1;++k){
        int a=jc[k],b=jc[k+1];
        z+=0.5*(va[ir[k]]+va[ir[k+1]])*(v[b]-v[a]) + (sums[b]-sums[a])/double(rows);
        if(!isfinite(z)||abs(z)>30000000.){
            fill(price,price+cols,0);return;
        }
        price[b]=int(round(z));
    }
}

int tryPermuted(vector<int>& open){
    if(rows<80||cols<80)return 0;
    vector<int> pick;
    for(int i=0;i<20;++i)pick.push_back((i*9833+314159)%cols);
    int s=contrastFar(0,pick),t=contrastFar(s,pick);
    int d=contrast(s,t,pick),tol=max(12,d/8);
    for(int p=0;p<16;++p){
        int i=(199+p*3181)%rows;
        if(abs(contrast(s,i,pick)+contrast(t,i,pick)-d)>tol){
            return 0;
        }
    }
    int ir[MAX],jc[MAX];
    makeOrder(s,t,ir,jc);
    uint32_t seq=0x9ce9d41du;
    auto rand=[&](int n){seq^=seq<<13;seq^=seq>>17;seq^=seq<<5;return U(seq)*n>>32;};
    int bad=0;
    for(int it=0;it<128;++it){
        int x=rand(rows),y=rand(rows),a=rand(cols),b=rand(cols);
        if(x>y)swap(x,y);
        if(a>b)swap(a,b);
        auto u=c[ir[x]],v=c[ir[y]];
        int l=jc[a],r=jc[b];
        if(u[l]+v[r]>u[r]+v[l]&&++bad>21){
            return 0;
        }
    }
    // Recover exact endpoints by the contrast metric before certifying.
    pick.clear();
    s=contrastFar(s,pick);t=contrastFar(s,pick);
    makeOrder(s,t,ir,jc);
    if(monotone(ir,jc,1)){
        monotoneSolve(ir,jc,1);
        return 2;
    }
    if(rows!=cols)return 0;
    price[jc[0]]=0;
    if(bad<=2){
        for(int k=0;k<cols-1;++k){
            int a=jc[k],b=jc[k+1],v[6];
            for(int p=0;p<6;++p){
                int z=ir[clamp(k+p-2,0,rows-1)];
                v[p]=c[z][b]-c[z][a];
            }
            sort(v,v+6);
            price[b]=price[a]+(v[2]+v[3])/2;
        }
    }else{
        integerRankFit(s,t,ir,jc);
    }
    fill(assignRow,assignRow+rows,-1);fill(assignCol,assignCol+cols,-1);
    int minima[MAX];
    for(int k=0;k<rows;++k){
        int i=ir[k],j=jc[k],z=INF;
        auto row=c[i];
        for(int u=0;u<cols;++u)z=min(z,row[u]-price[u]);
        minima[i]=z;
        if(row[j]-price[j]==z)assignRow[i]=j,assignCol[j]=i;
    }
    for(int i=0;i<rows;++i)if(assignRow[i]<0){
        auto row=c[i];int z=minima[i];
        for(int j=0;j<cols;++j)if(assignCol[j]<0&&row[j]-price[j]==z){
            assignRow[i]=j;assignCol[j]=i;break;
        }
        if(assignRow[i]<0)open.push_back(i);
    }
    if(open.size()<=size_t(max(32,bad>2?rows*9/10:rows/2)))return bad>2?3:1;
    open.clear();
    return 0;
}
bool rowBound(){
    U free[MAX/64];
    int chunks=(cols+63)/64;
    fill(free,free+chunks,~U(0));
    if(cols%64)free[chunks-1]=(U(1)<<(cols%64))-1;
    for(int i=0;i<rows;++i){
        int j=-1;
        auto row=c[i]; int z=-mx[i];
        if((free[i/64]>>(i%64)&1)&&row[i]==z)j=i;
        else for(int t=0;t<chunks&&j<0;++t)
            for(U b=free[t];b;b&=b-1){
                int s=t*64+__builtin_ctzll(b);
                if(row[s]==z){j=s;break;}
            }
        if(j<0)return false;
        assignRow[i]=j;
        free[j/64]&=~(U(1)<<(j%64));
    }
    return true;
}

alignas(64) static uint16_t price16[MAX];
static U packedFree[MAX/64];
static int floorPrice,ceilPrice,packMiss;
inline void syncPrice16(){
    floorPrice=INT_MAX;ceilPrice=INT_MIN;
    for(int j=0;j<cols;++j){
        floorPrice=min(floorPrice,price[j]);ceilPrice=max(ceilPrice,price[j]);
        price16[j]=price[j];
    }
}
inline void lowerPrice(int j,int d){
    price[j]-=d;price16[j]=price[j];floorPrice=min(floorPrice,price[j]);
}
inline __m128i least8(__m128i a,__m128i b){return _mm_sub_epi16(a,_mm_subs_epu16(a,b));}
constexpr auto firstLanes=[]{
    array<array<uint16_t,8>,9> a{};
    for(int i=0;i<9;++i)for(int j=0;j<8;++j)a[i][j]=(j<i)?0:65535;
    return a;
}();
void minColumns8(int* best,int* who){
    alignas(16) int16_t p[MAX],q[MAX];
    fill(p,p+MAX,32767);fill(q,q+MAX,0);
    for(int i=0;i<rows;++i){
        auto ri=_mm_set1_epi16(i),mxv=_mm_set1_epi16(mx[i]);
        const auto r=c[i];
        for(int j=0;j<cols;j+=8){
            auto x=_mm_add_epi16(_mm_loadu_si128((const __m128i*)(r+j)),mxv);
            auto v=_mm_load_si128((const __m128i*)(p+j));
            auto wh=_mm_load_si128((const __m128i*)(q+j));
            auto good=_mm_cmpgt_epi16(v,x);
            _mm_store_si128((__m128i*)(p+j),_mm_min_epi16(v,x));
            _mm_store_si128((__m128i*)(q+j),_mm_or_si128(_mm_and_si128(good,ri),_mm_andnot_si128(good,wh)));
        }
    }
    for(int j=0;j<cols;++j){best[j]=p[j];who[j]=q[j];}
}
int excluding8(const int16_t* row,int pos){
    int origin=-30000-ceilPrice;
    auto lo=_mm_set1_epi16(-1),originV=_mm_set1_epi16(origin);
    auto jx=_mm_setr_epi16(0,1,2,3,4,5,6,7),step=_mm_set1_epi16(8),idx=_mm_set1_epi16(pos);
    for(int j=0;j<cols;j+=8,jx=_mm_add_epi16(jx,step)){
        auto z=_mm_sub_epi16(_mm_sub_epi16(_mm_loadu_si128((const __m128i*)(row+j)),_mm_load_si128((const __m128i*)(price16+j))),originV);
        if(cols-j<8)z=_mm_or_si128(z,_mm_loadu_si128((const __m128i*)firstLanes[cols-j].data()));
        z=_mm_or_si128(z,_mm_cmpeq_epi16(jx,idx));lo=least8(lo,z);
    }
    alignas(16) uint16_t d[8];_mm_store_si128((__m128i*)d,lo);
    int z=*min_element(d,d+8);
    return z==65535?INF:z+origin;
}
array<int,3> minPair8(const int16_t* row){
    int origin=-30000-ceilPrice;
    auto originV=_mm_set1_epi16(origin),mi=_mm_set1_epi16(-1),second=mi;
    auto ids=_mm_setzero_si128(),zero=ids;
    auto jx=_mm_setr_epi16(0,1,2,3,4,5,6,7),step=_mm_set1_epi16(8);
    for(int j=0;j<cols;j+=8,jx=_mm_add_epi16(jx,step)){
        auto z=_mm_sub_epi16(_mm_sub_epi16(_mm_loadu_si128((const __m128i*)(row+j)),_mm_load_si128((const __m128i*)(price16+j))),originV);
        if(cols-j<8)z=_mm_or_si128(z,_mm_loadu_si128((const __m128i*)firstLanes[cols-j].data()));
        auto dif=_mm_subs_epu16(mi,z),no=_mm_cmpeq_epi16(dif,zero);
        second=least8(second,_mm_add_epi16(z,dif));
        mi=_mm_sub_epi16(mi,dif);
        ids=_mm_or_si128(_mm_and_si128(no,ids),_mm_andnot_si128(no,jx));
    }
    alignas(16) uint16_t a[8],b[8],id[8];
    _mm_store_si128((__m128i*)a,mi);_mm_store_si128((__m128i*)b,second);_mm_store_si128((__m128i*)id,ids);
    int m=65535,w=65535,pos=-1;
    for(int j=0;j<8;++j){
        if(a[j]<m){w=m;m=a[j];pos=id[j];}
        else {w=min(w,int(a[j]));if(m==a[j]&&id[j]<pos)pos=id[j];}
        w=min(w,int(b[j]));
    }
    return {m+origin,w==65535?INF:w+origin,pos};
}

bool haveWide;
__attribute__((target("avx512f,avx512bw")))
void minColumnsWide(int* best,int* who){
    for(int i=0;i<rows;++i){
        auto ri=_mm512_set1_epi32(i),xmx=_mm512_set1_epi32(mx[i]);
        for(int j=0;j<cols;j+=16){
            auto v=_mm512_add_epi32(_mm512_cvtepi16_epi32(_mm256_loadu_si256((const __m256i*)(c[i]+j))),xmx);
            unsigned less=_mm512_cmplt_epi32_mask(v,_mm512_load_si512(best+j));
            _mm512_mask_store_epi32(best+j,less,v);
            _mm512_mask_store_epi32(who+j,less,ri);
        }
    }
}
__attribute__((target("avx512f,avx512bw")))
int excludingWide(const int16_t* row,int pos){
    __m512i mi=_mm512_set1_epi32(INF);
    for(int j=0;j<cols;j+=16){
        unsigned all=cols-j>=16?65535u:(1u<<(cols-j))-1;
        if(unsigned(pos-j)<16)all&=~(1u<<(pos-j));
        auto v=_mm512_sub_epi32(_mm512_cvtepi16_epi32(_mm256_loadu_si256((const __m256i*)(row+j))),_mm512_loadu_si512(price+j));
        mi=_mm512_mask_min_epi32(mi,all,mi,v);
    }
    return _mm512_reduce_min_epi32(mi);
}
__attribute__((target("avx512f,avx512bw")))
array<int,3> minPairWide(const int16_t* row){
    __m512i mi=_mm512_set1_epi32(INF),second=mi;
    __m512i best=_mm512_setzero_si512();
    __m512i jx=_mm512_setr_epi32(0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15);
    __m512i step=_mm512_set1_epi32(16);
    for(int j=0;j<cols;j+=16,jx=_mm512_add_epi32(jx,step)){
        auto v=_mm512_sub_epi32(_mm512_cvtepi16_epi32(_mm256_loadu_si256((const __m256i*)(row+j))),_mm512_loadu_si512(price+j));
        unsigned m=_mm512_cmplt_epi32_mask(v,mi);
        unsigned valid=cols-j>=16?65535u:(1u<<(cols-j))-1;
        second=_mm512_mask_min_epi32(second,valid,second,_mm512_max_epi32(mi,v));
        mi=_mm512_mask_min_epi32(mi,valid,mi,v);
        best=_mm512_mask_mov_epi32(best,m&valid,jx);
    }
    alignas(64) int a[16],b[16],p[16];
    _mm512_store_si512(a,mi);_mm512_store_si512(b,second);_mm512_store_si512(p,best);
    int m=INF,s=INF,z=-1;
    for(int j=0;j<16;++j){
        if(a[j]<m){s=m;m=a[j];z=p[j];}
        else s=min(s,a[j]);
        s=min(s,b[j]);
    }
    return {m,s,z};
}

bool tryRectPrices(vector<int>& open){
    if(rows>=cols||rows*5<cols*3||cols<128||cols-rows<6)return false;
    int a[MAX]={},b[MAX]={};
    for(int q=0;q<32;++q){
        int i=(71+q*9241)%rows;
        int* s=q&1?a:b;
        for(int j=0;j<cols;++j)s[j]+=c[i][j];
    }
    I64 A=0,B=0;
    for(int j=0;j<cols;++j)A+=a[j],B+=b[j];
    A/=cols;B/=cols;
    I64 xa=0,xb=0,cov=0;
    for(int j=0;j<cols;++j){
        I64 u=a[j]-A,v=b[j]-B;xa+=u*u;xb+=v*v;cov+=u*v;
    }
    if(cov<=0||cov*2<max(xa,xb))return false;
    int real=rows;
    int jc[MAX],mean[MAX];
    for(int j=0;j<cols;++j)mean[j]=(a[j]+b[j])/32,jc[j]=j;
    sort(jc,jc+cols,[&](int i,int j){return mean[i]<mean[j];});
    int cut=mean[jc[real-1]];
    fill(assignRow,assignRow+cols,-1);fill(assignCol,assignCol+cols,-1);
    for(int j=0;j<cols;++j)price[j]=min(0,mean[j]-cut);
    for(int i=real;i<cols;++i)assignRow[i]=jc[i],assignCol[jc[i]]=i;
    for(int i=0;i<real;++i){
        auto row=c[i];int v=INF,idx=-1;
        for(int j=0;j<cols;++j){
            int z=row[j]-price[j];
            if(z<v||(z==v&&assignCol[j]<0)){
                v=z;idx=j;
            }
        }
        if(assignCol[idx]<0)assignRow[i]=idx,assignCol[idx]=i;
        else open.push_back(i);
    }
    rows=cols; // zero-reward dummy rows fill the unselected columns.
    return true;
}
void columnInit(vector<int>& open){
    fill(assignRow,assignRow+rows,-1);
    fill(assignCol,assignCol+cols,-1);
    if(rows!=cols){
        for(int i=0;i<rows;++i)open.push_back(i);
        return;
    }
    alignas(64) int best[MAX],who[MAX];
    fill(best,best+MAX,INF);
#ifndef PORTABLE
    if(haveWide)minColumnsWide(best,who);
    else
#endif
#ifdef INIT16
    if(cols>=128)minColumns8(best,who);
    else
#endif
    for(int i=0;i<rows;++i)for(int j=0;j<cols;++j){
        int x=c[i][j]+mx[i];
        if(x<best[j])best[j]=x,who[j]=i;
    }
    for(int j=cols;j--;){
        int i=who[j];price[j]=best[j];
        if(assignRow[i]==-1)assignRow[i]=j,assignCol[j]=i;
    }
#ifdef INIT16
    if(!haveWide)syncPrice16();
#endif
    for(int i=0;i<rows;++i){
        int at=assignRow[i];
        if(at<0){open.push_back(i);continue;}
        int gap=INF;
        auto row=c[i];
#ifndef PORTABLE
        if(haveWide)gap=excludingWide(row,at);else
#endif
#ifdef INIT16
        if(cols>=128&&ceilPrice-floorPrice<=35534)gap=excluding8(row,at);else
#endif
        for(int j=0;j<cols;++j)if(j!=at)gap=min(gap,row[j]-price[j]);
        if(gap!=INF){
            int d=gap-(row[at]-price[at]);
#ifdef INIT16
            lowerPrice(at,d);
#else
            price[at]-=d;
#endif
        }
    }
}

void reduceRows(vector<int>& open){
    vector<int> again;
    again.reserve(rows);
    int limit=max(1,rows*3),visits=0;
#ifdef INIT16
    if(!haveWide)syncPrice16();
#endif
    U free[MAX/64]={};
    for(int j=0;j<cols;++j)if(assignCol[j]<0)free[j/64]|=U(1)<<(j%64);
    for(int i:open){
        do{
            int a=INF,b=INF,s=-1;
            auto row=c[i];
#ifndef PORTABLE
            if(haveWide)tie(a,b,s)=minPairWide(row);
            else
#endif
#ifdef INIT16
            if(cols>=128&&ceilPrice-floorPrice<=35534)tie(a,b,s)=minPair8(row);else
#endif
            for(int j=0;j<cols;++j){
                int x=row[j]-price[j];
                if(x<a){b=a;a=x;s=j;}
                else b=min(b,x);
            }
            if(b==INF){assignRow[i]=s;assignCol[s]=i;break;}
            bool strict=a<b;
            if(strict){
#ifdef INIT16
                lowerPrice(s,b-a);
#else
                price[s]-=(b-a);
#endif
            }else if(assignCol[s]>=0){
                int t=-1;
                for(int j=0;j<(cols+63)/64&&t<0;++j)for(U bits=free[j];bits;bits&=bits-1){
                    int q=j*64+__builtin_ctzll(bits);
                    if(row[q]-price[q]==a){t=q;break;}
                }
                if(t<0){again.push_back(i);break;}
                s=t;
            }
            int old=assignCol[s];assignCol[s]=i;assignRow[i]=s;
            if(old<0){free[s/64]&=~(U(1)<<(s%64));break;}
            assignRow[old]=-1;
            if(++visits>=limit){again.push_back(old);break;}
            i=old;
        }while(true);
    }
    open.swap(again);
}

void augment(int root){
    int dist[MAX],p[MAX],z[MAX];
    const auto row=c[root];
    for(int j=0;j<cols;++j)dist[j]=row[j]-price[j],p[j]=root,z[j]=j;
    int a=0,b=0,D=0,last=-1,update=0;
    while(last<0){
        if(a==b){
            D=dist[z[a]];
            for(int i=a+1;i<cols;++i)D=min(D,dist[z[i]]);
            update=a;
            for(int i=a;i<cols;++i)if(dist[z[i]]==D){
                int j=z[i];
                if(assignCol[j]<0){last=j;break;}
                swap(z[i],z[b++]);
            }
            if(last>=0)break;
        }
        int j=z[a++],i=assignCol[j];
        const auto rowi=c[i];
        int delta=D-rowi[j]+price[j];
        for(int k=b;k<cols;++k){
            int x=z[k],v=rowi[x]-price[x]+delta;
            if(v<dist[x]){
                p[x]=i;dist[x]=v;
                if(v==D){
                    if(assignCol[x]<0){last=x;break;}
                    swap(z[k],z[b++]);
                }
            }
        }
    }
    for(int i=0;i<update;++i){int j=z[i];price[j]+=dist[j]-D;}
    for(;;){
        int i=p[last],old=assignRow[i];
        assignRow[i]=last;assignCol[last]=i;
        if(i==root)break;
        last=old;
    }
}

__attribute__((target("avx512f,avx512bw")))
void augmentVec(int root){
    alignas(64) int dist[MAX],p[MAX];
    unsigned short far[MAX/16],free[MAX/16];
    int wave[MAX],a=0,b=0,D=0,last=-1,update=0;
    const auto c0=c[root];
    int blocks=(cols+15)/16;
    constexpr int full=65535;
    auto r0=_mm512_set1_epi32(root),zero=_mm512_setzero_si512();
    for(int k=0;k<blocks;++k){
        int j=k*16;
        far[k]=cols-j>=16?full:(1u<<(cols-j))-1;
        free[k]=far[k]&_mm512_cmplt_epi32_mask(_mm512_loadu_si512(assignCol+j),zero);
        auto cost=_mm512_cvtepi16_epi32(_mm256_loadu_si256((const __m256i*)(c0+j)));
        _mm512_store_si512(dist+j,_mm512_sub_epi32(cost,_mm512_loadu_si512(price+j)));
        _mm512_store_si512(p+j,r0);
    }
    while(last<0){
        if(a==b){
            auto least=_mm512_set1_epi32(INF);
            for(int k=0;k<blocks;++k) if(far[k])
                least=_mm512_mask_min_epi32(least,far[k],least,_mm512_load_si512(dist+16*k));
            D=_mm512_reduce_min_epi32(least);
            auto md=_mm512_set1_epi32(D);
            update=a;
            for(int k=0;k<blocks;++k)if(far[k]){
                unsigned zs=_mm512_mask_cmpeq_epi32_mask(far[k],_mm512_load_si512(dist+16*k),md);
                if(unsigned f=zs&free[k]){last=16*k+__builtin_ctz(f);break;}
                far[k]&=~zs;
                for(;zs;zs&=zs-1)wave[b++]=16*k+__builtin_ctz(zs);
            }
            if(last>=0)break;
        }
        int j=wave[a++],i=assignCol[j];
        const auto rowi=c[i];
        auto dd=_mm512_set1_epi32(D-rowi[j]+price[j]),rec=_mm512_set1_epi32(i),md=_mm512_set1_epi32(D);
        for(int k=0;k<blocks;++k)if(far[k]){
            int x=k*16;
            auto at=_mm512_cvtepi16_epi32(_mm256_loadu_si256((const __m256i*)(rowi+x)));
            auto v=_mm512_add_epi32(_mm512_sub_epi32(at,_mm512_loadu_si512(price+x)),dd);
            unsigned improves=_mm512_mask_cmplt_epi32_mask(far[k],v,_mm512_load_si512(dist+x));
            _mm512_mask_store_epi32(dist+x,improves,v);
            _mm512_mask_store_epi32(p+x,improves,rec);
            unsigned zs=_mm512_mask_cmpeq_epi32_mask(improves,v,md);
            if(unsigned f=zs&free[k]){last=x+__builtin_ctz(f);break;}
            far[k]&=~zs;
            for(;zs;zs&=zs-1)wave[b++]=x+__builtin_ctz(zs);
        }
    }
    for(int i=0;i<update;++i){int j=wave[i];price[j]+=dist[j]-D;}
    for(;;){
        int i=p[last],old=assignRow[i];
        assignRow[i]=last;assignCol[last]=i;
        if(i==root)break;
        last=old;
    }
}
static int groupId[MAX],grouped[MAX],seenGroup[MAX],visitNumber;
static bool haveCopies;
U rowFingerprint(int i,bool full){
    U h=0xcbf29ce484222325ull;
    auto r=c[i];int z=r[0];
    if(full){
        for(int j=0;j<cols;++j)h=(h^unsigned(r[j]-z))*0x100000001b3ull;
    }else{
        unsigned j=17%cols;
        for(int k=0;k<16;++k){
            h=(h^unsigned(r[j]-z))*0x100000001b3ull;
            j=(j+73)%cols;
        }
    }
    return h;
}
bool equalRows(int i,int j){
    auto a=c[i],b=c[j];
    int d=a[0]-b[0];
    for(int k=1;k<cols;++k)if(a[k]-b[k]!=d)return false;
    return true;
}
void makeGroups(){
    int z=-1,k=0;
    pair<U,int> sample[MAX];
    for(int i=0;i<rows;++i){
        groupId[i]=i;
        if(!mx[i]){
            if(z<0)z=i;
            else{
                groupId[i]=z;grouped[z]=grouped[i]=1;
                haveCopies=true;
            }
        }else sample[k++]={rowFingerprint(i,false),i};
    }
#ifndef FORCE_GROUPS
    if(cols<64)return;
#endif
    sort(sample,sample+k);
    vector<pair<U,int>> group;
    for(int j=0;j<k;){
        int e=j+1;
        while(e<k&&sample[e].first==sample[j].first)++e;
        if(e-j>1){
            group.clear();
            for(int q=j;q<e;++q){
                int i=sample[q].second;
                group.emplace_back(rowFingerprint(i,true),i);
            }
            sort(group.begin(),group.end());
            for(size_t q=0,r=0;q<group.size();++q){
                if(group[q].first!=group[r].first)r=q;
                int a=group[r].second,b=group[q].second;
                if(q!=r&&equalRows(a,b)){
                    groupId[b]=a;grouped[a]=grouped[b]=1;
                    haveCopies=true;
                }
            }
        }
        j=e;
    }
}
inline bool repeatedRow(int i,int visit){
    if(!grouped[i])return false;
    int g=groupId[i];
    if(seenGroup[g]==visit)return true;
    seenGroup[g]=visit;return false;
}
static long long packRelaxes,packedZeroSkipped;
inline void initPacked(){
    floorPrice=INT_MAX;ceilPrice=INT_MIN;
    fill(packedFree,packedFree+MAX/64,0);
    for(int j=0;j<cols;++j){
        floorPrice=min(floorPrice,price[j]);ceilPrice=max(ceilPrice,price[j]);
        price16[j]=price[j];
        if(assignCol[j]<0)packedFree[j/64]|=U(1)<<(j%64);
    }
}
inline void packPrice(int j,int delta){
    price[j]+=delta;
    price16[j]=price[j];
    floorPrice=min(floorPrice,price[j]);
}
inline void packComplete(int root,int last,const uint16_t* p){
    packedFree[last/64]&=~(U(1)<<(last%64));
    for(;;){
        int i=p[last],old=assignRow[i];
        assignRow[i]=last;assignCol[last]=i;
        if(i==root)break;
        last=old;
    }
}

constexpr auto masks8=[]{
    array<array<uint16_t,8>,256> a{};
    for(int i=0;i<256;++i)for(int j=0;j<8;++j)a[i][j]=(i>>j&1)?65535:0;
    return a;
}();
inline unsigned cond8(__m128i t){
    unsigned x=_mm_movemask_epi8(t)&0x5555u;
    x=(x|(x>>1))&0x3333u;x=(x|(x>>2))&0x0f0fu;
    return (x|(x>>4))&255u;
}
inline __m128i min16(__m128i a,__m128i b){
    return _mm_sub_epi16(a,_mm_subs_epu16(a,b));
}
void augmentPack8(int root){
    int blocks=(cols+7)/8;
    uint16_t far[MAX/8],free[MAX/8];
    alignas(16) __m128i farVec[MAX/8];
    alignas(16) uint16_t dist[MAX],p[MAX];
    int wave[MAX],a=0,b=0,D=0,last=-1,update=0;
    int visit=++visitNumber;
    if(haveCopies)seenGroup[groupId[root]]=visit;
    auto c0=c[root];
    int origin=-30000-ceilPrice;
    auto base=_mm_set1_epi16(origin),r0=_mm_set1_epi16(root),ones=_mm_set1_epi16(-1),zero=_mm_setzero_si128();
    for(int k=0;k<blocks;++k){
        int j=k*8;
        unsigned full=cols-j>=8?255u:(1u<<(cols-j))-1;
        unsigned f=(packedFree[k/8]>>((k%8)*8))&255u;
        farVec[k]=_mm_loadu_si128((const __m128i*)masks8[full].data());
        far[k]=_mm_movemask_epi8(farVec[k]);
        free[k]=_mm_movemask_epi8(_mm_loadu_si128((const __m128i*)masks8[f].data()));
        auto cost=_mm_loadu_si128((const __m128i*)(c0+j));
        auto value=_mm_sub_epi16(_mm_sub_epi16(cost,_mm_load_si128((const __m128i*)(price16+j))),base);
        if(full!=255)value=_mm_and_si128(value,farVec[k]);
        _mm_store_si128((__m128i*)(dist+j),value);
        _mm_store_si128((__m128i*)(p+j),r0);
    }
    while(last<0){
        if(a==b){
            auto least=ones;
            for(int k=0;k<blocks;++k)if(far[k]){
                auto r=_mm_load_si128((const __m128i*)(dist+8*k));
                least=min16(least,_mm_or_si128(r,_mm_xor_si128(farVec[k],ones)));
            }
            alignas(16) uint16_t mm[8];_mm_store_si128((__m128i*)mm,least);
            D=*min_element(mm,mm+8);
            update=a;
            auto md=_mm_set1_epi16(D);
            for(int k=0;k<blocks;++k)if(far[k]){
                auto mask=_mm_cmpeq_epi16(_mm_load_si128((const __m128i*)(dist+8*k)),md);
                unsigned zs=far[k]&_mm_movemask_epi8(mask);
                if(unsigned f=zs&free[k]){last=8*k+(__builtin_ctz(f)>>1);break;}
                if(zs){
                    far[k]&=~zs;farVec[k]=_mm_andnot_si128(mask,farVec[k]);
                    for(;zs;){wave[b++]=8*k+(__builtin_ctz(zs)>>1);zs&=zs-1;zs&=zs-1;}
                }
            }
            if(last>=0)break;
        }
        int j=wave[a++],i=assignCol[j];
        if(haveCopies&&repeatedRow(i,visit)){
#ifdef PROFILE
            ++packedZeroSkipped;
#endif
            continue;
        }
        const auto rowi=c[i];
        int raw=rowi[j]-price[j];
        auto rj=_mm_set1_epi16(raw),rec=_mm_set1_epi16(i),md=_mm_set1_epi16(D);
#ifdef PROFILE
        ++packRelaxes;
#endif
        for(int k=0;k<blocks;++k)if(far[k]){
            int x=k*8;
            auto at=_mm_loadu_si128((const __m128i*)(rowi+x));
            auto adj=_mm_sub_epi16(_mm_sub_epi16(at,_mm_load_si128((const __m128i*)(price16+x))),rj);
            auto v=_mm_adds_epu16(adj,md),d=_mm_load_si128((const __m128i*)(dist+x));
            auto dif=_mm_subs_epu16(d,v),no=_mm_cmpeq_epi16(dif,zero);
            unsigned nohit=_mm_movemask_epi8(no);
            if(nohit==65535)continue;
            _mm_store_si128((__m128i*)(dist+x),_mm_sub_epi16(d,dif));
            auto old=_mm_load_si128((const __m128i*)(p+x));
            _mm_store_si128((__m128i*)(p+x),_mm_or_si128(_mm_andnot_si128(no,rec),_mm_and_si128(no,old)));
            auto mask=_mm_andnot_si128(no,_mm_cmpeq_epi16(v,md));
            unsigned zs=_mm_movemask_epi8(mask);
            if(unsigned f=zs&free[k]){last=x+(__builtin_ctz(f)>>1);break;}
            if(zs){
                far[k]&=~zs;farVec[k]=_mm_andnot_si128(mask,farVec[k]);
                for(;zs;){wave[b++]=x+(__builtin_ctz(zs)>>1);zs&=zs-1;zs&=zs-1;}
            }
        }
    }
    for(int i=0;i<update;++i){int j=wave[i];packPrice(j,int(dist[j])-D);}
    packComplete(root,last,p);
}

__attribute__((target("avx512f,avx512bw")))
void augmentPack32(int root){
    int blocks=(cols+31)/32;
    unsigned far[MAX/32],free[MAX/32];
    alignas(64) uint16_t dist[MAX],p[MAX];
    int wave[MAX],a=0,b=0,D=0,last=-1,update=0;
    int visit=++visitNumber;
    if(haveCopies)seenGroup[groupId[root]]=visit;
    auto c0=c[root];
    int origin=-30000-ceilPrice;
    auto base=_mm512_set1_epi16(origin),r0=_mm512_set1_epi16(root),ones=_mm512_set1_epi16(-1);
    for(int k=0;k<blocks;++k){
        int j=k*32;
        unsigned full=cols-j>=32?~0u:(1u<<(cols-j))-1;
        far[k]=full;free[k]=packedFree[k/2]>>((k%2)*32);
        auto cost=_mm512_loadu_si512(c0+j);
        auto value=_mm512_sub_epi16(_mm512_sub_epi16(cost,_mm512_load_si512(price16+j)),base);
        _mm512_store_si512(dist+j,_mm512_maskz_mov_epi16(full,value));
        _mm512_store_si512(p+j,r0);
    }
    while(last<0){
        if(a==b){
            auto least=ones;
            for(int k=0;k<blocks;++k)if(far[k])
                least=_mm512_mask_min_epu16(least,far[k],least,_mm512_load_si512(dist+32*k));
            alignas(64) uint16_t mm[32];_mm512_store_si512(mm,least);
            D=*min_element(mm,mm+32);
            auto md=_mm512_set1_epi16(D);
            update=a;
            for(int k=0;k<blocks;++k)if(far[k]){
                unsigned zs=_mm512_mask_cmpeq_epi16_mask(far[k],_mm512_load_si512(dist+32*k),md);
                if(unsigned f=zs&free[k]){last=32*k+__builtin_ctz(f);break;}
                far[k]&=~zs;
                for(;zs;zs&=zs-1)wave[b++]=32*k+__builtin_ctz(zs);
            }
            if(last>=0)break;
        }
        int j=wave[a++],i=assignCol[j];
        if(haveCopies&&repeatedRow(i,visit)){
#ifdef PROFILE
            ++packedZeroSkipped;
#endif
            continue;
        }
        const auto rowi=c[i];
        auto rj=_mm512_set1_epi16(rowi[j]-price[j]),rec=_mm512_set1_epi16(i),md=_mm512_set1_epi16(D);
#ifdef PROFILE
        ++packRelaxes;
#endif
        for(int k=0;k<blocks;++k)if(far[k]){
            int x=k*32;
            auto at=_mm512_loadu_si512(rowi+x);
            auto adj=_mm512_sub_epi16(_mm512_sub_epi16(at,_mm512_load_si512(price16+x)),rj);
            auto v=_mm512_adds_epu16(adj,md),d=_mm512_load_si512(dist+x);
            unsigned improves=_mm512_cmplt_epu16_mask(v,d);
            _mm512_mask_storeu_epi16(dist+x,improves,v);
            _mm512_mask_storeu_epi16(p+x,improves,rec);
            unsigned zs=_mm512_mask_cmpeq_epi16_mask(improves,v,md);
            if(unsigned f=zs&free[k]){last=x+__builtin_ctz(f);break;}
            far[k]&=~zs;
            for(;zs;zs&=zs-1)wave[b++]=x+__builtin_ctz(zs);
        }
    }
    for(int i=0;i<update;++i){int j=wave[i];packPrice(j,int(dist[j])-D);}
    packComplete(root,last,p);
}
void packedPass(vector<int>& open){
    if(open.empty())return;
#ifdef FORCE_GROUPS
    makeGroups();
#else
    if(open.size()>=12)makeGroups();
#endif
    initPacked();
    for(int i:open){
        if(ceilPrice-floorPrice>35534)initPacked();
        if(ceilPrice-floorPrice<=35534){
#ifndef PORTABLE
            if(haveWide)augmentPack32(i);
            else
#endif
            augmentPack8(i);
        }else{
            ++packMiss;
#ifndef PORTABLE
            if(haveWide)augmentVec(i);
            else
#endif
            augment(i);
            initPacked();
        }
    }
}
int main(){
    fread(in,1,sizeof(in),stdin);
    gifts=num();customers=num();int k=num();
    rows=min(customers,gifts);cols=max(customers,gifts);transpose=customers>gifts;
#ifndef PORTABLE
#ifdef VEC_ANY
    haveWide=__builtin_cpu_supports("avx512bw");
#else
    haveWide=cols>=128&&__builtin_cpu_supports("avx512bw");
#endif
#endif
    k=tryOrdered(k);
#ifndef PORTABLE
    if(k>1000&&__builtin_cpu_supports("ssse3")&&__builtin_cpu_supports("bmi"))parseNative(k);
    else
#endif
#ifdef BASEPARSE
    if(k>1000)parseSSE2(k);else
#endif
    parseScalar(k);
#ifdef FORCE_AUGMENT
    {
        vector<int> open;
        fill(assignRow,assignRow+rows,-1);fill(assignCol,assignCol+cols,-1);
        for(int i=0;i<rows;++i)open.push_back(i);
#else
    if(!rowBound() && !detectOrderedMonge()){
        vector<int> open;
        open.reserve(rows);
        int tried=tryPermuted(open);
        if(!tried)tried=tryRectPrices(open);
        if(!tried)columnInit(open);
        reduceRows(open);
        reduceRows(open);
#endif
#ifdef FORCE_32
        for(int i:open)augment(i);
#else
        packedPass(open);
#endif
    }
#ifdef PROFILE
    fprintf(stderr,"packed relax=%lld range fallback=%d equivalent-row skips=%lld\n",packRelaxes,packMiss,packedZeroSkipped);
#endif
    int value=0,count=0;
    for(int i=0;i<rows;++i)if(c[i][assignRow[i]])value-=c[i][assignRow[i]],++count;
    printf("%d\n%d\n",value,count);
    for(int i=0;i<rows;++i)if(c[i][assignRow[i]]){
        int j=assignRow[i];
        if(transpose)printf("%d %d\n",j+1,i+1);
        else printf("%d %d\n",i+1,j+1);
    }
}
