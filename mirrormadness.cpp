#include <bits/stdc++.h>
#include <tmmintrin.h>
#pragma GCC target("ssse3")
using namespace std;

using U = uint64_t;
constexpr int N=500005, D=250002, X=500000;
static char ib[(1<<16)+64], ob[9000040];
static char *in=ib, *ie=ib, *out=ob;
static uint32_t three[1001];
static U var[1001];
static int off[(N+15)/16];

static int head[1000001], loc[N], hold[2][2*D+1];
static array<int,3> ve[N];
static int points, active;
constexpr int EDGE=(1<<19)-1, BDIR=1<<19, ADIR=1<<20, BSHORT=1<<21, ASHORT=1<<22;
static U row[N];
static U ray[N];

inline void refill() {
    if (ie-in>=48) return;
    int n=ie-in;
    memmove(ib,in,n);
    in=ib;
    ie=ib+n+fread(ib+n,1,(1<<16)-n,stdin);
    memset(ie,0,16);
}
inline int read() {
    while (*in<=' ') {
        if (ie-in<20) refill();
        unsigned bits=_mm_movemask_epi8(_mm_cmpgt_epi8(
            _mm_loadu_si128(reinterpret_cast<const __m128i*>(in)),_mm_set1_epi8(' ')));
        if (bits) {in+=__builtin_ctz(bits);break;}
        in+=16;
    }
    if (ie-in<8) refill();
    int sign=*in=='-';
    in+=sign;
    // A coordinate magnitude has at most seven decimal digits.
    U w;
    memcpy(&w,in,8);
    unsigned n=__builtin_ctzll((~w)&0x1010101010101010ULL)/8;
    in+=n;
    w=(w & 0x0f0f0f0f0f0f0f0fULL) << (8*(8-n));
    w=((w*2561)>>8)&0x00ff00ff00ff00ffULL;
    w=((w*6553601)>>16)&0x0000ffff0000ffffULL;
    int a=(w*42949672960001ULL)>>32;
    return sign ? -a : a;
}
consteval auto parseCodes() {
    array<unsigned char,65536> out{};
    out.fill(255);
    for(int dx=1;dx<=7;++dx) for(int dy=1;dy<=7;++dy) for(int sx=0;sx<=1;++sx) for(int sy=0;sy<=1;++sy) {
        int len=2+dx+dy+sx+sy;
        if(len>16)continue;
        int bits=(((1<<dx)-1)<<(1+sx)) | (((1<<dy)-1)<<(2+dx+sx+sy));
        int step=1<<min(16,len+1);
        for(int p=bits;p<65536;p+=step)
            out[p]=(dx-1)|((dy-1)<<3)|(sx<<6)|(sy<<7);
    }
    return out;
}
consteval auto parseTargets() {
    array<array<signed char,16>,256> out{};
    for(int code=0;code<256;++code) {
        int dx=1+(code&7),dy=1+((code>>3)&7);
        int sx=(code>>6)&1,sy=(code>>7)&1;
        auto& row=out[code];row.fill(-1);
        for(int i=0;i<dx;++i)row[8-dx+i]=1+sx+i;
        for(int i=0;i<dy;++i)row[16-dy+i]=2+dx+sx+sy+i;
    }
    return out;
}
static constexpr auto parseCode=parseCodes();
alignas(16) static constexpr auto parseTarget=parseTargets();

inline void vertexDynamic(int &x,int &y) {
    auto a=_mm_loadu_si128(reinterpret_cast<const __m128i*>(in));
    unsigned seen=_mm_movemask_epi8(_mm_slli_epi64(a,3));
    int code=parseCode[seen];
    if (code!=255) {
        int dx=1+(code&7),dy=1+((code>>3)&7),sx=(code>>6)&1,sy=code>>7;
        int mid=1+dx+sx,len=mid+1+dy+sy;
        if (in[0]<=' ' && ((!sx)||in[1]=='-')
                       && in[mid]<=' ' && ((!sy)||in[mid+1]=='-') && in[len]<=' ') {
            const auto b=_mm_and_si128(_mm_shuffle_epi8(a,
                _mm_load_si128(reinterpret_cast<const __m128i*>(&parseTarget[code]))),
                _mm_set1_epi8(15));
            const auto c=_mm_maddubs_epi16(b,_mm_set1_epi16(0x010a));
            const auto d=_mm_madd_epi16(c,_mm_set1_epi32(0x00010064));
            const auto e=_mm_add_epi32(_mm_madd_epi16(d,_mm_setr_epi16(10000,0,1,0,10000,0,1,0)),
                _mm_shuffle_epi32(d,0xf5));
            int u=_mm_cvtsi128_si32(e),v=_mm_cvtsi128_si32(_mm_srli_si128(e,8));
            x=(u^-sx)+sx; y=(v^-sy)+sy;
            in+=len;
            return;
        }
    }
    x=read();y=read();
}

template<int SX, int SY> inline bool vertexSix(int &x,int &y) {
    constexpr int size=14+SX+SY, mid=6+SX;
    const auto a=_mm_loadu_si128(reinterpret_cast<const __m128i*>(in));
    // Fast path: exactly 6 digits per magnitude, spaces/newlines before
    // each token. The generic parser handles every other layout.
    int seen=_mm_movemask_epi8(_mm_slli_epi64(a,3));
    constexpr int digits=(63<<(1+SX)) | (63<<(mid+2+SY));
    if ((seen&((1u<<size)-1))!=digits ||
        (SX && in[1]!='-') || (SY && in[mid+2]!='-') ||
        in[0]!='\n' || in[mid+1]!=' ' || in[size]>' ') return false;
    const auto b=_mm_and_si128(_mm_shuffle_epi8(a,_mm_setr_epi8(
        -1,-1,1+SX,2+SX,3+SX,4+SX,5+SX,6+SX,
        -1,-1,mid+2+SY,mid+3+SY,mid+4+SY,mid+5+SY,mid+6+SY,mid+7+SY)),
        _mm_set1_epi8(15));
    const auto c=_mm_maddubs_epi16(b,_mm_set1_epi16(0x010a));
    const auto d=_mm_madd_epi16(c,_mm_set1_epi32(0x00010064));
    const auto e=_mm_add_epi32(_mm_madd_epi16(d,_mm_setr_epi16(10000,0,1,0,10000,0,1,0)),
        _mm_shuffle_epi32(d,0xf5));
    // Combine the two partial sums in each half.
    x=_mm_cvtsi128_si32(e);
    y=_mm_cvtsi128_si32(_mm_srli_si128(e,8));
    if constexpr(SX) x=-x;
    if constexpr(SY) y=-y;
    in+=size;
    return true;
}
inline void vertexFixed(int &x,int &y) {
    if (in[1]=='-') {
        if (in[9]=='-') { if (vertexSix<1,1>(x,y))return; }
        else { if (vertexSix<1,0>(x,y))return; }
    } else {
        if (in[8]=='-') { if (vertexSix<0,1>(x,y))return; }
        else { if (vertexSix<0,0>(x,y))return; }
    }
    vertexDynamic(x,y);
}

// Handle uneven spacing without abandoning the packed six-digit parse.
inline bool vertexSpaced(int &x,int &y) {
    auto before=[](const char* q) {
        return _mm_movemask_epi8(_mm_cmpgt_epi8(
            _mm_loadu_si128(reinterpret_cast<const __m128i*>(q)),_mm_set1_epi8(' ')));
    };
    constexpr U mask=0x0010101010101010ULL, six=0x0000101010101010ULL;
    unsigned all=unsigned(before(in)) | (unsigned(before(in+16))<<16);
    if (!all) return false;
    int pos=__builtin_ctz(all);
    const char* u=in+pos;
    int sx=*u=='-'; u+=sx;
    int ue=pos+sx+6;
    if (ue>=31 || (all&(1u<<ue))) return false;
    U wu; memcpy(&wu,u,8);
    if ((wu&mask)!=six)return false;
    unsigned right=all>>ue;
    if (!right)return false;
    const char* v=in+(ue+__builtin_ctz(right));
    int sy=*v=='-';v+=sy;
    U wv;memcpy(&wv,v,8);
    if ((wv&mask)!=six || v[6]>' ')return false;
    auto packed=_mm_set_epi64x(wv,wu);
    const auto c=_mm_and_si128(_mm_shuffle_epi8(packed,_mm_setr_epi8(
        -1,-1,0,1,2,3,4,5,-1,-1,8,9,10,11,12,13)),_mm_set1_epi8(15));
    const auto d=_mm_madd_epi16(_mm_maddubs_epi16(c,_mm_set1_epi16(0x010a)),
                              _mm_set1_epi32(0x00010064));
    const auto e=_mm_add_epi32(_mm_madd_epi16(d,_mm_setr_epi16(10000,0,1,0,10000,0,1,0)),
                               _mm_shuffle_epi32(d,0xf5));
    int q=_mm_cvtsi128_si32(e), r=_mm_cvtsi128_si32(_mm_srli_si128(e,8));
    x=(q^-sx)+sx; y=(r^-sy)+sy;
    in=const_cast<char*>(v+6);
    return true;
}
inline void vertex(int &x,int &y) {
    if (in[1]<=' ') {
        if (*in=='\r' && in[1]=='\n') ++in;
        else {
            if (ie-in>=48 && vertexSpaced(x,y)) return;
            x=read();y=read();return;
        }
    }
#ifdef DYNAMIC
    vertexDynamic(x,y);
#else
    vertexFixed(x,y);
#endif
}
inline void put(int a, char delim) {
    *out='-';
    out+=(a<0);
    unsigned x=abs(a), q=x/1000, r=x%1000;
    U v=var[q?q:r], u=uint32_t(v);
    int len=v>>32;
    if (q) u|=U(three[r])<<(8*len),len+=3;
    u|=U(delim)<<(8*len);
    memcpy(out,&u,8);
    out+=len+1;
}

template<int SX, int SY> inline bool putPair(int x,int y) {
    unsigned a=SX?-x:x, b=SY?-y:y;
    if (a-100000U>899999U || b-100000U>899999U) return false;
    unsigned q=a/1000, t=b/1000;
    U u=three[q] | (U(three[a-q*1000])<<24) | (U(' ')<<48);
    U v=three[t] | (U(three[b-t*1000])<<24) | (U('\n')<<48);
    if constexpr(SX) u=(u<<8)|'-';
    if constexpr(SY) v=(v<<8)|'-';
    memcpy(out,&u,8);
    memcpy(out+7+SX,&v,8);
    out+=14+SX+SY;
    return true;
}
template<int SX, int SY> int trace(int first,int m) {
    int i=0,id=first;
    U v=ray[id];
    while (i<m) {
        id=v>>42;
        v=ray[id];
        int x=int(v&2097151)-1000000, y=int((v>>21)&2097151)-1000000;
        if (!putPair<SX,SY>(x,y)) {put(x,' ');put(y,'\n');}
        ++i; off[(i+15)>>4]=out-ob;
        if (id==first) break;
    }
    return i;
}

inline void point(int x,int y,int c,int d,int &first) {
    const int id=++points;
    // Two 21-bit coordinates and a 19-bit directed successor.
    ray[id]=U(x+1000000) | (U(y+1000000)<<21);
    if (x==c && y==d) first=id;
    int i=((x-y-c+d)>>1)+D, j=((x+y-c-d)>>1)+D;
    int a=hold[0][i], b=hold[1][j];
    // The pair is directed to the right exactly when its slope-specific
    // diagonal intercept equals sx-sy modulo four.
    if (a) {
        int t=(a^id)&-(i&1);
        ray[a^t]|=U(id^t)<<42;
    }
    if (b) {
        int t=(b^id)&-((j^d)&1);
        ray[b^t]|=U(id^t)<<42;
    }
    hold[0][i]=a?0:id;
    hold[1][j]=b?0:id;
}
inline void toggle(int h,int y) {
    int u=loc[h];
    if (u) {
        U b=row[active--];
        row[u]=b;
        loc[uint32_t(b)]=u;
        loc[h]=0;
    } else {
        loc[h]=++active;
        row[active]=(U(uint32_t(y))<<32) | unsigned(h);
    }
}
inline void period(int i,int m) {
    if (i<m) {
        unsigned goal=(out-ob)*(m/i);
        while (out-ob<goal) {
            unsigned c=min<unsigned>(out-ob,goal-(out-ob));
            memcpy(out,ob,c);
            out+=c;
        }
        int r=m%i;
        const char *q=ob+off[r>>4];
        for (int j=r&15;j;--j) q=static_cast<const char*>(memchr(q,'\n',out-q))+1;
        memcpy(out,ob,q-ob);
        out+=q-ob;
    }
    fwrite(ob,1,out-ob,stdout);
}
int main() {
    refill();
    int n=read(),m=read(),lo=INT_MAX,hi=INT_MIN;
    refill();
    int x0=read(), y0=read(), x1=read(), y1=read(), z=0,lastX=0,firstX=0, longH=0;
    auto edge=[&](int x,int a,int b) {
        lo=min(lo,x); hi=max(hi,x);
        int k=(x>>1)+X;
        int flag=0;
        if (z==0) firstX=x;
        else if (x==lastX+2) {ve[z][2]|=BDIR|BSHORT;flag=ASHORT;}
        else if (x==lastX-2) {ve[z][2]|=BSHORT;flag=ADIR|ASHORT;}
        else ++longH;
        lastX=x;
        ++z;
        ve[z]={a,b,head[k]|flag}; head[k]=z;
    };
    // Read just the vertical edges, cyclically. The horizontal edge with
    // ID j connects the end of vertical edge j to the next one.
    if (x0==x1) {
        edge(x0,y0,y1);
        for (int i=2;i<n;i+=2) {
            refill();
            int x,a,h,b; vertex(x,a); vertex(h,b);
            edge(x,a,b);
        }
    } else {
        for (int i=1;i<n-1;i+=2) {
            refill();
            int h,b; vertex(h,b);
            edge(x1,y1,b);
            vertex(x1,y1);
        }
        edge(x1,y1,y0);
    }
    if (firstX==lastX+2) ve[z][2]|=BDIR|BSHORT,ve[1][2]|=ASHORT;
    else if (firstX==lastX-2) ve[z][2]|=BSHORT,ve[1][2]|=ADIR|ASHORT;
    else ++longH;
    refill();
    int sx=read(), sy=read();
    for (int i=0;i<=1000;++i) {
        int a=i; uint32_t w=0;
        for (int j=3;j>=0;--j) w|=uint32_t('0'+a%10)<<(8*j),a/=10;
        int skip=i>=1000?0:i>=100?1:i>=10?2:3;
        three[i]=w>>8;
        var[i]=(w>>(8*skip)) | (U(4-skip)<<32);
    }
    if (n==4) {
        int bot=min(ve[1][0],ve[1][1]), top=max(ve[1][0],ve[1][1]);
        int x=sx,y=sy,dx=1,dy=1,i=0;
        while (i<m) {
            int u=dx>0?hi-x:x-lo,v=dy>0?top-y:y-bot,t=min(u,v);
            x+=dx*t; y+=dy*t;
            if (u<v) dx=-dx; else dy=-dy;
            put(x,' '); put(y,'\n');
            ++i; off[(i+15)>>4]=out-ob;
            if (x==sx && y==sy && dx==1 && dy==1) break;
        }
        period(i,m);
        return 0;
    }
    int first=0, edges=n/2;
    // At even x enumerate vertical-edge points. After toggling the incident
    // horizontal edges, the active set supplies all points at odd x+1.
    auto sweep=[&]<bool HasLong>() {
        for (int x=lo;x<=hi;x+=2) {
            int e=head[(x>>1)+X];
            for (int j=e;j;j=ve[j][2]&EDGE) {
                auto [a,b,flags]=ve[j];
                if constexpr (HasLong) {
                    if (!(flags&BSHORT)) toggle(j,b);
                    if (!(flags&ASHORT)) toggle(j==1?edges:j-1,a);
                }
                if (a>b) swap(a,b);
                for (int y=a+1;y<b;y+=2) point(x,y,sx,sy,first);
            }
            for (int j=e;j;j=ve[j][2]&EDGE) {
                auto [a,b,flags]=ve[j];
                if (flags&ADIR) point(x+1,a,sx,sy,first);
                if (flags&BDIR) point(x+1,b,sx,sy,first);
            }
            if constexpr(HasLong)
                for (int j=1;j<=active;++j) point(x+1,int(row[j]>>32),sx,sy,first);
        }
    };
    if (longH) sweep.template operator()<true>();
    else sweep.template operator()<false>();
    int i=sx<0 ? (sy<0?trace<1,1>(first,m):trace<1,0>(first,m)) :
                  (sy<0?trace<0,1>(first,m):trace<0,0>(first,m));
    period(i,m);
}
