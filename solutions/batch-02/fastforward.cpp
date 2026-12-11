#include <cstdio>
#include <cstdint>
#include <cstring>
#include <algorithm>
using namespace std;
constexpr int N=1000000, BUF=1<<18;
unsigned short dur[2*N];
int nxt[2*N], parent[2*N], depth[2*N];
char in[BUF+16],out[BUF+32];
const char *ptr=in,*blimit=in;
int op;
void refill() {
    int keep=blimit-ptr;
    memmove(in,ptr,keep);
    ptr=in;
    blimit=in+keep+fread(in+keep,1,BUF-keep,stdin);
    memset(const_cast<char*>(blimit),0,16);
}
inline int num() {
    if(blimit-ptr<16) refill();
    while(*ptr<=32) {
        if(ptr==blimit) {
            refill();
            if(ptr==blimit)return 0;
        } else ++ptr;
    }
    if(blimit-ptr<10) refill();
    int x=*ptr++-'0';
    while(*ptr>32) x=10*x+*ptr++-'0';
    return x;
}
void flush(){fwrite(out,1,op,stdout);op=0;}
uint32_t txt[1000],bare[1000];
int width[1000];
void setup() {
    for(int i=0;i<1000;++i) {
        uint32_t v=uint32_t('0'+i/100)|uint32_t('0'+i/10%10)<<8|uint32_t('0'+i%10)<<16;
        int skip=(i<100)+(i<10);
        txt[i]=v|uint32_t('\n')<<24;
        bare[i]=txt[i]>>(8*skip);
        width[i]=4-skip;
    }
}
inline void put(int v) {
    if(v>=1000) {
        int h=v/1000,l=v-h*1000;
        memcpy(out+op,bare+h,4);
        op+=width[h]-1;
        memcpy(out+op,txt+l,4);
        op+=4;
    } else {
        memcpy(out+op,bare+v,4);
        op+=width[v];
    }
    if(op>=BUF) flush();
}
void constant(int n,int v) {
    put(v);
    int line=op;
    for(int i=1;i<BUF/line;++i) {
        memcpy(out+op,out,line);
        op+=line;
    }
    const int chunk=op/line;
    while(n>=chunk) {fwrite(out,1,op,stdout); n-=chunk;}
    if(n) fwrite(out,1,n*line,stdout);
}
int main() {
    setup();
    int n=num(),c=num();
    if(!n) return 0;
    int total=0,mn=1001;
    for(int i=0;i<n;++i) {
        int x=num();dur[i]=dur[i+n]=x;total+=x;mn=min(mn,x);
    }
    if(c>=total){constant(n,0);return 0;}
    if(c<=mn){constant(n,n-1);return 0;}
    int j=0,s=0, step=-1;
    bool same=true;
    for(int i=0;i<n;++i) {
        while(s<c) s+=dur[j++];
        nxt[i]=j;
        if(!i) step=j;
        same &= j-i==step;
        s-=dur[i];
    }
    if(same){constant(n,(n-1)/step);return 0;}
    for(int i=n-1;i>=0;--i) {
        int j=nxt[i]+n;
        nxt[i+n]=j;
        depth[i+n]=j<2*n?depth[j]+1:0;
    }
    int first=n;
    for(int i=n-1;i>=0;--i) {
        int j=nxt[i];
        depth[i]=depth[j]+1;
        if(j>=n) {parent[i]=i;first=i;}
        else parent[i]=parent[j];
    }
    int k=first;
    for(int i=0,t=n;i<n;++i,++t) {
        int v=i,p;
        while((p=parent[v])!=v) v=parent[v]=parent[p];
        put(depth[i]-depth[v]);
        parent[t]=t;
        while(k<t && nxt[k]==t) parent[k++]=t;
    }
    flush();
}
