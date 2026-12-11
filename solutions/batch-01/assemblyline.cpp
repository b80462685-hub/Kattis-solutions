#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
constexpr int N=208, K=26, INF=1<<28;
alignas(32) static int dl[201][K][N], dr[201][K][N];
static int from[K][K*K],to[K][K*K],cost[K][K*K],nr[K];

__attribute__((target("avx2")))
static int comb8(int i,int j,int z,int start,int stop){
    auto best=_mm256_set1_epi32(INF);
    for(int r=0;r<nr[z];r++){
        const int* a=dl[i][from[z][r]];
        const int* b=dr[j][to[z][r]];
        auto w=_mm256_set1_epi32(cost[z][r]);
        auto low=_mm256_set1_epi32(INF);
        for(int p=start;p<stop;p+=8){
            auto u=_mm256_load_si256((const __m256i*)(a+p));
            auto v=_mm256_load_si256((const __m256i*)(b+p));
            low=_mm256_min_epi32(low,_mm256_add_epi32(u,v));
        }
        best=_mm256_min_epi32(best,_mm256_add_epi32(low,w));
    }
    auto v=_mm_min_epi32(_mm256_castsi256_si128(best),_mm256_extracti128_si256(best,1));
    v=_mm_min_epi32(v,_mm_shuffle_epi32(v,78));
    return _mm_cvtsi128_si32(_mm_min_epi32(v,_mm_shuffle_epi32(v,177)));
}
static int scalar(int i,int j,int z,int l,int h){
    int best=INF;
    for(int r=0;r<nr[z];r++){
        const int* a=dl[i][from[z][r]];
        const int* b=dr[j][to[z][r]];
        int low=INF;
        for(int p=l;p<h;p++)low=min(low,a[p]+b[p]);
        best=min(best,low+cost[z][r]);
    }
    return best;
}
int main(){
    int k,t;
    if(scanf("%d",&k)!=1 || !k)return 0;
    char sym[K],str[N]; int idx[256];
    for(int a=0;a<k;a++){scanf(" %c",sym+a);idx[(unsigned char)sym[a]]=a;}
    for(int a=0;a<k;a++)for(int b=0;b<k;b++){
        int w; char c;
        scanf(" %d-%c",&w,&c);
        int z=idx[(unsigned char)c],r=nr[z]++;
        from[z][r]=a; to[z][r]=b; cost[z][r]=w;
    }
    scanf("%d",&t);
    bool avx=__builtin_cpu_supports("avx2");
    while(t--){
        scanf("%207s",str);
        int n=strlen(str);
        // Only valid shorter intervals can contribute; padding remains INF.
        for(int i=0;i<=n;i++)for(int a=0;a<k;a++){
            fill(dl[i][a],dl[i][a]+N,INF);
            fill(dr[i][a],dr[i][a]+N,INF);
        }
        for(int i=0;i<n;i++){
            int a=idx[(unsigned char)str[i]];
            dl[i][a][i+1]=dr[i+1][a][i]=0;
        }
        for(int len=2;len<=n;len++)for(int i=0,j=len;j<=n;i++,j++){
            int l=(i+1)&~7, h=(j+7)&~7;
            for(int z=0;z<k;z++){
                int v=avx?comb8(i,j,z,l,h):scalar(i,j,z,i+1,j);
                dl[i][z][j]=dr[j][z][i]=v;
            }
        }
        int z=0;
        for(int a=1;a<k;a++)if(dl[0][a][n]<dl[0][z][n])z=a;
        printf("%d-%c\n",dl[0][z][n],sym[z]);
    }
}
