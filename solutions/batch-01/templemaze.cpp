#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int w = n+2, sz = w*w, start=0, finish=0;
    vector<char> a(sz, '#');
    int gates = 0, keys = 0;
    for (int i=1;i<=n;++i) {
        string row; cin >> row;
        for (int j=1;j<=n;++j) {
            char c = a[i*w+j] = row[j-1];
            if (c=='@') start=i*w+j;
            else if (c=='$') finish=i*w+j;
            else if ('A'<=c && c<='J') gates |= 1<<(c-'A');
            else if ('a'<=c && c<='j') keys |= 1<<(c-'a');
        }
    }
    int rune[10]={}, m=0;
    for (int i=0;i<10;++i) if ((gates&keys)>>i&1) rune[i]=1<<m++;
    vector<unsigned short> need(sz), gain(sz);
    for (int i=0;i<sz;++i) {
        char c=a[i];
        if (c=='#') need[i]=1024;
        else if ('A'<=c && c<='J') need[i]=rune[c-'A']?rune[c-'A']:1024;
        else if ('a'<=c && c<='j') gain[i]=rune[c-'a'];
    }
    int steps[]={-1,1,-w,w};
    vector<int> h(sz,-1), queue;
    queue.reserve(sz);
    queue.push_back(finish);
    h[finish]=0;
    for (size_t t=0;t<queue.size();++t) {
        int p=queue[t];
        for (int d:steps) {
            int v=p+d;
            if (need[v]<1024 && h[v]<0) h[v]=h[p]+1, queue.push_back(v);
        }
    }
    if (h[start]<0) { cout<<"IMPOSSIBLE\n"; return 0; }

    vector<unsigned> accessed(sz);
    vector<int> door[10];
    queue.clear(); queue.push_back(start); accessed[start]=1;
    int accessible=0;
    for (size_t t=0;t<queue.size();++t) {
        int p=queue[t], got=gain[p]&~accessible;
        if (got) {
            accessible|=got;
            auto &hold=door[__builtin_ctz(got)];
            queue.insert(queue.end(),hold.begin(),hold.end());
        }
        for (int d:steps) {
            int v=p+d;
            if (!accessed[v] && h[v]>=0) {
                accessed[v]=1;
                if (need[v]&~accessible) door[__builtin_ctz(need[v])].push_back(v);
                else queue.push_back(v);
            }
        }
        if (p==finish) break;
    }
    if (find(queue.begin(),queue.end(),finish)==queue.end()) {
        cout<<"IMPOSSIBLE\n"; return 0;
    }
    auto without = [&](int locks) {
        vector<int> dd(sz,-1);
        queue.clear();
        queue.push_back(finish);
        dd[finish]=0;
        for(size_t t=0;t<queue.size();++t) {
            int p=queue[t];
            if(p==start) return dd[p];
            for(int d:steps) {
                int v=p+d;
                if (dd[v]<0 && h[v]>=0 && !(need[v]&locks)) {
                    dd[v]=dd[p]+1;
                    queue.push_back(v);
                }
            }
        }
        return INT_MAX;
    };
    int optimistic=h[start];
    int locked=without((1<<m)-1);
    if(locked==optimistic) {cout<<locked<<'\n';return 0;}
    vector<pair<int,int>> weight;
    for(int i=0;i<m;++i) weight.emplace_back(without(1<<i),1<<i);
    sort(weight.rbegin(),weight.rend());
    int track=0, nt=0;
    for(auto [dist,k]:weight) if (dist>optimistic && nt<5) track|=k,++nt;
    if (nt==0) for(auto [dist,k]:weight) if(nt<3) track|=k,++nt;

    int project[1024]={};
    for(int s=1;s<(1<<m);++s) {
        int b=s&-s;
        project[s]=project[s-b] | ((track&b) ? 1<<__builtin_popcount(track&(b-1)) : 0);
    }
    vector<int> dist;
    if(track) {
        dist.assign((1<<nt)*sz,-1);
        vector<unsigned short> kg(sz), kl(sz);
        for(int p=0;p<sz;++p) if(h[p]>=0) {
            kg[p]=project[gain[p]];
            kl[p]=project[need[p]];
        }
        queue.clear();
        for(int k=0;k<(1<<nt);++k) {
            int t=k*sz+finish;
            dist[t]=0; queue.push_back(t);
        }
        for(size_t t=0;t<queue.size();++t) {
            int s=queue[t], k=s/sz, p=s-k*sz, kgp=kg[p], dn=dist[s]+1;
            for(int d:steps) {
                int v=p+d, j=s+d;
                if(h[v]<0) continue;
                int must=kg[v]|kl[v];
                if(must&~k) continue;
                if(dist[j]<0) dist[j]=dn,queue.push_back(j);
                if(kgp && !(must&kgp)) {
                    j-=kgp*sz;
                    if(dist[j]<0) dist[j]=dn,queue.push_back(j);
                }
            }
        }
    }

    // Mandatory runes give a second relaxed problem: with all gates opened,
    // find the shortest walk through one lever of each still-missing rune.
    vector<int> locations;
    int mandatory=0;
    for (auto [closed,rune]:weight) if (closed==INT_MAX) {
        vector<int> v;
        for(int p=0;p<sz;++p) if(h[p]>=0 && gain[p]==rune) v.push_back(p);
        if(v.size() && locations.size()+v.size()<=24) {
            mandatory|=rune;
            locations.insert(locations.end(),v.begin(),v.end());
        }
    }
    int tspProject[1024]={};
    for(int s=1;s<(1<<m);++s) {
        int b=s&-s;
        tspProject[s]=tspProject[s-b] | ((mandatory&b) ? 1<<__builtin_popcount(mandatory&(b-1)) : 0);
    }
    int landmarks=locations.size();
    vector<int> kd(landmarks*sz,-1), own(landmarks);
    for(int i=0;i<landmarks;++i) {
        int root=locations[i], *dd=kd.data()+i*sz;
        own[i]=tspProject[gain[root]];
        queue.clear();
        queue.push_back(root);
        dd[root]=0;
        for(size_t t=0;t<queue.size();++t) {
            int p=queue[t];
            for(int d:steps) {
                int v=p+d;
                if (dd[v]<0 && h[v]>=0) {
                    dd[v]=dd[p]+1;
                    queue.push_back(v);
                }
            }
        }
    }
    int allMandatory=(1<<__builtin_popcount(mandatory))-1;
    vector<int> tail((allMandatory+1)*landmarks);
    for(int r=0;r<=allMandatory;++r) for(int i=0;i<landmarks;++i) {
        int need=r&~own[i];
        int ans=h[locations[i]];
        if(need) {
            ans=INT_MAX;
            for(int j=0;j<landmarks;++j) if(need&own[j])
                ans=min(ans,kd[i*sz+locations[j]]+tail[need*landmarks+j]);
        }
        tail[r*landmarks+i]=ans;
    }
    vector<unsigned> choices(allMandatory+1);
    for(int s=1;s<=allMandatory;++s) for(int i=0;i<landmarks;++i)
        if(s&own[i]) choices[s]|=1u<<i;
    // Distances in a relaxed maze (abstracted runes are permanently open)
    // are 1-Lipschitz across every legal state transition; the reverse move
    // remains legal with the possibly greater key set. Parity is fixed.
    auto heuristic = [&](int p,int mask) {
        int guess=track?dist[project[mask]*sz+p]:h[p];
        int missing=allMandatory^tspProject[mask];
        unsigned u=choices[missing];
        if(u) {
            int via=INT_MAX;
            const int *to=tail.data()+missing*landmarks;
            do {
                int i=__builtin_ctz(u);
                via=min(via,kd[i*sz+p]+to[i]);
                u&=u-1;
            } while(u);
            guess=max(guess,via);
        }
        return guess;
    };
    int base=heuristic(start,0);
    if(locked==base) {cout<<locked<<'\n';return 0;}
    int bwords=(sz+63)>>6;
    vector<uint64_t> seen((1<<m)*bwords);
    vector<int> now{start}, later;
    vector<unsigned short> combined(sz), last(sz);
    vector<int> lastg(sz);
    for (int k=0;!now.empty();++k) {
        if(base+2*k>=locked) {cout<<locked<<'\n';return 0;}
        do {
            int s=now.back(); now.pop_back();
            int p=s&65535, mask=s>>16;
            int hp=heuristic(p,mask), g=base+2*k-hp;
            int both=combined[p];
            if ((both&mask)==mask && last[p]==both+1 && lastg[p]<=g) continue;
            uint64_t bit=1ULL<<(p&63);
            uint64_t &word=seen[mask*bwords+(p>>6)];
            if (word&bit) continue;
            word|=bit;
            combined[p]=both|mask;
            last[p]=mask+1; lastg[p]=g;
            if (p==finish) { cout<<base+2*k<<'\n'; return 0; }
            int target=hp-1;
            for (int d:steps) {
                int v=p+d;
                if (h[v]<0 || (need[v]&~mask)) continue;
                int next=mask|gain[v];
                int merge=combined[v];
                if ((merge&next)==next && last[v]==merge+1 && lastg[v]<=g+1) continue;
                if (seen[next*bwords+(v>>6)]>>(v&63)&1) continue;
                (heuristic(v,next)==target?now:later).push_back((next<<16)|v);
            }
        } while (!now.empty());
        now.swap(later);
    }
    cout<<"IMPOSSIBLE\n";
}
