#include <array>
#if defined(__x86_64__)
#include <immintrin.h>
#endif
#include <cerrno>
#if defined(__linux__)
#include <fcntl.h>
#endif
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <bit>

#if defined(__unix__)
#include <unistd.h>
#include <sys/mman.h>
#endif
using namespace std;
#if defined(FORCE_AVX2)
constexpr bool allow512=false;
#else
constexpr bool allow512=true;
#endif
using u32=uint32_t;using u64=uint64_t;
const unsigned char *p,*endp;
bool load(){
#if defined(__unix__)
 auto pos=lseek(0,0,SEEK_CUR);if(pos==0){auto len=lseek(0,0,SEEK_END);lseek(0,0,SEEK_SET);if(len>0){
 auto m=mmap(nullptr,len,PROT_READ,MAP_PRIVATE,0,0);if(m!=MAP_FAILED){p=(const unsigned char*)m;endp=p+len;return true;}}}
#endif
 size_t cap=12u<<20,n=0;unsigned char* m=nullptr;
#if defined(__linux__)
 if(fcntl(0,F_GETPIPE_SZ)>0)fcntl(0,F_SETPIPE_SZ,1<<20);
 void* aligned=nullptr;if(posix_memalign(&aligned,2u<<20,cap)==0){m=(unsigned char*)aligned;madvise(m,cap,MADV_HUGEPAGE);}
#endif
 if(!m)m=(unsigned char*)malloc(cap);if(!m)return false;
 for(;;){if(n==cap){cap*=2;auto q=(unsigned char*)malloc(cap);if(!q)return false;memcpy(q,m,n);free(m);m=q;}
#if defined(__unix__)
 auto len=read(0,m+n,min(cap-n,size_t(1u<<20)));if(len<0){if(errno==EINTR)continue;return false;}
#else
 auto len=fread(m+n,1,cap-n,stdin);
#endif
 if(!len)break;n+=len;}p=m;endp=m+n;return true;
}
inline void blank(){while(p<endp&&*p<=32)p++;}
inline int number(){blank();int neg=*p=='-';p+=(neg||*p=='+');u32 v=0;
 if(endp-p>=8){u64 x;memcpy(&x,p,8);if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);constexpr u64 hi=0x8080808080808080ULL;
 int n=countr_zero(~((hi|x)-0x2121212121212121ULL)&hi)/8;
 x&=0xf0f0f0f0f0f0f0fULL;if(n<8)x<<=8*(8-n);x=(x*10+(x>>8))&0xff00ff00ff00ffULL;x=(x*100+(x>>16))&0xffff0000ffffULL;v=u32(x*10000+(x>>32));p+=n;
 }while(p<endp&&*p>32)v=10*v+*p++-'0';return neg?-int(v):int(v);
}
constexpr int N=300002,ID=(1<<19)-1;
constexpr int H=2<<20; // Linux huge-page hints are optional; correctness never depends on them.
alignas(H) array<unsigned,2> loc[2][N];alignas(H) int xy[2][N],ord[2][N],lst[2][N];alignas(H) array<int,2> seg[2][N];alignas(H) u64 A[N],B[N];
int n,m,hits[N];bool dead[N];u32 hist[2][65536];
alignas(H) char ob[5<<20];char *wr=ob;unsigned lens[1024];char dec[1024][8];
void digits(){for(int i=0;i<1000;i++){int a=i/100,b=i/10%10,c=i%10;dec[i][0]='0'+a;dec[i][1]='0'+b;dec[i][2]='0'+c;dec[i][3]=' ';lens[i]=i<10?2:i<100?1:0;}}
inline void num(int x,char end){int a=x/1000,b=x-a*1000,k=lens[a?a:b];if(a){memcpy(wr,dec[a]+k,4);wr+=3-k;memcpy(wr,dec[b],4);wr+=3;}
else{memcpy(wr,dec[b]+k,4);wr+=3-k;}*wr++=end;}
// Stable counting passes; the payload is either an ID or a position in x order.
u64* radix(int t,int *ref){auto x=xy[t];
 memset(hist,0,sizeof hist);u32 base=u32(x[ref?ref[0]:1])^0x80000000,df=0;
 for(int k=0;k<n;k++){int i=ref?ref[k]:k+1;u32 v=u32(x[i])^0x80000000;A[k]=(u64(v)<<19)|(ref?k:i);df|=base^v;
 hist[0][v&65535]++;hist[1][(v>>16)&65535]++;}
 auto a=A,b=B;for(int z=0;z<2;z++){int shift=z*16;if(!((df>>shift)&65535))continue;
 int total=0;for(auto &h:hist[z]){u32 q=h;h=total;total+=q;}for(int i=0;i<n;i++){u64 v=a[i];b[hist[z][(v>>(19+shift))&65535]++]=v;}swap(a,b);}return a;
}
// Stable y ordering of x-ordered input already sorts each horizontal line by x.
// Appending this stream to x buckets simultaneously sorts the vertical lines by y.
void build(){auto a=radix(0,nullptr);int gx=0,gy=0;auto ref=ord[0],xg=ord[1];
 for(int l=0;l<n;){int r=l+1;while(r<n&&(a[r]>>19)==(a[l]>>19))r++;int g=0;if(r-l>1){g=++gx;seg[0][g]={l,l};}
 for(int i=l;i<r;i++){ref[i]=a[i]&ID;xg[i]=g;}l=r;}
 a=radix(1,ref);
 for(int l=0;l<n;){int r=l+1;while(r<n&&(a[r]>>19)==(a[l]>>19))r++;int g=0;if(r-l>1){g=++gy;seg[1][g]={l,r};}
 for(int i=l;i<r;i++){int k=a[i]&ID,v=ref[k],x=xg[k];if(g){loc[1][v]={(unsigned)g,(unsigned)i};lst[1][i]=v;}
 if(x){int j=seg[0][x][1]++;loc[0][v]={(unsigned)x,(unsigned)j};lst[0][j]=v;}}l=r;}
}

#if defined(__x86_64__) && !defined(FORCE_BASE)
#define VEC __attribute__((target("avx512f,avx512bw,avx512cd,avx512vl,avx2,avx512dq")))
VEC inline __m512i width64(__m512i x){auto hi=_mm512_set1_epi64(0x8080808080808080ULL);auto h=_mm512_andnot_si512(_mm512_sub_epi64(_mm512_or_si512(x,hi),_mm512_set1_epi64(0x3030303030303030ULL)),hi);return _mm512_sub_epi64(_mm512_set1_epi64(64),_mm512_lzcnt_epi64(h));}
VEC inline __m512i bytes(__m512i x,__m512i w){return _mm512_and_si512(_mm512_sllv_epi64(_mm512_set1_epi64(0xf0f0f0f0f0f0f0fULL),w),x);}
VEC inline __m512i pairs(__m512i x){auto s=_mm512_maddubs_epi16(x,_mm512_set1_epi16(0x010a));auto v=_mm512_madd_epi16(s,_mm512_set1_epi32(0x00010064));return _mm512_add_epi32(_mm512_mullo_epi32(_mm512_set1_epi32(10000),v),_mm512_srli_epi64(v,32));}
VEC inline __m512i separator(__m512i x,__m512i w){return _mm512_srlv_epi64(x,_mm512_sub_epi64(w,_mm512_set1_epi64(8)));}
VEC inline __m256i decoded(const unsigned char*base,__m256i off){auto x=_mm512_i32gather_epi64(off,base-7,1),y=_mm512_i32gather_epi64(off,base-15,1);auto wa=width64(x),wb=width64(y);auto low=pairs(bytes(x,wa)),mb=bytes(y,wb);auto longv=_mm512_cmpeq_epi64_mask(wa,_mm512_setzero_si512());auto extra=_mm512_srli_epi64(_mm512_maddubs_epi16(mb,_mm512_set1_epi16(0x010a)),48);auto ans=_mm512_mask_add_epi64(low,longv,low,_mm512_mullo_epi32(extra,_mm512_set1_epi32(100000000)));auto sep=_mm512_mask_blend_epi64(longv,separator(x,wa),separator(y,wb));auto neg=_mm512_cmpeq_epi64_mask(_mm512_and_si512(sep,_mm512_set1_epi64(255)),_mm512_set1_epi64('-'));auto result=_mm512_cvtepi64_epi32(_mm512_mask_sub_epi64(ans,neg,_mm512_setzero_si512(),ans));
 unsigned padded=longv&_mm512_cmplt_epu64_mask(wb,_mm512_set1_epi64(48));if(padded){int value[8],offset[8];_mm256_storeu_si256((__m256i*)value,result);_mm256_storeu_si256((__m256i*)offset,off);
  while(padded){int j=countr_zero(padded);auto q=base+offset[j];unsigned v=0,mul=1;while(*q>='0'){v+=(*q-- -'0')*mul;mul*=10;}value[j]=*q=='-'?-int(v):int(v);padded&=padded-1;}result=_mm256_loadu_si256((const __m256i*)value);}return result;}
VEC void batchcoords(int start,const unsigned char*base){int e[256],k=0,i=start,need=2*(n-start+1);const unsigned char*q=p;
 while(need){while(need-k>=64&&k<=192&&endp-q>=65){auto x=_mm512_loadu_si512(q);u64 bits=_mm512_cmpgt_epi8_mask(x,_mm512_set1_epi8(32));u64 f=bits&~((bits>>1)|(u64(q[64]>32)<<63));while(f){e[k++]=q-base+countr_zero(f);f&=f-1;}q+=64;}
 while(k<min(need,128)){if(*q>32&&(q+1==endp||q[1]<=32))e[k++]=q-base;q++;}
 int b=0;for(;b+8<=k;b+=8,i+=4){auto v=decoded(base,_mm256_loadu_si256((const __m256i*)(e+b)));v=_mm256_permutevar8x32_epi32(v,_mm256_setr_epi32(0,2,4,6,1,3,5,7));_mm_storeu_si128((__m128i*)(xy[0]+i),_mm256_castsi256_si128(v));_mm_storeu_si128((__m128i*)(xy[1]+i),_mm256_extracti128_si256(v,1));}
 need-=b;k-=b;memmove(e,e+b,k*sizeof(int));if(need==k){for(int j=0;j<k;j++){const auto*u=base+e[j];unsigned val=0,mul=1;while(*u>='0'){val+=(*u-- -'0')*mul;mul*=10;}xy[j%2][i+j/2]=*u=='-'?-int(val):int(val);}break;}}
 p=q;}

#endif
void coordinates(const unsigned char* file){int i=1;
#if defined(__x86_64__) && !defined(FORCE_BASE)
 if(allow512&&n>=256&&endp-file<INT32_MAX&&__builtin_cpu_supports("avx512bw")&&__builtin_cpu_supports("avx512cd")&&__builtin_cpu_supports("avx512vl")&&__builtin_cpu_supports("avx512dq")){
 while(i<=n&&p-file<32){xy[0][i]=number();xy[1][i]=number();i++;}if(i<=n)batchcoords(i,p-16);return;}
#endif
 for(;i<=n;i++){xy[0][i]=number();xy[1][i]=number();}
}

alignas(H) unsigned cmd[N];
inline u32 lastid(const unsigned char* last){u64 x;memcpy(&x,last-7,8);if constexpr(endian::native==endian::big)x=__builtin_bswap64(x);constexpr u64 hi=0x8080808080808080ULL;
 int drop=bit_width(~((hi|x)-0x3030303030303030ULL)&hi);x&=0xf0f0f0f0f0f0f0fULL<<drop;
 x=(x*10+(x>>8))&0xff00ff00ff00ffULL;x=(x*100+(x>>16))&0xffff0000ffffULL;return u32(x*10000+(x>>32));}
inline unsigned enc(int v,int d){return 4*v+2*(d=='E'||d=='W')+(d=='E'||d=='N');}
#if defined(__x86_64__) && !defined(FORCE_BASE)
__attribute__((target("avx2"))) void qryavx(int &k){while(endp-p>=32){auto x=_mm256_loadu_si256((const __m256i*)p);unsigned b=_mm256_movemask_epi8(_mm256_cmpgt_epi8(x,_mm256_set1_epi8(64)));while(b){int j=countr_zero(b);const auto* q=p+j-2;while(*q<=32)q--;cmd[k++]=enc(lastid(q),p[j]);b&=b-1;}p+=32;}}
#endif
#if defined(__x86_64__) && !defined(FORCE_BASE)
VEC void batchqueries(){int e[256],k=0,o=0;const unsigned char*base=p-16,*q=p;
 while(o<m){while(endp-q>=64&&k<=192){u64 b=_mm512_cmpgt_epi8_mask(_mm512_loadu_si512(q),_mm512_set1_epi8(64));while(b){e[k++]=q-base+countr_zero(b);b&=b-1;}q+=64;}
 while(q<endp&&k<128){if(*q>64)e[k++]=q-base;q++;}
 int j=0;for(;j+8<=k;j+=8){auto off=_mm256_loadu_si256((const __m256i*)(e+j));auto x=_mm512_i32gather_epi64(off,base-9,1);
 auto v=pairs(bytes(x,width64(x)));auto dx=_mm256_srli_epi32(_mm256_i32gather_epi32((const int*)(base-3),off,1),24);
 auto id=_mm512_cvtepi64_epi32(v);auto h=_mm256_cmpeq_epi32(_mm256_and_si256(dx,_mm256_set1_epi32(5)),_mm256_set1_epi32(5)),f=_mm256_cmpeq_epi32(_mm256_and_si256(dx,_mm256_set1_epi32(16)),_mm256_setzero_si256());
 auto out=_mm256_or_si256(_mm256_slli_epi32(id,2),_mm256_or_si256(_mm256_and_si256(h,_mm256_set1_epi32(2)),_mm256_and_si256(f,_mm256_set1_epi32(1))));_mm256_storeu_si256((__m256i*)(cmd+o+j),out);
 unsigned ex=_mm512_cmplt_epu64_mask(_mm512_srli_epi64(x,56),_mm512_set1_epi64('0'));while(ex){int lane=countr_zero(ex);auto dir=base+e[j+lane],z=dir-2;while(*z<=32)z--;cmd[o+j+lane]=enc(lastid(z),*dir);ex&=ex-1;}
 }o+=j;k-=j;memmove(e,e+j,k*sizeof(int));if(q==endp){for(int i=0;i<k;i++){auto d=base+e[i],u=d-2;while(*u<=32)u--;cmd[o++]=enc(lastid(u),*d);}break;}}
 p=q;}
#endif
void queries(const unsigned char*file){int k=0;
#if defined(__x86_64__) && !defined(FORCE_BASE)
 if(allow512&&p-file>=32&&endp-file<INT32_MAX&&__builtin_cpu_supports("avx512bw")&&__builtin_cpu_supports("avx512cd")&&__builtin_cpu_supports("avx512vl")&&__builtin_cpu_supports("avx512dq")){batchqueries();return;}
 if(p-file>=16&&__builtin_cpu_supports("avx2")){qryavx(k);for(;p<endp;p++)if(*p>64){const auto*q=p-2;while(*q<=32)q--;cmd[k++]=enc(lastid(q),*p);}return;}
#endif
 for(;k<m;k++){int v=number();blank();cmd[k]=enc(v,*p++);}
}

int main(){
#if defined(__linux__) && defined(MADV_HUGEPAGE)
 madvise(ob,sizeof ob,MADV_HUGEPAGE);madvise(loc,sizeof loc,MADV_HUGEPAGE);madvise(seg,sizeof seg,MADV_HUGEPAGE);madvise(xy,sizeof xy,MADV_HUGEPAGE);madvise(ord,sizeof ord,MADV_HUGEPAGE);madvise(lst,sizeof lst,MADV_HUGEPAGE);madvise(A,sizeof A,MADV_HUGEPAGE);madvise(B,sizeof B,MADV_HUGEPAGE);
#endif
 digits();if(!load())return 1;auto file=p;n=number();m=number();coordinates(file);queries(file);
 build();
 // Each line keeps its surviving interval, with possible holes from perpendicular
 // shots. A ray trims one end permanently: both axes together visit at most 2n slots.
 constexpr int Q=64;int actor[Q],axis[Q],sign[Q];array<unsigned,2> hint[Q];
 for(int j=0;j<m;j+=Q){int z=min(Q,m-j);for(int i=0;i<z;i++){unsigned q=cmd[j+i];int v=q>>2;actor[i]=v;axis[i]=q>>1&1;sign[i]=q&1;__builtin_prefetch(loc[axis[i]]+v);__builtin_prefetch(dead+v);}
 for(int i=0;i<z;i++){hint[i]=loc[axis[i]][actor[i]];__builtin_prefetch(seg[axis[i]]+hint[i][0]);__builtin_prefetch(lst[axis[i]]+hint[i][1]);}
 for(int i=0;i<z;i++){int v=actor[i];if(dead[v]){memcpy(wr,"ignore\n",7);wr+=7;continue;}
 int t=axis[i],s=sign[i],g=hint[i][0],h=0;
 if(g){auto &z=seg[t][g];auto a=lst[t];int k=hint[i][1];if(s){for(int i=k+1;i<z[1];i++){int u=a[i];hits[h]=u;h+=!dead[u];dead[u]=1;}z[1]=k+1;}
 else{for(int i=k-1;i>=z[0];i--){int u=a[i];hits[h]=u;h+=!dead[u];dead[u]=1;}z[0]=k;}}
 if(!h){*wr++='0';*wr++='\n';continue;}num(h,' ');for(int i=0;i<h;i++)num(hits[i],i+1==h?'\n':' ');
 }}fwrite(ob,1,wr-ob,stdout);return 0;}
