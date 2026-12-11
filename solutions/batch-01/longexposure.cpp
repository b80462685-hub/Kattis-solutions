#include <bits/stdc++.h>
using namespace std;
using I = long long;
using Range = pair<I,I>;
using Box = array<int,4>;
constexpr int N=1000;
Box box[N];
int n;

I sq(I x) {return x*x;}
Range norm(int a,int b) {
    I l=(a<=0&&b>=0)?0:min(sq(a),sq(b));
    return {l,max(sq(a),sq(b))};
}
vector<Range> unite(vector<Range>& v) {
    sort(v.begin(),v.end());
    vector<Range> out;
    for(auto [a,b]:v) if(a<b) {
        if(out.empty() || out.back().second<a) out.emplace_back(a,b);
        else out.back().second=max(out.back().second,b);
    }
    return out;
}
vector<Range> intersect(const vector<Range>& a,const vector<Range>& b) {
    vector<Range> out;
    size_t i=0,j=0;
    while(i<a.size()&&j<b.size()) {
        I l=max(a[i].first,b[j].first),r=min(a[i].second,b[j].second);
        if(l<r) out.emplace_back(l,r);
        if(a[i].second<b[j].second) ++i; else ++j;
    }
    return out;
}
I lengths(const vector<Range>& v) {
    I s=0;
    for(auto [l,r]:v) s+=r-l;
    return s;
}
void boundary(int axis,const vector<Range>& possible,vector<Range>& gray) {
    vector<int> y;
    vector<array<int,4>> events;
    int side=axis^1;
    for(int i=0;i<n;++i) {
        auto z=box[i];
        y.push_back(z[side]); y.push_back(z[side+2]);
        events.push_back({z[axis],z[side],z[side+2],1});
        events.push_back({z[axis+2],z[side],z[side+2],-1});
    }
    sort(y.begin(),y.end());y.erase(unique(y.begin(),y.end()),y.end());
    sort(events.begin(),events.end());
    int cover[2*N]{},stamp[2*N]{}, touched[2*N];
    bool was[2*N]{};
    for(size_t i=0;i<events.size();) {
        int x=events[i][0],tag=i+1,cnt=0;
        do {
            auto [_,a,b,d]=events[i++];
            int l=lower_bound(y.begin(),y.end(),a)-y.begin();
            int h=lower_bound(y.begin(),y.end(),b)-y.begin();
            for(int j=l;j<h;++j) {
                if(stamp[j]!=tag) {
                    stamp[j]=tag;was[j]=cover[j]>0;
                    touched[cnt++]=j;
                }
                cover[j]+=d;
            }
        } while(i<events.size() && events[i][0]==x);
        const I xx=sq(x);
        if(xx>=possible.back().second) continue;
        for(int p=0;p<cnt;++p) {
            int j=touched[p];
            if(was[j]==(cover[j]>0)) continue;
            auto [l,r]=norm(y[j],y[j+1]);
            l+=xx;r+=xx;
            l=max(l,possible.front().first);
            r=min(r,possible.back().second);
            if(l<r) gray.emplace_back(l,r);
        }
    }
}
int main() {
    if(scanf("%d",&n)!=1) return 0;
    vector<Range> any,on[4];
    auto addRay=[&](int side,int a,int b) {
        if(b>0) on[side].emplace_back(sq(max(a,0)),sq(b));
        if(a<0) on[side+1].emplace_back(sq(min(0,b)),sq(a));
    };
    for(int i=0;i<n;++i) {
        int a,b,w,h;
        scanf("%d%d%d%d",&a,&b,&w,&h);
        int c=a+w,d=b+h;
        box[i]={a,b,c,d};
        auto [l,r]=norm(a,c);auto [s,t]=norm(b,d);
        any.emplace_back(l+s,r+t);
        if(b<=0&&d>=0) addRay(0,a,c);
        if(a<=0&&c>=0) addRay(2,b,d);
    }
    auto potential=unite(on[0]);
    for(int i=1;i<4 && !potential.empty();++i) potential=intersect(potential,unite(on[i]));
    I all=lengths(unite(any)),black=0;
    if(!potential.empty()) {
        vector<Range> gray;
        boundary(0,potential,gray);boundary(1,potential,gray);
        black=lengths(potential)-lengths(intersect(potential,unite(gray)));
    }
    const long double pi=acosl(-1.0L);
    printf("%.12Lf %.12Lf\n",pi*black,pi*(all-black));
}
