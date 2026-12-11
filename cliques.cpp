#include <bits/stdc++.h>
#if __has_include(<sys/mman.h>) && !defined(STREAM_ONLY)
#include <sys/mman.h>
#include <unistd.h>
#define CAN_MAP
#endif
using namespace std;
using W=uint64_t;using U=uint32_t;
constexpr int T=1<<18;
char in[1<<23],out[1<<22];vector<char> big;const char *rd=in,*safe=in+sizeof(in)-16,*endp=in+sizeof(in);char *wp=out;
int n,got[10],level[1024][11],parentC[1024][10];bool seen[1024];W bridge[10][10];
alignas(64) W key[T+12];alignas(64) unsigned short maskv[T+12];
inline void ws(){while(*rd>0&&*rd<=32)++rd;}
inline int readi(){ws();int v=0;while(*rd>='0'&&*rd<='9')v=10*v+*rd++-'0';return v;}
inline W readname(){

#if !defined(PLAIN_NAMES) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
 if(rd<=safe){W u;memcpy(&u,rd,8);constexpr W a=0x4040404040ull<<8;
 if((u&(a|0x40ull|(0x40ull<<48)))==a){rd+=6;return ((u>>8)&0xffffffffffull)|(32ull<<40);}}
#endif
 ws();W v=0;
 if(rd>safe){int k=0;while(rd<endp&&*rd>32)v|=W((unsigned char)*rd++)<<(8*k++);return v|(W(32)<<(8*k));}
#if defined(PLAIN_NAMES) || __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
 const unsigned char *p=(const unsigned char*)rd;W x=p[0];int k=1;
 if(p[1]>32){x|=W(p[1])<<8;++k;if(p[2]>32){x|=W(p[2])<<16;++k;
  if(p[3]>32){x|=W(p[3])<<24;++k;if(p[4]>32){x|=W(p[4])<<32;++k;}}}}
 rd+=k;return x|(W(32)<<(8*k));
#else
 memcpy(&v,rd,8);int k=__builtin_ctzll(~v&0x4040404040404040ull)>>3;rd+=k;
 return (v&((1ull<<(8*k))-1))|(W(32)<<(8*k));
#endif
}
inline void emit(W v){int k=(64-__builtin_clzll(v)+7)>>3;
#if __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
 for(int i=0;i<k;++i)*wp++=v>>(8*i);
#else
 memcpy(wp,&v,8);wp+=k;
#endif
}
inline int lsb(int a){return __builtin_ctz(unsigned(a));}
inline void join(int c,unsigned short &m,W v){
 int rem=m&~got[c];m|=1<<c;
 while(rem){int j=lsb(rem);rem&=rem-1;got[c]|=1<<j;got[j]|=1<<c;bridge[c][j]=bridge[j][c]=v;}
}
inline void layers(int m){
 int visited=m,front=m,t=0;level[m][t++]=m;
 while(front){int next=0,p=front;
  while(p){int j=lsb(p);p&=p-1;int add=got[j]&~visited;visited|=add;next|=add;
   while(add){int k=lsb(add);add&=add-1;parentC[m][k]=j;}}
  level[m][t++]=front=next;
 }seen[m]=true;
}
inline void result(W u,W v,int m,int t){
 if(!m||!t){memcpy(wp,"-1\n",3);wp+=3;return;}
 if(m&t){memcpy(wp,"2 ",2);wp+=2;emit(u);emit(v);wp[-1]='\n';return;}
 if(!seen[m])layers(m);int d=1;while(level[m][d]&&!(level[m][d]&t))++d;
 if(!level[m][d]){memcpy(wp,"-1\n",3);wp+=3;return;}
 int l=d+2;if(l>=10){*wp++='1';l-=10;}*wp++=char('0'+l);*wp++=' ';emit(u);
 int x=lsb(level[m][d]&t);W path[10];for(int i=d;i>0;--i){int y=parentC[m][x];path[i-1]=bridge[x][y];x=y;}
 for(int j=0;j<d;++j)emit(path[j]);emit(v);wp[-1]='\n';
}
#ifndef TRIELG
#define TRIELG 5
#endif
constexpr int L=TRIELG,R=1<<L,C=(418195493+(R*R-1))/(R*R); // 53^5 different fixed-width codes
unsigned short pr[C+2],sec[50001*R],mt[50001*R];int ns,nf;
unsigned short pa[65536];unsigned char atom[256];
inline void letters(){for(int i=0;i<26;++i){atom['A'+i]=1+i;atom['a'+i]=27+i;}
 for(int c=0;c<65536;++c)pa[c]=53*atom[c&255]+atom[c>>8];}
inline U code(W v){return (pa[v&65535]*2809u+pa[(v>>16)&65535])*53u+atom[(v>>32)&255];}
inline int place(W v,bool insert){
 U a=code(v);auto &i=pr[a>>(2*L)];if(!i){if(!insert)return -1;i=++ns;}
 auto &j=sec[int(i)*R+((a>>L)&(R-1))];if(!j){if(!insert)return -1;j=++nf;}
 return int(j)*R+(a&(R-1));
}
W key2[131072+4],listkey[50002],s1=0xc47cb6f4a975d62bull,s2=0x9e3779b97f4a7c15ull;
unsigned short id2[131072+4],member[50002];int nd,rounds,crowded,usedN,used[50002];
inline W mix(W x){x^=x>>30;x*=0xbf58476d1ce4e5b9ull;x^=x>>27;x*=0x94d049bb133111ebull;return x^(x>>31);}
inline unsigned short &slot(W v,bool create,bool &slow){
 W z=v^(v>>23);int h1=(z*s1)>>(64-18);
 for(int i=h1;i<h1+2;++i){W w=key[i];if(w==v)return maskv[i];if(!w){if(create){key[i]=v;used[usedN++]=i;}return maskv[i];}}
 z=(v^(v>>17))*s2;int h2=(z^(z>>31))&131071;
 for(int i=h2;i<h2+2;++i){W w=key2[i];if(w==v)return id2[i];if(!w){if(create){key2[i]=v;used[usedN++]=~i;}return id2[i];}}
 slow=true;int i=place(v,create);return i<0?member[0]:mt[i];
}
void rebuild(){
 ++rounds;W seed=mix(s1^listkey[nd]^W(nd));s1=seed|1;s2=mix(seed^s2)|1;
 for(int j=0;j<usedN;++j){int i=used[j];if(i>=0){key[i]=0;maskv[i]=0;}else{key2[~i]=0;id2[~i]=0;}}usedN=0;crowded=0;
 for(int i=1;i<=nd;++i){bool slow=false;slot(listkey[i],true,slow)=i;}
}
inline int id(W v,bool create){
 bool slow=false;auto &s=slot(v,create,slow);int i=s;if(!i&&create){s=i=++nd;listkey[i]=v;}if(slow&&++crowded>256+nd/8)rebuild();return i;
}

inline unsigned short &membership(W v,bool create){
#ifdef ONLY_TRIE
 int h=place(v,create);return h<0?member[0]:mt[h];
#else
 return member[id(v,create)];
#endif
}
void adaptive(){
 letters();n=readi();bool all=false;for(int i=0;i<n;++i){int k=readi(),need=(1<<i)-1,j=0;
  if(k==50000)all=true; // every name anywhere in the input belongs to this clique
  if(all){for(;j<k;++j)readname();continue;}
  for(;j<k&&((got[i]&need)!=need);++j){W v=readname();join(i,membership(v,true),v);}
  for(;j<k;++j){W v=readname();membership(v,true)|=1<<i;}}
 int q=readi();while(q--){W u=readname(),v=readname();if(all)result(u,v,1,1);else result(u,v,membership(u,false),membership(v,false));}
}
int main(){
 bool mapped=false;
#ifdef CAN_MAP
 if(lseek(0,0,SEEK_CUR)==0){auto sz=lseek(0,0,SEEK_END);if(sz>=0)lseek(0,0,SEEK_SET);
  if(sz>=32){void*p=mmap(nullptr,sz,PROT_READ,MAP_PRIVATE,0,0);if(p!=MAP_FAILED){rd=(const char*)p;endp=rd+sz;safe=endp-16;mapped=true;}}}
#endif
 if(!mapped){size_t t=fread(in,1,sizeof(in)-16,stdin);if(t==sizeof(in)-16){big.assign(in,in+t);char b[65536];while(size_t g=fread(b,1,sizeof b,stdin))big.insert(big.end(),b,b+g);big.resize(big.size()+16,0);rd=big.data();endp=rd+big.size();safe=endp-16;}}
 adaptive();fwrite(out,1,wp-out,stdout);
}
