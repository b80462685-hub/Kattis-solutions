#include <bits/stdc++.h>
using namespace std;
using L=int64_t;

vector<array<int,3>> circle[2];
vector<int> perm[2], parentLeaf[2], color[2];
vector<unsigned char> available[2];
// Layout: begin, end, children, parent, live, expanded box, common color.
vector<array<int,11>> kd[2];
vector<int> belongs;
vector<vector<int>> owns;

int makekd(int t,int l,int r,int par) {
    auto &nodes=kd[t];
    const auto &p=circle[t];
    auto &o=perm[t];
    int v=nodes.size();
    nodes.push_back({l,r,-1,par,r-l,INT_MAX,INT_MAX,INT_MIN,INT_MIN,-1,0});
    int xl=INT_MAX,yl=INT_MAX,xr=INT_MIN,yr=INT_MIN;
    int a=INT_MAX,b=INT_MAX,c=INT_MIN,d=INT_MIN;
    for(int i=l;i<r;++i) {
        auto [x,y,z]=p[o[i]];
        xl=min(xl,x);xr=max(xr,x);yl=min(yl,y);yr=max(yr,y);
        a=min(a,x-z);c=max(c,x+z);b=min(b,y-z);d=max(d,y+z);
    }
    nodes[v][5]=a; nodes[v][6]=b; nodes[v][7]=c; nodes[v][8]=d;
    if(r-l<=7) for(int i=l;i<r;++i) parentLeaf[t][o[i]]=v;
    else {
        int ax=xl-xr<yl-yr?0:1, m=(l+r)/2;
        nth_element(o.begin()+l,o.begin()+m,o.begin()+r,[&](int a,int b){return p[a][ax]<p[b][ax];});
        int left=makekd(t,l,m,v);
        int right=makekd(t,m,r,v);
        nodes[v][2]=left;nodes[v][10]=right;
    }
    return v;
}
void makekd(int t) {
    int m=circle[t].size();
    perm[t].resize(m); iota(perm[t].begin(),perm[t].end(),0);
    available[t].assign(m,1);
    parentLeaf[t].resize(m);
    color[t].assign(m,-1);
    if(m) makekd(t,0,m,-1);
}
inline bool overlaps(int x,int y,int r,const array<int,3> &p) {
    L dx=p[0]-x,dy=p[1]-y,rr=p[2]+r;
    return dx*dx+dy*dy<=rr*rr;
}
int search(int t,int x,int y,int r,int omit,int v=0) {
    const auto &node=kd[t][v];
    if(!node[4] || node[9]==omit) return -1;
    L dx=max(0,max(node[5]-x,x-node[7])), dy=max(0,max(node[6]-y,y-node[8]));
    if(dx*dx+dy*dy>L(r)*r) return -1;
    if(node[2]>=0) {
        int a=search(t,x,y,r,omit,node[2]);
        return a>=0?a:search(t,x,y,r,omit,node[10]);
    }
    for(int i=node[0];i<node[1];++i) {
        int id=perm[t][i];
        if(available[t][id] && color[t][id]!=omit && overlaps(x,y,r,circle[t][id])) return id;
    }
    return -1;
}
void remove_circle(int t,int id) {
    available[t][id]=0;
    for(int p=parentLeaf[t][id];p>=0;p=kd[t][p][3]) --kd[t][p][4];
}
void reset(int t) {
    fill(available[t].begin(),available[t].end(),1);
    for(int i=int(kd[t].size())-1;i>=0;--i) {
        auto &a=kd[t][i];
        a[4]=a[1]-a[0];
        if(a[2]>=0) {
            int b=kd[t][a[2]][9], c=kd[t][a[10]][9];
            a[9]=b==c?b:-1;
        } else {
            int v=color[t][perm[t][a[0]]];
            for(int j=a[0]+1;j<a[1];++j) if(color[t][perm[t][j]]!=v) {v=-1;break;}
            a[9]=v;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);cin.tie(nullptr);
    int n,m,k;cin>>n>>m>>k;
    circle[0].resize(n);
    circle[1].resize(m);
    for(auto &[x,y,r]:circle[0]) cin>>x>>y>>r;
    for(auto &[x,y,r]:circle[1]) {cin>>x>>y>>r;r*=k;}
    if(n==1) {cout<<"0\n";return 0;}
    if(!m) {
        if(n>2) cout<<"impossible\n";
        else {
            auto [x,y,r]=circle[0][0]; auto [xx,yy,rr]=circle[0][1];
            cout<<fixed<<setprecision(10)<<hypot(double(x-xx),double(y-yy))-r-rr+200<<'\n';
        }
        return 0;
    }
    makekd(0);makekd(1);
    belongs.resize(m);
    owns.resize(n);
    for(int i=0;i<m;++i) {
        auto [x,y,r]=circle[1][i];
        int p=search(0,x,y,0,-2);
        belongs[i]=p; owns[p].push_back(i);
    }

    vector<int> finish;
    vector<pair<int,int>> st;
    for(int p=0;p<n;++p) if(available[0][p]) {
        remove_circle(0,p);
        st.emplace_back(p,0);
        while(!st.empty()) {
            auto &[v,i]=st.back();
            if(i==(int)owns[v].size()) {
                finish.push_back(v); st.pop_back();continue;
            }
            auto [x,y,r]=circle[1][owns[v][i]];
            int w=search(0,x,y,r,-2);
            if(w<0) ++i;
            else {remove_circle(0,w);st.emplace_back(w,0);}
        }
    }
    vector<int> comp(n,-1), queue;
    int comps=0;
    auto join = [&](int v) {
        comp[v]=comps;
        for(int p:owns[v]) remove_circle(1,p);
        queue.push_back(v);
    };
    reverse(finish.begin(),finish.end());
    for(int v:finish) if(comp[v]<0) {
        queue.clear();
        join(v);
        for(size_t i=0;i<queue.size();++i) {
            auto [x,y,r]=circle[0][queue[i]];
            int p;
            while((p=search(1,x,y,r,-2))>=0) join(belongs[p]);
        }
        ++comps;
    }
    if(comps==1) {cout<<"0\n";return 0;}

    color[0]=comp;
    for(int i=0;i<m;++i) color[1][i]=comp[belongs[i]];
    reset(0);reset(1);
    vector<unsigned char> flags(comps);
    for(int i=0;i<m;++i) {
        int c=color[1][i];
        if(flags[c]&1) continue;
        auto [x,y,r]=circle[1][i];
        if(search(0,x,y,r,c)>=0) flags[c]|=1;
    }
    for(int i=0;i<n;++i) {
        int c=comp[i];
        if(flags[c]&2) continue;
        auto [x,y,r]=circle[0][i];
        if(search(1,x,y,r,c)>=0) flags[c]|=2;
    }
    vector<int> ends;
    for(int c=0;c<comps;++c) if(flags[c]!=3) ends.push_back(c);
    if(ends.size()!=2) {cout<<"impossible\n";return 0;}

    vector<array<int,3>> a,b;
    for(int i=0;i<n;++i) {
        if(comp[i]==ends[0]) a.push_back(circle[0][i]);
        if(comp[i]==ends[1]) b.push_back(circle[0][i]);
    }
    double best=1e20;
    for(auto [x,y,r]:a) for(auto [xx,yy,rr]:b) {
        L dx=x-xx,dy=y-yy;
        double bound=best+r+rr,d=dx*dx+dy*dy;
        if(d<bound*bound) best=sqrt(d)-r-rr;
    }
    cout<<fixed<<setprecision(10)<<best+200<<'\n';
}
