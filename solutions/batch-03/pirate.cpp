#include <bits/stdc++.h>
using namespace std;
using L=int64_t;
using U=uint64_t;
constexpr int N=502, B=8;
int ad,bd,m,n,S,areaCap;
L ans;
int work;
U row[B*N],col[B*N];
uint32_t val1[N*N],val2[N*N],idx1[N*N],idx2[N*N];
int cnt[3][1024],depths[N][N];
int r0(){int c=getchar_unlocked();while(c<=32&&c>=0)c=getchar_unlocked();
    unsigned x=0;while(c>=48&&c<=57){x=10*x+(c-48);c=getchar_unlocked();}return x;}
L val(int d,int s){return !s||!d?0:((L)d*S-1)/(S-s)*s;}
pair<int,int> run(const U*p,int x){
    int w=x>>6,k=x&63;
    U u=~p[w]&(-1ull<<k); // remainder above x, inclusive at x (which is active)
    U l=~p[w]&((1ull<<k)-1);
    int i=w,j=w;
    while(!l && i)l=~p[--i];
    while(!u)u=~p[++j];
    return {l?i*64+64-__builtin_clzll(l):0,j*64+__builtin_ctzll(u)-1};
}
inline int area(int h,int w){return max(min(h,ad)*min(w,bd),min(h,bd)*min(w,ad));}
int HT[N],LT[N],RT[N],HB[N],LB[N],RB[N];
int bestAt(const U* bit,int y,int x,int l,int r,int t,int d,int remain){
    int hlim=max(ad,bd);
    t=max(t,y-hlim+1);d=min(d,y+hlim-1);
    int u=r,v=l;
    int bot=0,tops=0;
    int tallest=d-t+1;
    for(int i=y;i<=d;++i){
        ++work;
        auto [a,b]=i==y?pair(l,r):run(bit+i*B,x);
        a=max(a,v);b=min(b,u);
        if(area(tallest,b-a+1)<remain)break;
        if(a!=v||b!=u||!bot){++bot;LB[bot]=a;RB[bot]=b;v=a;u=b;}
        HB[bot]=i-y;
    }
    if(!bot)return 0;
    tallest=HB[bot]+y-t+1;
    u=r;v=l;
    for(int i=y;i>=t;--i){
        ++work;
        auto [a,b]=i==y?pair(l,r):run(bit+i*B,x);
        a=max(a,v);b=min(b,u);
        if(area(tallest,b-a+1)<remain)break;
        if(a!=v||b!=u||!tops){++tops;LT[tops]=a;RT[tops]=b;v=a;u=b;}
        HT[tops]=y-i;
    }
    int best=remain-1;
    for(int i=tops;i>0;--i){
        int h=HT[i]+1,a=LT[i],b=RT[i];
        if(area(h+HB[bot],b-a+1)<=best)continue;
        for(int j=bot;j>0;--j){
            ++work;
            int k=h+HB[j];
            if(area(k,b-a+1)<=best)break;
            int w=min(b,RB[j])-max(a,LB[j])+1;
            best=max(best,area(k,w));
        }
    }
    return best>=remain?best:0;
}
int seedArea(int threshold){
    int ht[N]={},sp[N],sh[N],best=0;
    int rr=0,cc=0,h0=0,w0=0;
    int mh=max(ad,bd);
    for(int y=0;y<m;++y){
        for(int x=0;x<n;++x)ht[x]=(depths[y][x]>=threshold)*(ht[x]+1);
        int k=0;
        for(int x=0;x<=n;++x){
            int h=min(ht[x],mh),from=x;
            while(k && sh[k-1]>h){
                --k;from=sp[k];
                int h1=min(ad,sh[k]),w1=min(bd,x-from),h2=min(bd,sh[k]),w2=min(ad,x-from);
                if(h1*w1>best)best=h1*w1,rr=y,cc=from,h0=h1,w0=w1;
                if(h2*w2>best)best=h2*w2,rr=y,cc=from,h0=h2,w0=w2;
            }
            if(h && (!k || sh[k-1]!=h))sh[k]=h,sp[k++]=from;
        }
    }
    if(h0){
        int depth=1000000000;
        for(int y=rr-h0+1;y<=rr;++y)for(int x=cc;x<cc+w0;++x)depth=min(depth,depths[y][x]);
        ans=max(ans,val(depth,best));
    }
    return best;
}
// Rank the maximum possible minimum depth of one fixed shape:
// block prefix and suffix minima cut every sliding window into two parts.
alignas(64) int pre[N][N],suf[N][N];
int fixedDepth(int h,int w,int lower){
    for(int y=0;y<m;y+=h){
        int z=min(y+h,m);
        copy(depths[y],depths[y]+n,pre[y]);
        copy(depths[z-1],depths[z-1]+n,suf[z-1]);
        for(int i=y+1;i<z;++i)for(int j=0;j<n;++j)pre[i][j]=min(pre[i-1][j],depths[i][j]);
        for(int i=z-1;i>y;--i)for(int j=0;j<n;++j)suf[i-1][j]=min(suf[i][j],depths[i-1][j]);
    }
    for(int y=0;y+h<=m;++y){
        int a[N],p[N],q[N],top=0;
        for(int x=0;x<n;++x)a[x]=min(pre[y+h-1][x],suf[y][x]);
        for(int x=0;x<n;++x)top=max(top,a[x]);
        if(top<=lower)continue;
        for(int x=0;x<n;x+=w){
            int z=min(x+w,n);
            int k=INT_MAX;
            for(int i=x;i<z;++i)p[i]=k=min(k,a[i]);
            k=INT_MAX;
            for(int i=z;i-->x;)q[i]=k=min(k,a[i]);
        }
        for(int i=0;i+w<=n;++i)lower=max(lower,min(p[i+w-1],q[i]));
    }
    return lower;
}
int needed(int area){
    if(!area || ans>=val(1000000000,area))return 1000000001;
    return (ans/area+1)*(S-area)/S+1;
}
// Deterministic O(m n min(m,n)) fallback if the activation sweep
// does too much work. All previously evaluated depths may be capped.
void finish(int high){
    if(m>n){
        for(int y=0;y<m;++y)for(int x=0;x<y;++x)swap(depths[y][x],depths[x][y]);
        swap(m,n);
    }
    int lim[N]={};
    for(int h=1;h<=m;++h){
        int cap=max(h<=ad?min(bd,n):0,h<=bd?min(ad,n):0);
        lim[h]=needed(h*cap);
    }
    for(int y=0;y<m;++y){
        int ds[N],hs[N],xs[N];
        fill(ds,ds+n,high);ds[n]=0;
        for(int z=y;z<m && z-y<max(ad,bd);++z){
            int h=z-y+1,cap=max(h<=ad?bd:0,h<=bd?ad:0);
            int k=0,threshold=lim[h];
            for(int x=0;x<n;++x)ds[x]=min(ds[x],depths[z][x]);
            if(threshold>high)continue;
            for(int x=0;x<=n;++x){
                int d=ds[x]>=threshold?ds[x]:0,l=x;
                while(k && hs[k-1]>d){
                    --k;l=xs[k];
                    ans=max(ans,val(hs[k],h*min(cap,x-l)));
                }
                if(d && (!k||hs[k-1]!=d))hs[k]=d,xs[k++]=l;
            }
        }
    }
}
int main(){
    ad=r0();bd=r0();m=r0();n=r0();
    S=m*n;areaCap=area(m,n);
    int mx=0,mn=1000000000;
    for(int y=0,i=0;y<m;++y)for(int x=0;x<n;++x,++i){
        int d=r0();val1[i]=depths[y][x]=d;idx1[i]=i;
        ++cnt[0][d&1023];++cnt[1][d>>10&1023];++cnt[2][d>>20];
        mx=max(mx,d);mn=min(mn,d);
    }
    ans=val(mn,areaCap);
    if(ans==val(mx,areaCap)){printf("%lld\n",(long long)ans);return 0;}
    uint32_t *v=val1,*iv=idx1,*w=val2,*iw=idx2;
    for(int p=0;p<3;++p){
        int s=0;for(int &x:cnt[p]){int e=s+x;x=s;s=e;}
        int h=p*10;for(int i=0;i<S;++i){
            unsigned y=v[i];int j=cnt[p][((y>>h)&1023)]++;
            w[j]=y;iw[j]=iv[i];
        }
        swap(v,w);swap(iv,iw);
    }
    int boundD[6]={},boundA[6]={},q=0;
    for(int i=S-1;i>0 && q<4;--i){
        if(S-i<128)continue;
        if(v[i]>1000u && (v[i]>4ull*v[i-1] ||
                 (5ull*v[i]>=4ull*mx && v[i]-v[i-1]>(unsigned)mx/30))){
            boundD[q]=v[i];boundA[q++]=seedArea(v[i]);
        }
    }
    // Distinct near-tied data can have a tightly packed upper cluster
    // followed by a much smaller collection of intermediate outliers.
    const int K=max(128,S/16);
    if(S>K){
        unsigned span=mx-v[S-K];
        if(span*64ull<(unsigned)mx){
            unsigned delta=max((unsigned)mx/200000,32*(span/K+1));
            unsigned floor=mx-min((unsigned)mx,max((unsigned)mx/500,30*span));
            for(int i=S-K;i>0 && v[i]>=floor;--i)if(v[i]-v[i-1]>delta){
                int j=0;
                while(j<q && boundD[j]>int(v[i]))++j;
                if(j==q || boundD[j]!=int(v[i])){
                    for(int e=q;e>j;--e)boundD[e]=boundD[e-1],boundA[e]=boundA[e-1];
                    ++q;boundD[j]=v[i];boundA[j]=seedArea(v[i]);
                }
                break;
            }
        }
    }
    if(!q){
        // A short sequence of isolated depths can bridge a large drop.
        const int W=max(2,S/1200);
        int point=-1;
        double gap=2.5;
        for(int i=max(W,1);i<S-127;++i){
            if(v[i]<=1000)continue;
            double ratio=double(v[i])/max(v[i-W],1u);
            if(ratio>gap){gap=ratio;point=i;}
        }
        if(point>=0){boundD[q]=v[point];boundA[q++]=seedArea(v[point]);}
    }
    boundA[q]=areaCap;
    bool sealed[6]={};
    int shapeBudget=12;
    for(int j=0;j<q;++j){
        int h0=j==0?mx:boundD[j-1]-1,target=boundA[j];
        if(!target||val(h0,target)<=ans||val(h0,target-1)>ans)continue;
        if(h0-boundD[j]>h0/2000 || v[S/100]<unsigned(boundD[j]))continue;
        int shape[N],ct=0;
        for(int h=max(1,(target+n-1)/n);h<=m;++h)if(target%h==0){
            int w=target/h;
            if((h<=ad&&w<=bd)||(h<=bd&&w<=ad))shape[ct++]=h;
        }
        if(ct>shapeBudget)continue;
        shapeBudget-=ct;
        int best=needed(target)-1;
        for(int k=0;k<ct && best<h0;++k)best=fixedDepth(shape[k],target/shape[k],best);
        ans=max(ans,val(best,target));
        sealed[j]=true;
    }
    int minArea=1,cur=0,lo=needed(boundA[0]),absolute=needed(areaCap);
    int visit=0;
    for(int i=S;i--;){
        int d=v[i];
        if(d<absolute)break;
#ifdef FORCE_FALLBACK
        finish(d);break;
#else
        if(work>7000000){finish(d);break;}
#endif
        while(d<boundD[cur])lo=needed(boundA[++cur]);
        int k=iv[i],y=k/n,x=k-y*n;
        U* rp=row+y*B,*cp=col+x*B;
        rp[x>>6]|=1ull<<(x&63);cp[y>>6]|=1ull<<(y&63);
        if(d<lo||sealed[cur])continue;
        L ds=L(d)*S,den=ans+ds;
        if((__int128)ans*S>=(__int128)den*minArea)
            minArea=int((__int128)ans*S/den)+1;
        auto [a,b]=run(rp,x); auto [t,h]=run(cp,y);
        if(area(h-t+1,b-a+1)<minArea)continue;
        ++visit;
        int s= h-t < b-a ? bestAt(row,y,x,a,b,t,h,minArea):bestAt(col,x,y,t,h,a,b,minArea);
        if(s){
            L vv=val(d,s);
            if(vv>ans){
                ans=vv;absolute=needed(areaCap);lo=needed(boundA[cur]);
            }
        }
    }
    printf("%lld\n",(long long)ans);
#ifdef COUNTS
    fprintf(stderr,"%d %d\n",visit,work);
#endif
}
