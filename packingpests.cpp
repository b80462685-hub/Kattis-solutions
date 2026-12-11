#include <bits/stdc++.h>
using namespace std;
using U=uint32_t;
using W=uint64_t;
using I=int64_t;
constexpr int N=200005;
char buf[1<<23],out[N];
const char*rd;
vector<char> big;
int col[N],val[N],latest[N],sprev[N],frontQ[N],qnext[N];
int previous[N],choice[N],pick[N],head,tail;
I gap[N],dp[N],headValue,tailValue;
inline int readNumber(){
    while(*rd>0&&*rd<=32)++rd;
    W z;memcpy(&z,rd,8);
#if __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
    z=__builtin_bswap64(z);
#endif
    W off=(~z)&0x1010101010101010ull;
    int k=off?__builtin_ctzll(off)>>3:8;
    if(!k)return 0;
    rd+=k;
    z=(z<<(8*(8-k)))&0x0f0f0f0f0f0f0f0full;
    z=(z*10+(z>>8))&0x00ff00ff00ff00ffull;
    z=(z*100+(z>>16))&0x0000ffff0000ffffull;
    U x=U(z*10000+(z>>32));
    if(!off)while(*rd>='0'&&*rd<='9')x=10*x+*rd++-'0';
    if(*rd)++rd;
    return x;
}
static_assert(N<64*64*64);
W leaf[(N+63)/64],mid[(N+4095)/4096],upper;
inline void setAlive(int x){
    int w=x>>6;
    if(!leaf[w]){
        int g=w>>6;
        if(!mid[g])upper|=1ull<<g;
        mid[g]|=1ull<<(w&63);
    }
    leaf[w]|=1ull<<(x&63);
}
inline void eraseAlive(int x){
    int w=x>>6;leaf[w]&=~(1ull<<(x&63));
    if(!leaf[w]){
        int g=w>>6;mid[g]&=~(1ull<<(w&63));
        if(!mid[g])upper&=~(1ull<<g);
    }
}
inline int successor(int x){
    int w=x>>6;W z=leaf[w]&(~0ull<<(x&63));
    if(z)return w*64+__builtin_ctzll(z);
    int g=w>>6;
    z=mid[g]&((~1ull)<<(w&63));
    if(!z){g=__builtin_ctzll(upper&(~0ull<<(g+1)));z=mid[g];}
    w=g*64+__builtin_ctzll(z);
    return w*64+__builtin_ctzll(leaf[w]);
}
// Scores on surviving cuts strictly decrease. A suffix increase changes
// only its first gap; remove any predecessor it overtakes.
inline void suffixAdd(int l,int add){
    if(!add||l>tail)return;
    tailValue+=add;
    if(l<=head){headValue+=add;return;}
    int x=successor(l);
    gap[x]-=add;
    for(int p;gap[x]<=0;){
        p=previous[x];
        previous[x]=previous[p];eraseAlive(p);
        if(p==head){
            head=x;headValue-=gap[x];
            break;
        }
        gap[x]+=gap[p];
    }
}
inline void append(int x,I score){
    while(tail&&tailValue<=score){
        int y=previous[tail];eraseAlive(tail);
        if(y)tailValue+=gap[tail];
        tail=y;
    }
    if(tail){previous[x]=tail;gap[x]=tailValue-score;}
    else{head=x;headValue=score;}
    tail=x;tailValue=score;setAlive(x);
}
int main(){
    size_t cnt=fread(buf,1,sizeof buf-8,stdin);rd=buf;
    if(cnt==sizeof buf-8){
        big.assign(buf,buf+cnt);char b[1<<16];
        while(size_t z=fread(b,1,sizeof b,stdin))big.insert(big.end(),b,b+z);
        big.resize(big.size()+8);rd=big.data();
    }
    int n=readNumber(),m=readNumber(),missing=m;
    if(!n)return 0;
    int s=1,b=1;I sum=0;
    if(m==1){
        memset(out,'O',n);out[n]='\n';fwrite(out,1,n+1,stdout);return 0;
    }
    for(int i=1;i<=n;++i){
        int c=col[i]=readNumber(),v=val[i]=readNumber();
        int j=latest[c],old=0;
        missing-=j==0;latest[c]=i;
        // All surviving or newly arriving cuts are >= head; older entries can go.
        int h=max(head,1);
        while(j>=h&&val[j]<=v){
            suffixAdd(j+1,val[j]-old);
            old=val[j];j=sprev[j];
        }
        if(j<h)j=0;
        suffixAdd(j+1,v-old);
        sprev[i]=j;
        // Same monotone stack, viewed forward, gives the window maxima at s.
        if(j)qnext[j]=i;
        if(j<s){sum+=v-val[frontQ[c]];frontQ[c]=i;}

        if(missing)continue;
        while(latest[col[b]]!=b)++b;
        for(;s<=b;++s){
            if(s==1||dp[s-1]!=dp[s-2])append(s,dp[s-1]+sum);
            int k=col[s];
            if(frontQ[k]==s){
                int f=frontQ[k]=qnext[s];
                sum+=val[f]-val[s];
            }
        }
        dp[i]=headValue;pick[i]=head;
    }
    memset(out+1,'X',n);out[n+1]='\n';
    for(int i=n;pick[i];){
        int l=pick[i];
        for(int p=l;p<=i;++p){
            int &j=choice[col[p]];
            if(j<l||j>i||val[j]<val[p]){
                if(j>=l&&j<=i)out[j]='X';
                out[p]='O';j=p;
            }
        }
        i=l-1;
    }
    fwrite(out+1,1,n+1,stdout);
}
