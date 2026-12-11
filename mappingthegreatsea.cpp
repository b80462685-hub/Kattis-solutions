#include <bits/stdc++.h>
#ifdef __x86_64__
#include <immintrin.h>
#endif
using namespace std;
using U=uint64_t;
using I=uint16_t;
constexpr int MAX=2048,LOG=11;
int n;
U one[MAX][MAX/64+1],revrow[MAX][MAX/64],DG[MAX][MAX/64],DL[MAX][MAX/64];
alignas(64) I down[MAX+1][MAX],up[MAX],last[(1u<<LOG)*MAX];
constexpr size_t CAP=16000000;
char in[CAP];
size_t len,pos;
int getc0(){if(pos<len)return in[pos++];return getchar_unlocked();}
void parseSlow(){
    for(int y=0;y<n;++y)for(int x=0;x<n;++x){
        int c=getc0();while(c!='0'&&c!='1' && c!=EOF)c=getc0();
        if(c=='1')one[y][x>>6]|=1ull<<(x&63);
    }
}
void parseScalar(const char* p){
    for(int y=0;y<n;++y){
        for(int x=0;x<n;++x)one[y][x>>6]|=U((p[2*x]&1u))<<(x&63);
        p+=2*n;
    }
}
#ifdef __x86_64__
U flat[MAX*MAX/64+2];
__attribute__((target("avx2,bmi2,popcnt"))) void parseStream(){
    alignas(64) static char buf[1<<16];
    size_t m=fread(buf,1,sizeof buf,stdin),off=0,k=0;
    auto available=[&]{
        if(off<m)return true;
        m=fread(buf,1,sizeof buf,stdin);off=0;
        return m!=0;
    };
    while(available() && buf[off]<=32)++off;
    n=0;
    while(available() && buf[off]>='0' && buf[off]<='9')n=10*n+buf[off++]-'0';
    if(!n)return;
    const auto onev=_mm256_set1_epi8('1'),zerv=_mm256_set1_epi8('0');
    for(;;){
        for(;off+32<=m;off+=32){
            auto a=_mm256_loadu_si256((const __m256i*)(buf+off));
            unsigned z=_mm256_movemask_epi8(_mm256_cmpeq_epi8(a,onev));
            unsigned b=z|_mm256_movemask_epi8(_mm256_cmpeq_epi8(a,zerv));
            U t=_pext_u32(z,b);int c=__builtin_popcount(b),s=k&63;
            flat[k>>6]|=t<<s;
            if(s+c>64)flat[(k>>6)+1]|=t>>(64-s);
            k+=c;
        }
        for(;off<m;++off)if(buf[off]=='0'||buf[off]=='1'){
            flat[k>>6]|=U(buf[off]&1u)<<(k&63);++k;
        }
        if(m<sizeof buf)break;
        m=fread(buf,1,sizeof buf,stdin);off=0;
    }
    for(int y=0;y<n;++y){
        size_t j=size_t(y)*n;
        for(int x=0;x<n;x+=64,j+=64){
            int s=j&63;
            U z=flat[j>>6]>>s;
            if(s)z|=flat[(j>>6)+1]<<(64-s);
            if(n-x<64)z&=(1ull<<(n-x))-1;
            one[y][x>>6]=z;
        }
    }
}
#endif
template<bool Vec> void advance(I* a,const I* b,const U* mask){
    for(int j=0;j<n;++j)a[j]=((mask[j>>6]>>(j&63))&1u)?b[j]+1:0;
}
#ifdef __x86_64__
template<> __attribute__((target("avx2"))) inline void advance<true>(I* a,const I* b,const U* mask){
    auto v=_mm256_setr_epi16(1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,-32768);
    auto zero=_mm256_setzero_si256(),onev=_mm256_set1_epi16(1);
    int j=0;
    for(;j+16<=n;j+=16){
        auto x=_mm256_set1_epi16(mask[j>>6]>>(j&63));
        auto k=_mm256_cmpeq_epi16(_mm256_and_si256(v,x),zero);
        auto h=_mm256_load_si256((__m256i*)(b+j));
        _mm256_store_si256((__m256i*)(a+j),_mm256_andnot_si256(k,_mm256_add_epi16(h,onev)));
    }
    for(;j<n;++j)a[j]=((mask[j>>6]>>(j&63))&1u)?b[j]+1:0;
}
#endif
int A,B;
inline void uniqueRun(int y,int l,int r,int h,int d,int p){
    // h is the smallest up-height, d the smallest down-height,
    // p the smallest down-height among columns attaining h.
    if(d==p){
        I &v=last[(l<<LOG)|r];
        B+=(int(v)<y+2-h);
        v=y+1;
    }
}
template<bool Vec> inline void runB(int y,int l,int r){
    int hm=32767,dm=32767,sm=32767;
    for(int i=l;i<=r;++i){
        int h=up[i],d=down[y][i];
        hm=min(hm,h);dm=min(dm,d);sm=min(sm,h+d);
    }
    uniqueRun(y,l,r,hm,dm,sm-hm);
}
#ifdef __x86_64__
template<> __attribute__((target("avx2"))) inline void runB<true>(int y,int l,int r){
    int i=l;
    auto aa=_mm256_set1_epi16(-1),bb=aa,cc=aa;
    for(;i+15<=r;i+=16){
        auto u=_mm256_loadu_si256((const __m256i*)(up+i));
        auto d=_mm256_loadu_si256((const __m256i*)(down[y]+i));
        aa=_mm256_min_epu16(aa,u);
        bb=_mm256_min_epu16(bb,d);
        cc=_mm256_min_epu16(cc,_mm256_add_epi16(u,d));
    }
    if(i<=r){
        auto u=_mm256_loadu_si256((const __m256i*)(up+i));
        auto d=_mm256_loadu_si256((const __m256i*)(down[y]+i));
        auto m=_mm256_cmpgt_epi16(_mm256_setr_epi16(0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15),_mm256_set1_epi16(r-i));
        aa=_mm256_min_epu16(aa,_mm256_or_si256(u,m));
        bb=_mm256_min_epu16(bb,_mm256_or_si256(d,m));
        cc=_mm256_min_epu16(cc,_mm256_or_si256(_mm256_add_epi16(u,d),m));
    }
    auto reduce=[](__m128i a,__m128i b) __attribute__((target("avx2"))) {
        return int(_mm_extract_epi16(_mm_minpos_epu16(_mm_min_epu16(a,b)),0));
    };
    int hm=reduce(_mm256_castsi256_si128(aa),_mm256_extracti128_si256(aa,1));
    int dm=reduce(_mm256_castsi256_si128(bb),_mm256_extracti128_si256(bb,1));
    int sm=reduce(_mm256_castsi256_si128(cc),_mm256_extracti128_si256(cc,1));
    uniqueRun(y,l,r,hm,dm,sm-hm);
}
#endif
#ifndef LEVELS
#define LEVELS 18
#endif
inline void stackPart(int y,int l,int r){
    if(l==r){A+=down[y][l]==1;return;}
    if(l+1==r){
        int a=down[y][l]==1,b=down[y][r]==1;
        A+=(a||b)+(up[l]>up[r]&&a)+(up[r]>up[l]&&b);return;
    }
    int hh[MAX],st[MAX],top=0,good=0,lastD=-1,z=0;
    for(int j=l;j<=r;++j){
        int h=up[j],left=j;
        while(top && hh[top-1]>h){left=st[--top];}
        if(good>top){z+=good-top;good=top;}
        if(!top||hh[top-1]!=h){hh[top]=h;st[top++]=left;good+=left<=lastD;}
        if(down[y][j]==1){lastD=j;good=top;}
    }
    A+=z+good;
}
inline void residual(int y,const U*f,const U*term){
    int W=(n>>6)+1;
    U z[32]={};
    for(int i=0;i<W;++i)z[i]=f[i]&term[i];
    int j=0;
    while(j<n){
        int w=j>>6;U t=z[w]&(-1ull<<(j&63));
        if(!t){j=(w+1)*64;continue;}
        int c=__builtin_ctzll(t);
        int a=w,b=w;
        U hh=(~f[a]) & ((1ull<<c)-1);
        while(!hh && a)hh=~f[--a];
        int l=hh?a*64+64-__builtin_clzll(hh):0;
        U ii=(~f[b])&(-1ull<<c);
        while(!ii)ii=~f[++b];
        int r=b*64+__builtin_ctzll(ii)-1;
        stackPart(y,l,r);
        j=r+1;
    }
}
inline void broadRow(int y){
    int W=(n>>6)+1;
    U f[32],term[32],empty[32]={},hit=0;
    for(int w=0;w<W;++w){f[w]=one[y][w];term[w]=f[w]&~one[y+1][w];hit|=term[w];}
    for(int t=y,h=0;hit && h<LEVELS;--t,++h){
        U cx=0,cy=0;
        const U *g=t?one[t-1]:empty;
        hit=0;
        for(int w=0;w<W;++w){
            U a=f[w],b=a&g[w],z=a^b,d=a&term[w];
            f[w]=b;hit|=b&d;
            if(!a){A+=cx&cy;cx=cy=0;continue;}
            __uint128_t x=(__uint128_t)a+z+cx,y=(__uint128_t)a+d+cy;
            A+=__builtin_popcountll(U(x)&U(y)&~a);
            cx=x>>64;cy=y>>64;
        }
    }
    if(hit)residual(y,f,term);
}
#ifdef __x86_64__
inline unsigned carryIn(unsigned C,unsigned P,unsigned &c){
    C|=P&c;
    C|=P&(C<<1);P&=P<<1;
    C|=P&(C<<2);P&=P<<2;
    C|=P&(C<<4);
    unsigned z=(C<<1)|c;c=(C>>7)&1;
    return z&255;
}
__attribute__((target("avx2,popcnt"))) void broadRow4(int y){
    int W=(n>>6)+1;
    alignas(32) U f[32],term[32],empty[32]={};
    U hit=0;
    for(int w=0;w<(W+3)/4*4;++w){f[w]=one[y][w];term[w]=f[w]&~one[y+1][w];hit|=term[w];}
    if(!hit)return;
    const auto zero=_mm256_setzero_si256(),onev=_mm256_set1_epi64x(1),all=_mm256_set1_epi64x(-1);
    const auto high=_mm256_set1_epi64x(1ull<<63), lane=_mm256_setr_epi64x(0,1,2,3);
    const auto nib=_mm256_set1_epi8(15);
    const auto lut=_mm256_setr_epi8(0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4,0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4);
    auto acc=zero;
    for(int t=y,h=0;hit && h<LEVELS;--t,++h){
        unsigned cx=0,cy=0;
        const U *g=t?one[t-1]:empty;
        auto nh=zero,ac=zero;
        for(int w=0;w<W;w+=4){
            auto a=_mm256_load_si256((__m256i*)(f+w)),b=_mm256_and_si256(a,_mm256_loadu_si256((const __m256i*)(g+w)));
            auto d=_mm256_and_si256(a,_mm256_load_si256((__m256i*)(term+w)));
            _mm256_store_si256((__m256i*)(f+w),b);
            nh=_mm256_or_si256(nh,_mm256_and_si256(b,d));
            auto x=_mm256_add_epi64(a,_mm256_xor_si256(a,b)),z=_mm256_add_epi64(a,d),ax=_mm256_xor_si256(a,high);
            unsigned p=_mm256_movemask_pd(_mm256_castsi256_pd(_mm256_cmpeq_epi64(a,all)));
            unsigned q=_mm256_movemask_pd(_mm256_castsi256_pd(_mm256_cmpgt_epi64(ax,_mm256_xor_si256(x,high))));
            unsigned r=_mm256_movemask_pd(_mm256_castsi256_pd(_mm256_cmpgt_epi64(ax,_mm256_xor_si256(z,high))));
            q|=p&cx;r|=p&cy;
            q|=p&(q<<1);r|=p&(r<<1);p&=p<<1;
            q|=p&(q<<2);r|=p&(r<<2);
            x=_mm256_add_epi64(x,_mm256_and_si256(onev,_mm256_srlv_epi64(_mm256_set1_epi64x((q<<1)|cx),lane)));
            z=_mm256_add_epi64(z,_mm256_and_si256(onev,_mm256_srlv_epi64(_mm256_set1_epi64x((r<<1)|cy),lane)));
            cx=q>>3&1;cy=r>>3&1;
            auto m=_mm256_andnot_si256(a,_mm256_and_si256(x,z));
            ac=_mm256_add_epi8(ac,_mm256_add_epi8(_mm256_shuffle_epi8(lut,_mm256_and_si256(m,nib)),_mm256_shuffle_epi8(lut,_mm256_and_si256(_mm256_srli_epi16(m,4),nib))));
        }
        hit=!_mm256_testz_si256(nh,nh);
        acc=_mm256_add_epi64(acc,_mm256_sad_epu8(ac,zero));
    }
    alignas(32) U out[4];_mm256_store_si256((__m256i*)out,acc);
    A+=out[0]+out[1]+out[2]+out[3];
    if(hit)residual(y,f,term);
}
__attribute__((target("avx512f,avx512dq,avx512vpopcntdq,popcnt"))) void broadRow8(int y){
    int W=(n>>6)+1;
    alignas(64) U f[32],term[32],empty[32]={};
    U hit=0;
    for(int w=0;w<32;++w){f[w]=one[y][w];term[w]=f[w]&~one[y+1][w];hit|=term[w];}
    if(!hit)return;
    auto ans=_mm512_setzero_si512(),all=_mm512_set1_epi64(-1),v1=_mm512_set1_epi64(1),zr=_mm512_setzero_si512();
    for(int t=y,h=0;hit && h<LEVELS;--t,++h){
        unsigned cx=0,cy=0;
        const U *g=t?one[t-1]:empty;
        auto nh=zr;
        for(int w=0;w<W;w+=8){
            auto a=_mm512_load_si512(f+w),b=_mm512_and_si512(a,_mm512_loadu_si512(g+w));
            auto z=_mm512_xor_si512(a,b),d=_mm512_and_si512(a,_mm512_load_si512(term+w));
            _mm512_store_si512(f+w,b);
            nh=_mm512_or_si512(nh,_mm512_and_si512(b,d));
            auto x=_mm512_add_epi64(a,z),y=_mm512_add_epi64(a,d);
            unsigned p=_mm512_cmpeq_epi64_mask(a,all);
            unsigned mx=_mm512_cmp_epu64_mask(x,a,_MM_CMPINT_LT),my=_mm512_cmp_epu64_mask(y,a,_MM_CMPINT_LT);
            x=_mm512_mask_add_epi64(x,carryIn(mx,p,cx),x,v1);
            y=_mm512_mask_add_epi64(y,carryIn(my,p,cy),y,v1);
            auto m=_mm512_andnot_si512(a,_mm512_and_si512(x,y));
            ans=_mm512_add_epi64(ans,_mm512_popcnt_epi64(m));
        }
        hit=_mm512_cmpneq_epi64_mask(nh,zr);
    }
    A+=_mm512_reduce_add_epi64(ans);
    if(hit)residual(y,f,term);
}
#endif
inline bool nearbyB(int y,int l,int r){
    if((l^r)>=64)return false;
    int w=l>>6;
    U m=(-1ull<<(l&63))&(-1ull>>(63-(r&63)));
    U a=y?m&~one[y-1][w]:m,b=m&~one[y+1][w];
    if(a && b){B+=(a&b)!=0;return true;}
    #ifndef LIMITB
    #define LIMITB 3
    #endif
    int h=1,p=1;
    while(!a && h<LIMITB){++h;a=(h>y)?m:m&~one[y-h][w];}
    if(!a)return false;
    while(!b && p<LIMITB){++p;b=(y+p>=n)?m:m&~one[y+p][w];}
    if(!b)return false;
    if(a&b)uniqueRun(y,l,r,h,p,p);
    return true;
}
inline U rev(U x){
    x=((x>>1)&0x5555555555555555ull)|((x&0x5555555555555555ull)<<1);
    x=((x>>2)&0x3333333333333333ull)|((x&0x3333333333333333ull)<<2);
    x=((x>>4)&0x0f0f0f0f0f0f0f0full)|((x&0x0f0f0f0f0f0f0f0full)<<4);
    return __builtin_bswap64(x);
}
// Mark long horizontal runs with both adjacent rows breaking them, and
// those with a common zero column in the two adjacent rows.
inline void oneTall(int y,int W,U *skip,U *win,U &cin,U &hit){
    U a=0,b=0,c=0;
    for(int w=W;w--;){
        U g=revrow[y][w],u=g&(y?~revrow[y-1][w]:-1ull),v=g&~revrow[y+1][w];
        __uint128_t x=(__uint128_t)g+u+a,z=(__uint128_t)g+v+b,t=(__uint128_t)g+(u&v)+c;
        skip[w]=rev(U(x)&U(z)&~g);win[w]=rev(U(t)&~g);
        a=x>>64;b=z>>64;c=t>>64;
    }
    cin=a&b;hit=c;
}
#ifdef __x86_64__
alignas(64) I idPerm[5][32];
inline void putWitness(int y,int r,int h){
    int v=r>>6,p=r&63;
    U z=~one[y][v]&((1ull<<p)-1);
    while(!z && v)z=~one[y][--v];
    int l=z?v*64+64-__builtin_clzll(z):0;
    uniqueRun(y,l,r,h,0,0);
}
__attribute__((target("avx512f,avx512bw,avx512dq,avx2"),always_inline)) inline int reduce16(__m512i a){
    auto b=_mm256_min_epu16(_mm512_castsi512_si256(a),_mm512_extracti64x4_epi64(a,1));
    auto c=_mm_min_epu16(_mm256_castsi256_si128(b),_mm256_extracti128_si256(b,1));
    return _mm_extract_epi16(_mm_minpos_epu16(c),0);
}
__attribute__((target("avx512f,avx512bw,avx512dq,avx2"),always_inline)) inline void segmentPart(int y,int j,unsigned bits,unsigned ends,unsigned prior,
                __m512i a,__m512i b,__m512i c,int &cx,int &cy,int &cz){
    if(!bits)return;
    if(!(bits&ends) && !(bits>>31))return;
    if(bits!=~0u){
        auto t=_mm512_set1_epi16(-1);
        a=_mm512_mask_blend_epi16(bits,t,a);
        b=_mm512_mask_blend_epi16(bits,t,b);
        c=_mm512_mask_blend_epi16(bits,t,c);
    }
    int x=reduce16(a),u=reduce16(b),v=reduce16(c);
    if((bits&1) && (prior>>31)){x=min(x,cx);u=min(u,cy);v=min(v,cz);}
    if(bits>>31)cx=x,cy=u,cz=v;
    if((bits&ends) && x+u==v)putWitness(y,j+__builtin_ctz(bits&ends),x);
}
__attribute__((target("avx512f,avx512bw,avx512dq,avx2"))) void segB(int y){
    int cx=32767,cy=32767,cz=32767;
    unsigned prior=0;
    for(int j=0;j<n;j+=32){
        int w=j>>6,s=j&63;
        unsigned g=one[y][w]>>s;
        if(!g){prior=0;continue;}
        unsigned m1=(g<<1)|(prior>>31),m2=(g<<2)|(prior>>30);
        unsigned after=(g>>1)|((s?one[y][w+1]:one[y][w]>>32)<<31);
        unsigned ends=g&m1&m2&~after;
        if(!ends && !(g>>31)){prior=g;continue;}
        auto a=_mm512_load_si512(up+j),b=_mm512_load_si512(down[y]+j);
        auto c=_mm512_add_epi16(a,b);
        if(!(g&(g+(g&-g)))){
            segmentPart(y,j,g,ends,prior,a,b,c,cx,cy,cz);
            prior=g;continue;
        }
        unsigned zeros=~g;
        if(!(zeros&(zeros-1))){
            unsigned lo=zeros-1;
            segmentPart(y,j,lo,ends,prior,a,b,c,cx,cy,cz);
            segmentPart(y,j,g^lo,ends,0,a,b,c,cx,cy,cz);
            prior=g;continue;
        }
        unsigned m=g;
        #pragma GCC unroll 5
        for(int p=0,k=1;p<5;++p,k*=2){
            auto ix=_mm512_load_si512(idPerm[p]);
            unsigned mask=m&(g<<k);
            if(!mask)break;
            a=_mm512_mask_min_epu16(a,mask,a,_mm512_permutexvar_epi16(ix,a));
            b=_mm512_mask_min_epu16(b,mask,b,_mm512_permutexvar_epi16(ix,b));
            c=_mm512_mask_min_epu16(c,mask,c,_mm512_permutexvar_epi16(ix,c));
            m&=m<<k;
        }
        if(prior>>31){
            unsigned pref=g&(g^(g+1u));
            a=_mm512_mask_min_epu16(a,pref,a,_mm512_set1_epi16(cx));
            b=_mm512_mask_min_epu16(b,pref,b,_mm512_set1_epi16(cy));
            c=_mm512_mask_min_epu16(c,pref,c,_mm512_set1_epi16(cz));
        }
        if(g>>31){
            cx=_mm256_extract_epi16(_mm512_extracti64x4_epi64(a,1),15);
            cy=_mm256_extract_epi16(_mm512_extracti64x4_epi64(b,1),15);
            cz=_mm256_extract_epi16(_mm512_extracti64x4_epi64(c,1),15);
        }
        unsigned good=ends&_mm512_cmpeq_epi16_mask(_mm512_add_epi16(a,b),c);
        if(good){
            alignas(64) I h[32];_mm512_store_si512(h,a);
            for(;good;good&=good-1){
                int z=__builtin_ctz(good);
                putWitness(y,j+z,h[z]);
            }
        }
        prior=g;
    }
}
#endif
template<bool Vec,int RowA=1,bool Seg=false> __attribute__((always_inline)) inline void broadB(){
    U hg[32]={},hl[32]={},seen1[32]={},seen2[32]={};
    int W=(n>>6)+1;
    for(int y=n;y--;){
        if constexpr(!Seg)for(int w=0;w<W;++w)revrow[y][w]=rev(one[y][w]);
        advance<Vec>(down[y],down[y+1],one[y]);
        for(int w=0;w<W;++w){
            U g=one[y][w],r=g>>1|one[y][w+1]<<63,f=g&r;
            DG[y][w]=(DG[y+1][w]&f)|(g&~r);
            DL[y][w]=(DL[y+1][w]&f)|(r&~g);
        }
    }
    for(int y=0;y<n;++y){
        advance<Vec>(up,up,one[y]);
#ifdef __x86_64__
        if constexpr(RowA==2)broadRow8(y);
        if constexpr(RowA==3)broadRow4(y);
#endif
        if constexpr(RowA==1)broadRow(y);
        if(y && memcmp(one[y],one[y-1],W*sizeof(U))==0)continue;
        U skip[32],win[32],cit=0,hit=0;
        if constexpr(!Seg)oneTall(y,W,skip,win,cit,hit);
        U longStarts[32];int lcount=0;
        for(int w=0;w<W;++w){
            U g=one[y][w],v=one[y][w+1],r=g>>1|v<<63,s=g>>2|v<<62,f=g&r;
            U l=g<<1|(w?one[y][w-1]>>63:0),start=g&~l;
            U oneRun=start&~r,twoRun=start&r&~s;
            U a=hg[w]=(hg[w]&f)|(g&~r),b=hl[w]=(hl[w]&f)|(r&~g);
            U incompatible=(a&DL[y][w])|(b&DG[y][w]);
            B+=__builtin_popcountll(oneRun&~seen1[w])+__builtin_popcountll(twoRun&~seen2[w]&~incompatible);
            seen1[w]=(seen1[w]|oneRun)&g;
            seen2[w]=(seen2[w]|twoRun)&f;
            if constexpr(Seg){
                longStarts[w]=start&r&s;lcount+=__builtin_popcountll(longStarts[w]);continue;
            }
            U omit=(skip[w]<<1)|cit,award=(win[w]<<1)|hit,longer=start&r&s;
            cit=skip[w]>>63;hit=win[w]>>63;
            B+=__builtin_popcountll(longer&award);
            for(U mask=longer&~omit;mask;mask&=mask-1){
                int bit=__builtin_ctzll(mask),a=w*64+bit,z=w;
                U t=(~g)&(-1ull<<bit);
                while(!t)t=~one[y][++z];
                int b=z*64+__builtin_ctzll(t);
                if(!nearbyB(y,a,b-1)){
                    if(b-a<4)runB<false>(y,a,b-1);else runB<Vec>(y,a,b-1);
                }
            }
        }
#ifdef __x86_64__
        if constexpr(Seg){
            if(lcount>n/29)segB(y);
            else for(int w=0;w<W;++w)for(U m=longStarts[w];m;m&=m-1){
                int bit=__builtin_ctzll(m),a=w*64+bit,z=w;
                U t=(~one[y][w])&(-1ull<<bit);
                while(!t)t=~one[y][++z];
                int b=z*64+__builtin_ctzll(t);
                if(!nearbyB(y,a,b-1))runB<Vec>(y,a,b-1);
            }
        }
#endif
    }
}
#ifdef __x86_64__
__attribute__((target("avx2,popcnt"))) void solveV(){broadB<true,3>();}
__attribute__((target("avx512f,avx512dq,avx512vpopcntdq,avx2,popcnt"))) void solve512(){broadB<true,2>();}
__attribute__((target("avx512f,avx512dq,avx512bw,avx512vpopcntdq,avx2,popcnt"))) void solve512Seg(){
    for(int p=0;p<5;++p)for(int j=0;j<32;++j)idPerm[p][j]=(j-(1<<p))&31;
    broadB<true,2,true>();
}
#endif
bool trivial(){
    U a=0,b=0;
    int W=(n+63)>>6;
    for(int i=0;i<n;++i)for(int w=0;w<W;++w){
        U t=one[i][w];
        a|=t;
        U m=(w+1==W && (n&63))?(1ull<<(n&63))-1:-1ull;
        b|=t^m;
        if(a&&b)return false;
    }
    puts(a?"1 1":"0 0");return true;
}
void parseFallback(){
    len=fread(in,1,CAP,stdin);
    int c;pos=0;do{c=getc0();}while(c>=0 && c<=32);
    n=0;
    while(c>='0'&&c<='9'){n=10*n+c-'0';c=getc0();}
    if(!n)return;
    size_t cells=size_t(n)*n;
    bool direct=pos<len && c>=0 && c<=32 &&
      ((len-pos==2*cells && in[len-1]<=32) ||
       (len-pos==2*cells-1 && in[len-1]>32));
    if(direct)parseScalar(in+pos);else parseSlow();
}
int main(){
#ifdef __x86_64__
    bool avx=__builtin_cpu_supports("avx2");
#ifdef SCALAR_TEST
    avx=false;
#endif
    if(avx && __builtin_cpu_supports("bmi2") && __builtin_cpu_supports("popcnt"))parseStream();
    else parseFallback();
    if(!n)return 0;
    if(trivial())return 0;
    bool wide=avx;
#ifdef AVX2_TEST
    wide=false;
#endif
    if(wide && __builtin_cpu_supports("popcnt") && __builtin_cpu_supports("avx512f") && __builtin_cpu_supports("avx512dq") && __builtin_cpu_supports("avx512vpopcntdq")){
        if(__builtin_cpu_supports("avx512bw"))solve512Seg();else solve512();
    }
    else if(avx && __builtin_cpu_supports("popcnt"))solveV();
    else{broadB<false,1>();}
#else
    parseFallback();
    if(!n || trivial())return 0;
    broadB<false,1>();
#endif
    printf("%d %d\n",A,B);
}
