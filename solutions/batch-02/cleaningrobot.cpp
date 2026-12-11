#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
using U=uint64_t;
constexpr int MAX=5000000;
char buf[1<<16];int pos,sz;
char gc(){
    if(pos==sz){sz=fread(buf,1,sizeof buf,stdin);pos=0;if(!sz)return 0;}
    return buf[pos++];
}
int rd(){char c;do c=gc();while(c<'0');int x=0;do{x=x*10+c-'0';c=gc();}while(c>='0');return x;}
int n,m,w,sr=-1,sc,nd,k,found;
uint16_t dp[MAX+8];
vector<int> vert;
vector<U> room,av,cover,suf,pre;
vector<array<int,3>> qu;

U low(int k){return k==64 ? ~U(0) : (U(1)<<k)-1;}
void change(U *s,int a,int b,bool put){
    int i=a>>6,j=b>>6;
    U l=~U(0)<<(a&63),r=low((b&63)+1);
    if(i==j){if(put)s[i]|=l&r;else s[i]&=~(l&r);return;}
    if(put){s[i]|=l;s[j]|=r;fill(s+i+1,s+j,~U(0));}
    else {s[i]&=~l;s[j]&=~r;fill(s+i+1,s+j,U(0));}
}
int next(U *s,int a,int b){
    int i=a>>6,j=b>>6;
    U z=s[i]&(~U(0)<<(a&63));
    while(!z&&i<j)z=s[++i];
    if(!z)return b+1;
    return min(b+1,64*i+__builtin_ctzll(z));
}
void take(int r,int c){
    U *s=&av[r*w];
    int i=c>>6,j=i,c0=c&63;
    U v=~s[i]&low(c0);
    while(!v && i>0)v=~s[--i];
    int a=v ? 64*i+64-__builtin_clzll(v) : 0;
    v=~s[j]&(~U(0)<<c0);
    while(!v && j+1<w)v=~s[++j];
    int b=v ? 64*j+__builtin_ctzll(v)-1 : m-1;
    change(s,a,b,false);
    if(k>1)change(&cover[r*w],a,b+k-1,true);
    found+=b-a+1;
    qu.push_back({r,a,b});
}
__attribute__((target("avx2"))) void avail_vec(int n,int m,int w,int k){
    const auto lim=_mm256_set1_epi16(k-1);
    for(int r=0;r<n;++r){
        int c=0;
        auto p=dp+(size_t)r*m;
        auto z=&av[r*w];
        for(;c+64<=m;c+=64){
            U bits=0;
            for(int j=0;j<2;++j){
                auto a=_mm256_cmpgt_epi16(_mm256_loadu_si256((__m256i*)(p+c+j*32)),lim);
                auto b=_mm256_cmpgt_epi16(_mm256_loadu_si256((__m256i*)(p+c+j*32+16)),lim);
                auto z=_mm256_permute4x64_epi64(_mm256_packs_epi16(a,b),0xd8);
                bits|=U((uint32_t)_mm256_movemask_epi8(z))<<(32*j);
            }
            z[c>>6]=bits;
        }
        if(c<m){
            U bits=0;for(int j=c;j<m;++j)bits|=U(p[j]>=k)<<(j-c);
            z[c>>6]=bits;
        }
    }
}
void avail_scalar(int n,int m,int w,int k){
    for(int r=0;r<n;++r){
        const auto p=dp+(size_t)r*m;
        auto z=&av[r*w];
        for(int c=0;c<m;c+=64){
            int end=min(c+64,m);U bits=0;
            for(int j=c;j<end;++j)bits|=U(p[j]>=k)<<(j-c);
            z[c>>6]=bits;
        }
    }
}
bool feasible(int x){
    k=x;
    if(dp[sr*m+sc]<k)return false;
    int rows=n-k+1;
    auto build=__builtin_cpu_supports("avx2") ? avail_vec : avail_scalar;
    build(rows,m,w,k);
    if(k>1)fill(cover.begin(),cover.end(),0);
    qu.clear();found=0;take(sr,sc);
    for(size_t p=0;p<qu.size();++p){
        auto [r,a,b]=qu[p];
        for(int y=r-1;y<=r+1;y+=2)if(0<=y && y<rows){
            U *s=&av[y*w];
            for(int t=next(s,a,b);t<=b;t=next(s,t+1,b)){
                take(y,t);
                t=qu.back()[2];
                if(t>=b)break;
            }
        }
    }
    if(k==1)return found==nd;
    // Horizontal dilations are in cover. A vertical window of height k
    // uses at most two consecutive k-row blocks.
    fill(pre.begin(),pre.end(),0);
    fill_n(suf.begin(),k*w,U(0));
    for(int b0=0;b0<n;b0+=k){
        int end=min(n,b0+k),len=end-b0;
        for(int r=b0;r<end;++r){
            auto rq=&room[r*w],cq=&cover[r*w];
            auto sq=(r-b0+1<k)? &suf[(r-b0+1)*w] : pre.data()+w;
            for(int j=0;j<w;++j){
                U acc=pre[j]|cq[j];
                if(rq[j]&~(acc|sq[j]))return false;
                pre[j]=acc;
            }
        }
        if(end==n)break;
        copy_n(&cover[(end-1)*w],w,&suf[(len-1)*w]);
        for(int r=len-1;r>1;--r){
            auto row=&cover[(b0+r-1)*w];auto x=&suf[r*w],y=&suf[(r-1)*w];
            for(int j=0;j<w;++j)y[j]=x[j]|row[j];
        }
        fill_n(pre.begin(),w,0);
    }
    return true;
}
int main(){
    n=rd();m=rd();int ob=rd();
    if(!ob){printf("%d\n",min(n,m));return 0;}
    bool tr=n>m;if(tr)swap(n,m);
    w=(m+63)/64;nd=n*m-ob;
    room.assign(n*w,~U(0));
    if(m%64)for(int r=0;r<n;r++)room[(r+1)*w-1]=low(m%64);
    fill_n(dp,n*m,1);
    for(int z=0;z<ob;++z){
        int x=rd()-1,y=rd()-1;if(tr)swap(x,y);
        dp[x*m+y]=0;room[x*w+(y>>6)]&=~(U(1)<<(y&63));
    }
    int hi=n;vert.assign(m,0);
    for(int r=n;r--;){
        int run=0,diag=0;
        for(int c=m;c--;){
            int at=r*m+c,down=(r+1<n?dp[at+m]:0);
            if(dp[at]){
                int right=(c+1<m?dp[at+1]:0);
                if(c+1==m)diag=0;
                dp[at]=1+min(diag,min(down,right));sc=c;sr=r;
                ++run;++vert[c];
            }else{
                if(run)hi=min(hi,run);
                if(vert[c])hi=min(hi,vert[c]);
                run=vert[c]=0;
            }
            diag=down;
        }
        if(run)hi=min(hi,run);
    }
    for(int a:vert)if(a)hi=min(hi,a);
    hi=min(hi,(int)dp[sr*m+sc]);
    av.resize(n*w);cover.resize(n*w);suf.resize(hi*w);pre.resize(2*w);
    if(feasible(hi)){printf("%d\n",hi);return 0;}
    if(hi==1 || !feasible(1)){puts("-1");return 0;}
    int l=1,r=hi;
    while(l+1<r){
        int mid=(l+r)/2;
        if(feasible(mid))l=mid;else r=mid;
    }
    printf("%d\n",l);
}
