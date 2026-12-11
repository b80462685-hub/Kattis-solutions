#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
constexpr int N=200000, K=1<<16, P=1<<18;
constexpr U MASK=UINT_MAX;
static U point[N], temp[N], yorder[N], ytemp[N];
static unsigned hist[K+1], pos[K], smallHist[2048], nonempty[K];
static int meta[N], mate[N];
static U b0[3200],b1[50],b2;
static char ib[(1<<18)+64], ob[4000010], *r=ib,*ie=ib,*w=ob;
inline void refill() {
    if(ie-r>=40) return;
    int a=ie-r;
    memmove(ib,r,a);r=ib;ie=ib+a+fread(ib+a,1,(1<<18)-a,stdin);
    *ie=0;
}
inline int rd() {
    while(*r<=' ') ++r;
    bool sign=*r=='-'; r+=sign;
    U x; memcpy(&x,r,8);
    U e=(~x)&0x1010101010101010ULL;
    unsigned k=e ? (__builtin_ctzll(e)>>3) : 8;
    r+=k;
    x=(x&0x0f0f0f0f0f0f0f0fULL)<<(8*(8-k));
    x=((x*2561)>>8)&0x00ff00ff00ff00ffULL;
    x=((x*6553601)>>16)&0x0000ffff0000ffffULL;
    int v=(x*42949672960001ULL)>>32;
    if(k==8 && unsigned(*r-'0')<10) {
        v=10*v+(*r++-'0');
        if(unsigned(*r-'0')<10) v=10*v+(*r++-'0');
    }
    ++r;
    return sign ? -v : v;
}
inline void skip() {
    while(*r<=' ') ++r;
    r+=*r=='-';
    U x;memcpy(&x,r,8);
    U e=(~x)&0x1010101010101010ULL;
    if(e) r+=(__builtin_ctzll(e)>>3)+1;
    else { r+=8;while(*r>' ')++r;++r; }
}
void big(U *a,U *b,int n) {
    U un=a[0], in=a[0];
    for(int i=1;i<n;++i) un|=a[i],in&=a[i];
    U diff=un^in;
    U *start=a;
    int width=n<4096?8:11, cap=1<<width, mask=cap-1;
    for(int p=0;diff;diff>>=width,p+=width) if(diff&mask) {
        auto count=smallHist; memset(count,0,cap*sizeof(unsigned));
        for(int i=0;i<n;++i) ++count[(a[i]>>p)&mask];
        unsigned z=0;
        for(int j=0;j<cap;++j) {unsigned x=count[j];count[j]=z;z+=x;}
        for(int i=0;i<n;++i) b[count[(a[i]>>p)&mask]++]=a[i];
        swap(a,b);
    }
    if(a!=start) copy(a,a+n,b);
}
inline void cs(U &a,U &b) {U x=min(a,b); b=max(a,b); a=x;}
inline void local(U *a,U *b,int n) {
    if(n==2) {cs(a[0],a[1]);return;}
    if(n==4) {
        cs(a[0],a[1]);cs(a[2],a[3]);cs(a[0],a[2]);cs(a[1],a[3]);cs(a[1],a[2]);
        return;
    }
    if(n>=80 && is_sorted(a,a+n)) return;
    if(n<=16) {
        for(int i=1;i<n;++i) {
            U x=a[i];int j=i;
            while(j && a[j-1]>x) {a[j]=a[j-1];--j;}
            a[j]=x;
        }
    } else if(n<80) sort(a,a+n);
    else big(a,b,n);
}
template<bool rows>
void localMajor(U *a,U *b,int n) {
    if(n<64) {local(a,b,n);return;}
    unsigned mi=a[0]>>32,ma=mi;
    for(int i=1;i<n;++i) {unsigned v=a[i]>>32;mi&=v;ma|=v;}
    unsigned diff=mi^ma;
    U *start=a;
    int width=n<512?8:9, cap=1<<width, mask=cap-1;
    for(int p=32;diff;diff>>=width,p+=width) if(diff&mask) {
        unsigned count[512];memset(count,0,cap*sizeof(unsigned));
        for(int i=0;i<n;++i) ++count[(a[i]>>p)&mask];
        unsigned z=0;
        for(int j=0;j<cap;++j) {unsigned x=count[j];count[j]=z;z+=x;}
        for(int i=0;i<n;++i) b[count[(a[i]>>p)&mask]++]=a[i];
        swap(a,b);
    }
    if(a!=start) {copy(a,a+n,b);swap(a,b);}
    if constexpr(!rows) {
        for(int i=0,j;i<n;i=j) {
            U key=a[i]>>32;
            for(j=i+1;j<n && (a[j]>>32)==key;++j){}
            local(a+i,b+i,j-i);
        }
    }
}
inline bool rankRows(U *a,int l,int r,int &y) {
    for(int i=l;i<r;i+=2) {
        U key=a[i]>>32;
        if((a[i+1]>>32)!=key) return false;
        meta[unsigned(a[i])]=y<<1;
        meta[unsigned(a[i+1])]=(y<<1)|1;
        if(i+2==r || (a[i+2]>>32)!=key) ++y;
    }
    return true;
}
template<bool rows>
U *order(U *a,U *b,int n,unsigned lo,unsigned hi,int &y) {
    constexpr int shift=32;
    if(n<32) {
        local(a,b,n);
        if constexpr(rows) { if(!rankRows(a,0,n,y))return nullptr; }
        else {for(int i=0;i<n;i+=2) if((a[i]>>32)!=(a[i+1]>>32))return nullptr;}
        return a;
    }
    int bits=bit_width(hi-lo), drop=max(0,bits-min(16,int(bit_width(unsigned(n)))));
    unsigned k=((hi-lo)>>drop)+1;
    if(k>128) {
        U active=0;
        const int stride=n/32;
        for(int i=0;i<32;++i) {
            unsigned q=((unsigned(a[i*stride]>>32)-lo)>>drop)*2654435761u;
            active|=U(1)<<(q>>26);
        }
        if(popcount(active)<=8) {
            drop=max(0,bits-4);
            k=((hi-lo)>>drop)+1;
        }
    }
    memset(hist,0,(k+1)*sizeof(unsigned));
    for(int i=0;i<n;++i) ++hist[(((a[i]>>shift)-lo)>>drop)+1];
    unsigned seen=0;
    for(unsigned i=0;i<k;++i) {
        nonempty[seen]=i;
        seen+=(hist[i+1]!=0);
        pos[i]=hist[i];
        hist[i+1]+=hist[i];
    }
    for(int i=0;i<n;++i) b[pos[((a[i]>>shift)-lo)>>drop]++]=a[i];
    for(unsigned j=0;j<seen;++j) {
        unsigned i=nonempty[j];
        int l=hist[i],r=hist[i+1];
        if((r-l)&1)return nullptr;
        localMajor<rows>(b+l,a+l,r-l);
        if constexpr(rows) { if(!rankRows(b,l,r,y))return nullptr; }
        else for(int i=l;i<r;i+=2) if((b[i]>>32)!=(b[i+1]>>32))return nullptr;
    }
    return b;
}
static unsigned h0[1<<16],h1[1<<16];
U* xsort(U*a,U*b,int n,unsigned lo,unsigned hi) {
    bool full=n<16000;
    if(full) {
        int unused;
        return order<false>(a,b,n,lo,hi,unused);
    } else {
        unsigned diff=hi-lo;
        constexpr int width=16, mask=(1<<width)-1;
        unsigned limit0=min<unsigned>(diff,mask)+1, limit1=(diff>>width)+1;
        memset(h0,0,limit0*sizeof(unsigned));
        memset(h1,0,limit1*sizeof(unsigned));
        if(limit1<=1) {
            for(int i=0;i<n;++i) ++h0[unsigned(a[i]>>32)-lo];
        } else {
            for(int i=0;i<n;++i) {
                unsigned x=(a[i]>>32)-lo;
                ++h0[x&mask];++h1[x>>width];
            }
        }
        auto offset=[](unsigned *h,unsigned len) {
            unsigned off=0;
            for(unsigned j=0;j<len;++j) {unsigned t=h[j];h[j]=off;off+=t;}
        };
        offset(h0,limit0);
        for(int i=0;i<n;++i) b[h0[(unsigned(a[i]>>32)-lo)&mask]++]=a[i];
        if(limit1>1) {
            offset(h1,limit1);
            for(int i=0;i<n;++i) a[h1[(unsigned(b[i]>>32)-lo)>>width]++]=b[i];
        } else swap(a,b);
    }
    for(int i=0,j;i<n;i=j) {
        U key=a[i]>>32;
        for(j=i+1;j<n && (a[j]>>32)==key;++j){}
        if((j-i)&1)return nullptr;
        local(a+i,b+i,j-i);
    }
    return a;
}
U *ysort(U*a,U*b,int n,unsigned lo,unsigned hi) {
    unsigned diff=hi-lo;
    constexpr int width=15, mask=(1<<width)-1;
    unsigned limit0=min<unsigned>(diff,mask)+1, limit1=(diff>>width)+1;
    memset(h0,0,limit0*sizeof(unsigned));
    memset(h1,0,limit1*sizeof(unsigned));
    if(limit1<=1) {
        for(int i=0;i<n;++i) ++h0[unsigned(a[i]>>32)-lo];
    } else {
        for(int i=0;i<n;++i) {
            unsigned x=(a[i]>>32)-lo;
            ++h0[x&mask];++h1[x>>width];
        }
    }
    auto offset=[](unsigned *h,unsigned len) {
        unsigned off=0;
        for(unsigned j=0;j<len;++j) {unsigned t=h[j];h[j]=off;off+=t;}
    };
    offset(h0,limit0);
    for(int i=0;i<n;++i) b[h0[(unsigned(a[i]>>32)-lo)&mask]++]=a[i];
    if(limit1<=1) return b;
    offset(h1,limit1);
    for(int i=0;i<n;++i) a[h1[(unsigned(b[i]>>32)-lo)>>width]++]=b[i];
    return a;
}
inline U upto(int i) {return ~0ULL>>(63-(i&63));}
inline void update(int y) {
    int w=y>>6,h=w>>6;
    U old=b0[w],bit=U(1)<<(y&63);
    U now=old^bit;
    b0[w]=now;
    if(bool(old)==bool(now)) return;
    old=b1[h];bit=U(1)<<(w&63);
    now=old^bit;
    b1[h]=now;
    if(bool(old)!=bool(now)) b2^=U(1)<<h;
}
inline bool cross(int l,int r) {
    if(l>r) return false;
    int a=l>>6,b=r>>6;
    U left=~0ULL<<(l&63),right=upto(r);
    if(a==b) return b0[a]&left&right;
    if((b0[a]&left)|(b0[b]&right)) return true;
    if(++a>--b) return false;
    int p=a>>6,q=b>>6;
    left=~0ULL<<(a&63);right=upto(b);
    if(p==q)return b1[p]&left&right;
    if((b1[p]&left)|(b1[q]&right))return true;
    if(++p>--q)return false;
    return b2&(~0ULL<<p)&upto(q);
}
inline bool join(int y,int z,int sides) {
    if(sides==0) {mate[y]=z;mate[z]=y;}
    else if(sides==3) {
        int a=mate[y],b=mate[z];
        if(a==z) return true;
        mate[a]=b;mate[b]=a;
    } else {
        if(sides==2) swap(y,z);
        int a=mate[y];mate[z]=a;mate[a]=z;
    }
    return false;
}
// A small-frontier sweep can skip global y sorting entirely.  On a
// wide column the normal compressed-coordinate sweep resumes at this cut.
int smallSweep(U *a,int n,int &cut,unsigned &live,int sy[],int partner[]) {
    unsigned used=0;
    for(int i=0,j;i<n;i=j) {
        U key=a[i]>>32;
        for(j=i;j<n && (a[j]>>32)==key && j-i<=8;++j){}
        if(j-i>8) {cut=i;live=used;return -1;}
        int s[8];
        unsigned close=0;
        for(int p=i;p<j;++p) {
            unsigned y=a[p]&MASK;
            int k=-1;
            for(unsigned u=used;u;u&=u-1) {
                int q=__builtin_ctz(u);
                if((a[sy[q]]&MASK)==y) {k=q;close|=1u<<q;break;}
            }
            s[p-i]=k;
        }
        if(popcount(used)+j-i-2*popcount(close)>4) {cut=i;live=used;return -1;}
        unsigned across=used^close;
        for(int p=i;p<j;p+=2) {
            unsigned l=a[p]&MASK,r=a[p+1]&MASK;
            for(unsigned u=across;u;u&=u-1) {
                unsigned y=a[sy[__builtin_ctz(u)]]&MASK;
                if(l<y && y<r)return 0;
            }
        }
        for(int p=i;p<j;p+=2) {
            int u=s[p-i],v=s[p-i+1];
            if(u>=0 && v>=0) {
                int x=partner[u],y=partner[v];
                if(x==v)return p+2==n && used==((1u<<u)|(1u<<v));
                partner[x]=y;partner[y]=x;used^=(1u<<u)|(1u<<v);
            } else if(u>=0) sy[u]=p+1;
            else if(v>=0) sy[v]=p;
            else {
                u=__builtin_ctz(~used);used|=1u<<u;
                v=__builtin_ctz(~used);used|=1u<<v;
                sy[u]=p;sy[v]=p+1;partner[u]=v;partner[v]=u;
            }
        }
    }
    return 0;
}
template<int depth>
bool finish(U *a,int n,int cut,unsigned active,const int *sy,const int *partner,int y) {
    U tiny=0;
    if constexpr(depth>0) memset(b0,0,(1+(y>>6))*sizeof(U));
    if constexpr(depth>1) memset(b1,0,(1+(y>>12))*sizeof(U));
    b2=0;
    auto toggle=[&](int y) {
        if constexpr(depth==0) tiny^=U(1)<<y;
        else if constexpr(depth==1) {
            U &v=b0[y>>6], old=v;
            v^=U(1)<<(y&63);
            if(bool(old)!=bool(v)) tiny^=U(1)<<(y>>6);
        } else update(y);
    };
    auto overlap=[&](int l,int r) -> bool {
        if(l>r)return false;
        if constexpr(depth==0) return tiny&(~0ULL<<l)&upto(r);
        else if constexpr(depth==1) {
            int a=l>>6,b=r>>6;
            U s=~0ULL<<(l&63),t=upto(r);
            if(a==b)return b0[a]&s&t;
            if((b0[a]&s)|(b0[b]&t))return true;
            return a+1<b && (tiny&(~0ULL<<(a+1))&upto(b-1));
        } else return cross(l,r);
    };
    for(unsigned u=active;u;u&=u-1) {
        int p=__builtin_ctz(u);
        int a=meta[sy[p]]>>1,b=meta[sy[partner[p]]]>>1;
        mate[a]=b;toggle(a);
    }
    for(int i=cut,j;i<n;i=j) {
        U x=a[i]>>32;
        if(i+2==n || (a[i+2]>>32)!=x) {
            j=i+2;
            int k=meta[i],l=meta[i+1],y=k>>1,z=l>>1;
            if(k&1)toggle(y);
            if(l&1)toggle(z);
            if(overlap(y+1,z-1))return false;
            if(join(y,z,(k&1)|((l&1)<<1))) return j==n;
            if(!(k&1))toggle(y);
            if(!(l&1))toggle(z);
        } else {
            for(j=i;j<n && (a[j]>>32)==x;++j)
                if(meta[j]&1) toggle(meta[j]>>1);
            for(int p=i;p<j;p+=2) {
                int k=meta[p],l=meta[p+1],y=k>>1,z=l>>1;
                if(overlap(y+1,z-1))return false;
                if(join(y,z,(k&1)|((l&1)<<1))) return p+2==n;
            }
            for(int p=i;p<j;++p) if(!(meta[p]&1)) toggle(meta[p]>>1);
        }
    }
    return false;
}
bool solve(int n,unsigned xmin,unsigned xmax,unsigned ymin,unsigned ymax) {
    if(xmin==xmax || ymin==ymax) return false;
    if(n==4) {
        int x=0,y=0;
        for(int i=1;i<4;++i) {
            U diff=point[i]^point[0];
            if(!(diff>>32)) x=i;
            if(!(diff&MASK)) y=i;
        }
        if(!x || !y)return false;
        U corner=(point[y]&~MASK)|(point[x]&MASK);
        return point[6-x-y]==corner;
    }
    U *a=xsort(point,temp,n,xmin,xmax);
    if(!a)return false;
    int cut=0,sy[8]{},partner[8]{};
    unsigned active=0;
    int z=smallSweep(a,n,cut,active,sy,partner);
    if(z>=0)return z;
    for(int i=0;i<n;++i) yorder[i]=((a[i]&MASK)<<32)|i;
    int y=0;
    if(n<16000) {
        if(!order<true>(yorder,ytemp,n,ymin,ymax,y)) return false;
    } else {
        U *b=ysort(yorder,ytemp,n,ymin,ymax);
        if(!rankRows(b,0,n,y)) return false;
    }
    --y;
    if(y<64) return finish<0>(a,n,cut,active,sy,partner,y);
    if(y<4096) return finish<1>(a,n,cut,active,sy,partner,y);
    return finish<2>(a,n,cut,active,sy,partner,y);
}

int main() {
    refill(); int t=rd();
    while(t--) {
        refill(); int n=rd();bool ok=false;
        if(n<4 || (n&1)) {
            for(int i=0;i<n;++i) {refill();skip();skip();}
        } else {
            U inter=~0ULL,uni=0,par=0;
            auto emit=[&](int i,unsigned x,unsigned y) {
                U a=(U(x)<<32)|y;
                inter&=a;uni|=a;par^=a;
                point[i]=a;
            };
            int sample=n>1000?256:0;
            U seenx=0,seeny=0;
            for(int i=0;i<sample;++i) {
                refill();unsigned x=rd()+1000000000,y=rd()+1000000000;
                seenx|=U(1)<<((x*2654435761u)>>26);
                seeny|=U(1)<<((y*2654435761u)>>26);
                emit(i,x,y);
            }
            if(popcount(seeny)>2*popcount(seenx)) {
                for(int i=0;i<sample;++i)
                    point[i]=((point[i]&MASK)<<32)|(point[i]>>32);
                inter=rotl(inter,32);uni=rotl(uni,32);par=rotl(par,32);
                for(int i=sample;i<n;++i) {
                    refill();unsigned x=rd()+1000000000,y=rd()+1000000000;
                    emit(i,y,x);
                }
            } else {
                for(int i=sample;i<n;++i) {
                    refill();unsigned x=rd()+1000000000,y=rd()+1000000000;
                    emit(i,x,y);
                }
            }
            ok=!par && solve(n,inter>>32,uni>>32,inter&MASK,uni&MASK);
        }
        if(ok) {memcpy(w,"YES\n",4);w+=4;}
        else {memcpy(w,"NO\n",3);w+=3;}
    }
    fwrite(ob,1,w-ob,stdout);
}
