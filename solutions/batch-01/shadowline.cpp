#include <bits/stdc++.h>
using namespace std;
using ll=long long;
using P=pair<ll,ll>;
const P zero={0,1}, inf={1LL<<60,1};
bool lt(P a,P b){
    if(a==inf) return false;
    if(b==inf) return true;
    return a.first*b.second<b.first*a.second;
}
P mx(P a,P b){return lt(a,b)?b:a;}
P mn(P a,P b){return lt(a,b)?a:b;}
using I=pair<P,P>;
int main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    int n,w;if(!(cin>>n>>w))return 0;
    vector<int>x(n),l(n),h(n),ord(n);
    for(int i=0;i<n;++i)cin>>x[i]>>l[i]>>h[i],ord[i]=i;
    sort(ord.begin(),ord.end(),[&](int a,int b){return l[a]<l[b];});
    int r=h[ord[0]],split=-1;
    for(int j:ord){
        if(l[j]>r&&split<0)split=j;
        r=max(r,h[j]);
    }
    if(split<0){cout<<"-1\n";return 0;}
    iter_swap(find(ord.begin(),ord.end(),split),ord.begin());
    map<P,P,decltype(&lt)> good(&lt);
    good.emplace(zero,inf);
    vector<I> cuts;
    cuts.reserve(n+1);
    auto erase_gap=[&](P a,P b){
        if(!lt(a,b))return;
        auto it=good.lower_bound(a);
        if(it!=good.begin()){
            auto p=prev(it);
            if(lt(a,p->second)){
                P end=p->second;
                p->second=a;
                if(lt(b,end)){good.emplace_hint(it,b,end);return;}
            }
        }
        while(it!=good.end()&&lt(it->first,b)){
            P end=it->second;
            it=good.erase(it);
            if(lt(b,end)){good.emplace_hint(it,b,end);return;}
        }
    };
    for(int i:ord){
        ll y=l[i], xi=x[i];
        P left=good.begin()->first,right=good.rbegin()->second;
        P ml=left,mr=right; // times at which lower endpoint i is globally least
        P low=left,high=right; // connected covered prefixes and suffixes
        cuts.clear();
        for(int j=0;j<n;++j)if(i!=j){
            {
                ll d=y-l[j], p=(ll)l[j]*xi-y*x[j];
                // lower_j <= lower_i iff d*t >= p
                if(d>0)mr=mn(mr,{p,d});
                else ml=mx(ml,{-p,-d});
                // lower_i <= upper_j iff e*t >= q
                ll e=h[j]-y,q=y*x[j]-(ll)h[j]*xi;
                P a=left,b=right;
                if(d>0)a=mx(a,{p,d});else b=mn(b,{-p,-d});
                if(e>0)a=mx(a,{q,e});else b=mn(b,{-q,-e});
                if(!lt(a,b))continue;
                if(!lt(low,a))low=mx(low,b);
                else if(!lt(b,high))high=mn(high,a);
                else cuts.emplace_back(a,b);
                if(!lt(low,high))break;
            }
        }
        if(!lt(low,high))continue;
        if(!lt(low,ml))low=mx(low,mr);
        else if(!lt(mr,high))high=mn(high,ml);
        else if(lt(ml,mr))cuts.emplace_back(ml,mr);
        if(!lt(low,high))continue;
        cuts.erase(remove_if(cuts.begin(),cuts.end(),[&](I a){return !lt(low,a.second)||!lt(a.first,high);}),cuts.end());
        sort(cuts.begin(),cuts.end(),[](I a,I b){return lt(a.first,b.first);});
        P reach=low;
        for(I a:cuts){
            erase_gap(reach,a.first);
            reach=mx(reach,a.second);
            if(!lt(reach,high))break;
        }
        erase_gap(reach,high);
        if(good.empty()){cout<<"0\n";return 0;}
    }
    long double ans=0;
    for(auto [a,b]:good)ans+=(b.first*a.second-a.first*b.second)/(long double)(a.second*b.second);
    cout<<fixed<<setprecision(12)<<ans<<'\n';
}
