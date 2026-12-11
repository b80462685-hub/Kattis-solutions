#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
using ll=long long;
constexpr int N=5000;
alignas(32) uint32_t a[N][8],b[N][8],forward4[N][8],back4[N][8];
vector<int> order[4],lines[4];
int locate[4][N],group[4][N];
vector<int> starts,finish;
int n;
[[gnu::target("avx2")]] void do_step(int d,uint32_t in[][8],uint32_t out[][8]){
    const auto &vec=order[d], &ls=lines[d];
    for(size_t j=1;j<ls.size();++j){
        int l=ls[j-1],r=ls[j];
        __m256i v=_mm256_setzero_si256();
        for(int p=l;p<r;++p){
            int i=vec[p];
            _mm256_store_si256((__m256i*)out[i],v);
            v=_mm256_add_epi32(v,_mm256_load_si256((const __m256i*)in[i]));
        }
    }
}
void first_step(int d,int s,int k){
    memset(a,0,n*sizeof(a[0]));
    for(int j=0;j<k;++j){
        int v=starts[s+j];
        for(int p=locate[d][v]+1, r=lines[d][group[d][v]+1];p<r;++p)
            a[order[d][p]][j]=1;
    }
}
[[gnu::target("avx2")]] ll solve(){
    __m256i ans=_mm256_setzero_si256();
    for(int i=0;i<(int)starts.size();i+=8){
        int k=min(8,(int)starts.size()-i);
        first_step(0,i,k);
        do_step(1,a,b);do_step(2,b,a);do_step(3,a,forward4);
        first_step(3,i,k);
        do_step(2,a,b);do_step(1,b,a);do_step(0,a,back4);
        for(int v:finish){
            __m256i f=_mm256_load_si256((const __m256i*)forward4[v]);
            __m256i b=_mm256_load_si256((const __m256i*)back4[v]);
            ans=_mm256_add_epi64(ans,_mm256_mul_epu32(f,b));
            ans=_mm256_add_epi64(ans,_mm256_mul_epu32(_mm256_srli_epi64(f,32),_mm256_srli_epi64(b,32)));
        }
    }
    alignas(32) ll out[4];_mm256_store_si256((__m256i*)out,ans);
    return out[0]+out[1]+out[2]+out[3];
}
void scalar_step(int d,uint32_t in[][8],uint32_t out[][8]){
    const auto &vec=order[d], &ls=lines[d];
    for(size_t j=1;j<ls.size();++j){
        uint32_t v[8]={};
        for(int p=ls[j-1];p<ls[j];++p){
            int i=vec[p];
            for(int k=0;k<8;++k){out[i][k]=v[k];v[k]+=in[i][k];}
        }
    }
}
ll scalar_solve(){
    ll ans=0;
    for(int i=0;i<(int)starts.size();i+=8){
        int k=min(8,(int)starts.size()-i);
        first_step(0,i,k);
        scalar_step(1,a,b);scalar_step(2,b,a);scalar_step(3,a,forward4);
        first_step(3,i,k);
        scalar_step(2,a,b);scalar_step(1,b,a);scalar_step(0,a,back4);
        for(int v:finish)for(int j=0;j<k;++j)ans+=(ll)forward4[v][j]*back4[v][j];
    }
    return ans;
}
int main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    if(!(cin>>n))return 0;
    vector<pair<int,int>> points(n);
    for(auto &[x,y]:points)cin>>x>>y;
    sort(points.begin(),points.end());
    points.erase(unique(points.begin(),points.end()),points.end());
    n=points.size();
    for(int d=0;d<4;++d){
        vector<array<int,3>> s;
        for(int i=0;i<n;++i){
            auto [x,y]=points[i];
            int key=d==0?y:d==1?x-y:d==2?x:x+y;
            int t=d<2?x:y;
            s.push_back({key,t,i});
        }
        sort(s.begin(),s.end());
        int prev=INT_MIN;
        for(auto[key,t,i]:s){
            if(prev!=key)lines[d].push_back(order[d].size()),prev=key;
            group[d][i]=lines[d].size()-1;
            locate[d][i]=order[d].size();
            order[d].push_back(i);
        }
        lines[d].push_back(n);
    }
    for(int i=0;i<n;++i){
        if(locate[0][i]+1<lines[0][group[0][i]+1]&&locate[3][i]+1<lines[3][group[3][i]+1])
            starts.push_back(i);
        if(locate[0][i]>lines[0][group[0][i]]&&locate[3][i]>lines[3][group[3][i]])
            finish.push_back(i);
    }
    cout<<(__builtin_cpu_supports("avx2")?solve():scalar_solve())<<'\n';
}
