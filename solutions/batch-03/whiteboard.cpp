#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
using L=int64_t;
constexpr int N=1000005,W=(N+63)/64,M=(W+63)/64,K=(M+63)/64;
static U seen[125005], ink[125005], masks[2][8][8];
static U unit[2][W], lower[2][M], mid[2][K], upper[2];
static int moveData[N], line[2][N], h,w,tw,th;
static char buf[(1<<18)+64], *p=buf, *endp=buf;
static L lowtime=0,hightime=0;
static int hits=0,tiles=0,progress=0;
constexpr int B=128;
static array<int,6> box[(N+B-1)/B];
static L startTime[(N+B-1)/B];
static int snapshot[1500020], blockAt[(N+B-1)/B+1];
static U covered[2][N];
static unsigned char usedLine[2][N];

inline void fillInput() {
    if(endp-p>=80)return;
    int a=endp-p;
    memmove(buf,p,a);
    p=buf;endp=buf+a+fread(buf+a,1,(1<<18)-a,stdin);
    *endp=0;
}
inline unsigned digit() {
    U x;memcpy(&x,p,8);
    int k=__builtin_ctzll((~x)&0x1010101010101010ULL)>>3;
    p+=k+1;
    x=(x&0x0f0f0f0f0f0f0f0fULL)<<(8*(8-k));
    x=((x*2561)>>8)&0x00ff00ff00ff00ffULL;
    x=((x*6553601)>>16)&0x0000ffff0000ffffULL;
    return (x*42949672960001ULL)>>32;
}
inline unsigned rd() {while(*p<=' ')++p;return digit();}
inline int first(U x) {return __builtin_ctzll(x);}
inline int last(U x) {return 63-__builtin_clzll(x);}
inline U lowbits(int n) {return ~U(0)>>(64-n);}
inline unsigned spread(U bits) {return ((bits&0x0101010101010101ULL)*0x0102040810204080ULL)>>56;}
inline unsigned columns(U x) { x|=x>>32; x|=x>>16; x|=x>>8;return x&255; }
inline U rows(U x) {x|=x>>4;x|=x>>2;x|=x>>1;return x&0x0101010101010101ULL;}
inline void init(int f,int n) {
    int a=(n+63)>>6,b=(a+63)>>6,c=(b+63)>>6;
    fill_n(unit[f],a,~U(0)); fill_n(lower[f],b,~U(0)); fill_n(mid[f],c,~U(0));
    if(n&63)unit[f][n>>6]=lowbits(n&63);
    if(a&63)lower[f][a>>6]=lowbits(a&63);
    if(b&63)mid[f][b>>6]=lowbits(b&63);
    upper[f]=lowbits(c);
}
template<int f>
inline void removeSeg(int index,int ln) {
    --line[f][ln];
    int i=index>>6;
    U q=unit[f][i]&=~(U(1)<<(index&63));
    if(q)return;
    int j=i>>6;
    q=lower[f][j]&=~(U(1)<<(i&63));
    if(q)return;
    int k=j>>6;
    q=mid[f][k]&=~(U(1)<<(j&63));
    if(!q)upper[f]&=~(U(1)<<k);
}
template<int f>
inline int nextSeg(int lo,int hi) {
    int i=lo>>6;
    U q=unit[f][i]&(~U(0)<<(lo&63));
    if(q)return 64*i+first(q);
    if(i==(hi>>6))return hi+1;
    int j=i>>6;
    q=lower[f][j]&(~U(1)<<(i&63));
    if(!q) {
        int k=j>>6;
        q=mid[f][k]&(~U(1)<<(j&63));
        if(!q) {
            q=upper[f]&(~U(1)<<k);
            if(!q)return hi+1;
            k=first(q);q=mid[f][k];
        }
        j=64*k+first(q);q=lower[f][j];
    }
    i=64*j+first(q);
    return 64*i+first(unit[f][i]);
}
template<int f>
inline void paint(int ln,int low,int high,int dir,L offset) {
    if(!line[f][ln])return;
    U &cache=covered[f][ln];
    int a=cache&((1<<20)-1),b=cache>>20;
    if(low>=a && high<b)return;
    if(b && low<=b && high+1>=a) cache=(U(max(b,high+1))<<20)|min(a,low);
    else if(high-low+1>b-a) cache=(U(high+1)<<20)|low;
    const int across=f==0?tw:th, base=across*ln;
    const int begin=base+(low>>3),end=base+(high>>3);
    int lane=ln&7, shift=lane*(f==0?8:1);
    U full=masks[f][0][7]<<shift;
    for(int q=begin==end?begin:nextSeg<f>(begin,end);q<=end;) {
        int s=q-base;
        int tile=f==0?(ln>>3)*tw+s:s*tw+(ln>>3);
        U old=seen[tile], region=masks[f][q==begin?(low&7):0][q==end?(high&7):7]<<shift;
        U take=old&region;
        if(take) {
            U left=old^take;
            seen[tile]=left;++progress;
            U good=take&ink[tile],bad=take^good;
            tiles-=!left;
            if(good) {
                int bit=dir>0?last(good):first(good);
                int at=s*8+(f==0?(bit&7):(bit>>3));
                lowtime=max(lowtime,offset+dir*at);
            }
            if(bad) {
                int bit=dir>0?first(bad):last(bad);
                int at=s*8+(f==0?(bit&7):(bit>>3));
                hightime=min(hightime,offset+dir*at-1);
                if(lowtime>hightime)return;
            }
            if(!(left&full)) removeSeg<f>(q,ln);
            if constexpr(f==0) {
                unsigned dead=columns(old)^columns(left);
                for(;dead;dead&=dead-1) {
                    int v=8*s+__builtin_ctz(dead);
                    removeSeg<1>(v*th+(ln>>3),v);
                }
            } else {
                U dead=rows(old)^rows(left);
                for(;dead;dead&=dead-1) {
                    int v=8*s+(first(dead)>>3);
                    removeSeg<0>(v*tw+(ln>>3),v);
                }
            }
        }
        if(q==end)break;
        q=nextSeg<f>(q+1,end);
    }
}
void takeSnapshot() {
    int pitch=w+1;
    static unsigned char legal[125005];
    for(int tx=0;tx<tw;++tx) {
        unsigned z=0;
        for(int p=8*tx;p<w && p<8*tx+8;++p) z|=unsigned(usedLine[1][p])<<(p&7);
        legal[tx]=z;
    }
    U counted[256];
    for(int z=0;z<256;++z) {
        int count=0;U p=0;
        for(int i=0;i<8;++i) {
            count+=(z>>i)&1;p|=U(count)<<(8*i);
        }
        counted[z]=p;
    }
    for(int y=0;y<h;++y) {
        int *a=snapshot+y*pitch+1,*b=a+pitch;
        int offset=0,id=(y>>3)*tw,shift=8*(y&7),x=0;
        unsigned full=usedLine[0][y]?255:0;
        for(;x+8<=w;x+=8) {
            unsigned mask=full|legal[x>>3];
            U d=counted[(seen[id++]>>shift)&mask];
            for(int j=0;j<8;++j) b[x+j]=a[x+j]+offset+unsigned((d>>(8*j))&255);
            offset+=d>>56;
        }
        if(x<w) {
            U d=counted[(seen[id]>>shift)&(full|legal[x>>3])];
            for(int j=0;x+j<w;++j)b[x+j]=a[x+j]+offset+unsigned((d>>(8*j))&255);
        }
    }
}
inline bool emptyBox(const array<int,6> &b) {
    auto [x,y,left,right,top,bottom]=b;
    int a=top*(w+1),c=(bottom+1)*(w+1);
    return snapshot[c+right+1]-snapshot[c+left] ==
           snapshot[a+right+1]-snapshot[a+left];
}
void sparseBoard(int sz) {
    // Stamp the exact eventual support using two sets of 1D differences.
    static int idxRow[N],idxCol[N];
    int nr=0,nc=0;
    for(int y=0;y<h;++y) if(usedLine[0][y]) {idxRow[y]=nr;nr+=w+1;}
    for(int x=0;x<w;++x) if(usedLine[1][x]) {idxCol[x]=nc;nc+=h+1;}
    vector<int> horizontal(nr), vertical(nc);
    int x=0,y=h-1;
    for(int i=0;i<sz;++i) {
        int d=moveData[i]&3,a=moveData[i]>>2;
        if(d>=2) {
            int nx=x+(d&1?a:-a),base=idxRow[y];
            ++horizontal[base+min(x,nx)];
            --horizontal[base+max(x,nx)+1];
            x=nx;
        } else {
            int ny=y+(d&1?a:-a),base=idxCol[x];
            ++vertical[base+min(y,ny)];
            --vertical[base+max(y,ny)+1];
            y=ny;
        }
    }
    for(int y=0;y<h;++y) if(usedLine[0][y]) {
        int *a=horizontal.data()+idxRow[y],cnt=0;
        int tile=(y>>3)*tw,row=8*(y&7);
        for(int x=0;x<w;++x) {
            cnt+=a[x];
            if(cnt)seen[tile+(x>>3)]|=U(1)<<(row+(x&7));
        }
    }
    for(int x=0;x<w;++x) if(usedLine[1][x]) {
        int *a=vertical.data()+idxCol[x],cnt=0;
        int tile=x>>3,col=x&7;
        for(int y=0;y<h;++y) {
            cnt+=a[y];
            if(cnt)seen[tile+(y>>3)*tw]|=U(1)<<(col+8*(y&7));
        }
    }
    tiles=0;
    auto add=[](int f,int ln,int i) {
        ++line[f][ln];unit[f][i>>6]|=U(1)<<(i&63);
    };
    for(int ty=0;ty<th;++ty)for(int tx=0;tx<tw;++tx) {
        int i=ty*tw+tx;
        U take=seen[i];
        if(ink[i]&~take) {lowtime=hightime+1;return;}
        if(!take)continue;
        ++tiles;
        unsigned r=spread(rows(take)),c=columns(take);
        for(;r;r&=r-1) {
            int y=8*ty+__builtin_ctz(r);
            add(0,y,y*tw+tx);
        }
        for(;c;c&=c-1) {
            int x=8*tx+__builtin_ctz(c);
            add(1,x,x*th+ty);
        }
    }
    for(int f=0;f<2;++f) {
        int a=((f==0?h*tw:w*th)+63)>>6;
        int b=(a+63)>>6,c=(b+63)>>6;
        for(int i=0;i<a;++i)if(unit[f][i])lower[f][i>>6]|=U(1)<<(i&63);
        for(int i=0;i<b;++i)if(lower[f][i])mid[f][i>>6]|=U(1)<<(i&63);
        for(int i=0;i<c;++i)if(mid[f][i])upper[f]|=U(1)<<i;
    }
}
int main() {
    fillInput(); h=rd();w=rd();int n=rd();
    tw=(w+7)/8;th=(h+7)/8;tiles=tw*th;
    if(w<8) {
        unsigned mask=lowbits(w);
        for(int y=0;y<h;) {
            fillInput();
            U word=0;
            int k=min(8,h-y);
            for(int j=0;j<k;++j) {
                while(*p<=' ')++p;
                U z;memcpy(&z,p,8);p+=w+1;
                word|=U(spread(z)&mask)<<(8*j);
            }
            ink[y>>3]=word;y+=k;
        }
    } else {
        for(int y=0;y<h;++y) {
            fillInput();
            while(*p<=' ')++p;
            for(int x=0;x<w;x+=8) {
                fillInput();
                U word;memcpy(&word,p,8);
                int k=min(w-x,8);p+=k;
                ink[(y>>3)*tw+(x>>3)]|=U(spread(word)&lowbits(k))<<(8*(y&7));
            }
            ++p;
        }
    }
    const int dx[]={0,0,-1,1}, dy[]={-1,1,0,0};
    int decode[16]{},width[16]{};
    decode['u'&15]=0;decode['d'&15]=1;decode['l'&15]=2;decode['r'&15]=3;
    width['u'&15]=3;width['d'&15]=5;width['l'&15]=5;width['r'&15]=6;
    L t=1;int x=0,y=h-1,sz=0;
    auto readMove=[&](bool track) {
        fillInput();if(*p=='\n')++p;
        unsigned c=*p&15;p+=width[c];
        int a=digit(),d=decode[c];
        x+=a*dx[d];y+=a*dy[d];t+=a;
        if(track) {
            unsigned axis=d<2;
            usedLine[axis][axis?x:y]=1;
        }
        return (a<<2)|d;
    };
    if(w==1 || h==1) {
        for(int i=0;i<n;++i) moveData[i]=readMove(false);
    } else {
        for(int i=0;i<n;i+=B) {
            int k=i/B;
            startTime[k]=t;int sx=x,sy=y,lo=x,hi=x,top=y,bottom=y,first=sz;
            blockAt[k]=first;
            for(int j=i,end=min(i+B,n);j<end;++j) {
                int v=readMove(true);
                moveData[sz++]=v;
                lo=min(lo,x);hi=max(hi,x);top=min(top,y);bottom=max(bottom,y);
            }
            box[k]={sx,sy,lo,hi,top,bottom};blockAt[k+1]=sz;
        }
    }
    bool good=true;
    hightime=t;
    if(w==1 || h==1) {
        int wanted=0;
        for(int i=0;i<tw*th;++i)wanted+=__builtin_popcountll(ink[i]);
        int axis=h==1?0:1, at=axis==0?x:y,lo=at,hi=at;
        auto mark=[&](int p,L time) {
            int tile=p>>3,bit=(p&7)*(axis==0?1:8);
            if(ink[tile]>>bit&1) {++hits;lowtime=max(lowtime,time);}
            else hightime=min(hightime,time-1);
        };
        mark(at,t);
        for(int i=n;i-- && lowtime<=hightime && hi-lo+1<w*h;) {
            int d=moveData[i]&3,a=moveData[i]>>2;
            int old=at-(d&1?a:-a);
            for(int j=old;j<lo;++j) mark(j,t-(at-j));
            for(int j=hi+1;j<=old;++j) mark(j,t-(j-at));
            lo=min(lo,old);hi=max(hi,old);at=old;t-=a;
        }
        good=hits==wanted;
    } else {
        int a=0,b=0;
        if(n>=50000 && t>L(n)+250000) {
            for(int y=0;y<h;++y)a+=usedLine[0][y];
            for(int x=0;x<w;++x)b+=usedLine[1][x];
        }
        bool sparse=a+b>0 && a*w+b*h<=w*h/2;
        if(sparse) sparseBoard(sz);
        else for(int ty=0;ty<th;++ty) {
            U mv=lowbits(8*min(8,h-8*ty));
            for(int tx=0;tx<tw;++tx)
                seen[ty*tw+tx]=mv&(lowbits(min(8,w-8*tx))*0x0101010101010101ULL);
        }
        if(t<=L(n)+250000) {
            auto visit=[&]() {
                int k=(y>>3)*tw+(x>>3);
                U bit=U(1)<<((y&7)*8+(x&7));
                if(!(seen[k]&bit))return;
                seen[k]^=bit;
                tiles-=!seen[k];
                if(ink[k]&bit)lowtime=max(lowtime,t);
                else hightime=min(hightime,t-1);
            };
            visit();
            for(int i=sz;i-- && tiles && lowtime<=hightime;) {
                int d=moveData[i]&3,a=moveData[i]>>2;
                for(int j=0;j<a && tiles && lowtime<=hightime;++j) {
                    x-=dx[d];y-=dy[d];--t;visit();
                }
            }
        } else {
            if(!sparse) {
                init(0,h*tw);init(1,w*th);
                fill_n(line[0],h,tw);fill_n(line[1],w,th);
            }
            for(int a=0;a<8;++a)for(int b=a;b<8;++b) {
                masks[0][a][b]=lowbits(b-a+1)<<a;
                for(int j=a;j<=b;++j)masks[1][a][b]|=U(1)<<(8*j);
            }
            if(lowtime<=hightime)paint<0>(y,x,x,1,t-x);
            int axis=-1,lo=0,hi=0;
            int version=-1, snapshots=0,idle=0;
            for(int k=(n+B-1)/B;k-- && tiles && lowtime<=hightime;) {
                if(version>=0 && emptyBox(box[k])) {
                    x=box[k][0];y=box[k][1];t=startTime[k];axis=-1;
                    continue;
                }
                int state=progress;
                for(int i=blockAt[k+1];i-->blockAt[k] && tiles && lowtime<=hightime;) {
                        int d=moveData[i]&3,a=moveData[i]>>2,sign=d&1?1:-1,f=d>=2?0:1;
                        int ln=f==0?y:x, pos=f==0?x:y;
                        if(axis!=f) {lo=hi=pos;axis=f;}
                        int old=pos-sign*a;
                        L offset=t-sign*pos;
                        if(old<lo) {
                            if(f==0)paint<0>(ln,old,lo-1,sign,offset);
                            else paint<1>(ln,old,lo-1,sign,offset);
                            lo=old;
                        } else if(old>hi) {
                            if(f==0)paint<0>(ln,hi+1,old,sign,offset);
                            else paint<1>(ln,hi+1,old,sign,offset);
                            hi=old;
                        }
                        if(f==0)x=old;else y=old;
                        t-=a;
                    }
                idle=state==progress?idle+1:0;
                if(!sparse && idle==4 && progress!=version && k>64 && progress>=128 && snapshots<3) {
                    takeSnapshot();
                    version=progress;++snapshots;
                }
            }
        }
        if(tiles && lowtime<=hightime)
            for(int i=0;i<tw*th;++i) if(seen[i]&ink[i]) {good=false;break;}
    }
    if(lowtime>hightime || !good) puts("-1 -1");
    else printf("%lld %lld\n",(long long)lowtime,(long long)hightime);
}
