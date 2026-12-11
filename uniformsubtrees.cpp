#include <bits/stdc++.h>
#include <unistd.h>
#pragma GCC optimize("O3")
using namespace std;
using P=pair<int,int>;
using U=uint64_t;
static vector<vector<int>> trie(1);
static unordered_map<U,vector<int>> hashes;
static unordered_map<U,P> pairMemo;

static inline U hashTr(const vector<int>& a){
    U h=0x9e3779b97f4a7c15ull ^ a.size();
    for(unsigned x:a){h^=x+0x9e3779b97f4a7c15ull;h=rotl(h,21)*0xd6e8feb86659fd93ull;}
    return h;
}
static int intern(vector<int>&& a){
    if(a.empty())return 0;
    auto& set=hashes[hashTr(a)];
    for(int u:set)if(trie[u]==a)return u;
    int u=trie.size();
    set.push_back(u);trie.push_back(move(a));return u;
}
static inline P at2(int a,int b);
static vector<int> threshold(vector<P> active,int all){
    if(active.empty())return vector<int>(all);
    if(active.size()==1){
        vector<int> out(all);
        fill_n(out.begin(),active[0].second,active[0].first);
        return out;
    }
    if(all==2){
        auto [a,b]=at2(active[0].first,active[1].first);
        return {a,b};
    }
    // A column j represents the j-th degree among the supplied tries. Its
    // own threshold row specifies the answer at j for each child threshold.
    int n=0;
    for(auto [u,k]:active)n=max(n,int(trie[u].size()));
    vector<vector<P>> columns(n);
    for(auto [u,k]:active){
        int j=0;
        for(int v:trie[u])columns[j++].emplace_back(v,k);
    }
    vector<vector<int>> rows(all);
    vector<int> answer(all);
    for(auto& col:columns){
        int cnt=0;
        for(auto [u,k]:col)cnt+=k;
        sort(col.begin(),col.end());
        int out=0;
        for(auto [u,k]:col)if(u){
            if(out&&col[out-1].first==u)col[out-1].second+=k;
            else col[out++]={u,k};
        }
        col.resize(out);
        auto part=threshold(move(col),cnt);
        for(int i=0;i<cnt;++i)rows[i].push_back(part[i]);
    }
    for(int i=0;i<all;++i)answer[i]=intern(move(rows[i]));
    return answer;
}
static inline P at2(int a,int b){
    if(a>b)swap(a,b);
    if(a==b)return {a,b};
    if(!a)return {b,0};
    U tag=(U(a)<<32)|unsigned(b);
    if(auto it=pairMemo.find(tag);it!=pairMemo.end())return it->second;
    int na=trie[a].size(),nb=trie[b].size(),n=min(na,nb);
    vector<int> x(max(na,nb)),y(n);
    for(int j=0;j<n;++j){
        auto [u,v]=at2(trie[a][j],trie[b][j]);
        x[j]=u;y[j]=v;
    }
    const auto& extra=na>nb?trie[a]:trie[b];
    copy(extra.begin()+n,extra.end(),x.begin()+n);
    P p={intern(move(x)),intern(move(y))};
    pairMemo.emplace(tag,p);return p;
}
alignas(64) static char buf[1<<20],prefix[24000];
static int used;
static void flush(){
    int p=0;
    while(p<used){
        ssize_t z=write(1,buf+p,used-p);
        if(z<0&&errno==EINTR)continue;
        if(z<=0)exit(0);
        p+=z;
    }
    used=0;
}
static void emit(int u,int n){
    if(used+n+2>int(sizeof buf))flush();
    memcpy(buf+used,prefix,n);used+=n;
    buf[used++]='0';buf[used++]='\n';
    int j=0;
    for(int v:trie[u]){
        auto p=to_chars(prefix+n,prefix+sizeof prefix,++j).ptr;
        *p++=' ';
        emit(v,p-prefix);
    }
}
int main(){
    char s[8008];
    if(!fgets(s,sizeof s,stdin))return 0;
    int cnt=0;
    vector<vector<int>> nodes(1);
    vector<int> stack;
    for(const char*p=s;*p;++p){
        if(*p=='('){
            int u=++cnt;
            if(!stack.empty())nodes[stack.back()].push_back(u);
            stack.push_back(u);nodes.emplace_back();
        }else if(*p==')')stack.pop_back();
    }
    trie.reserve(cnt*3);hashes.reserve(cnt*3);pairMemo.reserve(cnt);
    vector<int> dp(cnt+1);
    for(int u=cnt;u;--u){
        auto & c=nodes[u];
        if(c.empty())continue;
        if(c.size()==1){dp[u]=intern(vector<int>{dp[c[0]]});continue;}
        for(int& v:c)v=dp[v];
        sort(c.begin(),c.end());
        vector<P> group;
        for(int v:c)if(v){
            if(!group.empty()&&group.back().first==v)++group.back().second;
            else group.emplace_back(v,1);
        }
        dp[u]=intern(threshold(move(group),c.size()));
    }
    emit(dp[1],0);flush();
}
