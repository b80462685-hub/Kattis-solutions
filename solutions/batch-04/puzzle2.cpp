#include <bits/stdc++.h>
using namespace std;
using Z=__int128;
using I=int64_t;
using U=__uint128_t;
using P=array<int,2>;
using F=long double;
using X=tuple<Z,Z,I,F,F>;
I r2,ri;
F riF;
int sign(Z x){return (x>0)-(x<0);}
X num(Z a,Z b=0,I d=1){
    if(d<0)a=-a,b=-b,d=-d;
    if(ri&&b){a=a*ri+b;b=0;d*=ri;}
    F u=F(a)/d,v=F(b)*riF/d;
    return {a,b,d,u+v,(abs(u)+abs(v))*(16*numeric_limits<F>::epsilon())};
}
constexpr F EPSF=16*numeric_limits<F>::epsilon();
F vf(const X& x){return get<3>(x);}
X mul(const X& x,I k){return {get<0>(x)*k,get<1>(x)*k,get<2>(x),vf(x)*k,(get<4>(x)+abs(vf(x))*EPSF)*abs(k)};}
X divi(const X& x,I k){
    Z a=get<0>(x),b=get<1>(x);I d=get<2>(x)*k;
    if(d<0)a=-a,b=-b,d=-d;
    return {a,b,d,vf(x)/k,(get<4>(x)+abs(vf(x))*EPSF)/abs(k)};
}
X adds(const X& x,const X& y,int s=1){
    I a=get<2>(x),b=get<2>(y);
    F f=vf(x)+s*vf(y),e=get<4>(x)+get<4>(y)+(abs(vf(x))+abs(vf(y)))*EPSF;
    if(a==b)return {get<0>(x)+s*get<0>(y),get<1>(x)+s*get<1>(y),a,f,e};
    if(a==1)return {get<0>(x)*b+s*get<0>(y),get<1>(x)*b+s*get<1>(y),b,f,e};
    if(b==1)return {get<0>(x)+s*get<0>(y)*a,get<1>(x)+s*get<1>(y)*a,a,f,e};
    I g=gcd(a,b),u=b/g,v=a/g;
    return {get<0>(x)*u+s*get<0>(y)*v,get<1>(x)*u+s*get<1>(y)*v,a*u,f,e};
}
array<uint64_t,5> sqr(Z v,uint64_t m){
    U a=v<0?U(-v):U(v);
    uint64_t x[2]={uint64_t(a),uint64_t(a>>64)};
    array<uint64_t,5> z{};
    for(int i=0;i<2;++i){
        U c=0;
        for(int j=0;j<2;++j){
            U w=U(x[i])*x[j]+z[i+j]+c;
            z[i+j]=uint64_t(w);c=w>>64;
        }
        z[i+2]=uint64_t(c);
    }
    U c=0;
    for(int i=0;i<4;++i){
        U w=U(z[i])*m+c;z[i]=uint64_t(w);c=w>>64;
    }
    z[4]=uint64_t(c);
    return z;
}
int cmp(const X& x,const X& y){
    F d=vf(x)-vf(y),e=get<4>(x)+get<4>(y);
    if(d>e)return 1;if(d<-e)return -1;
    I ux=get<2>(x),uy=get<2>(y);
    Z a=get<0>(x)*uy-get<0>(y)*ux,b=get<1>(x)*uy-get<1>(y)*ux;
    int sa=sign(a),sb=sign(b);
    if(!sa||!sb||sa==sb)return sa?sa:sb;
    auto lhs=sqr(a,r2),rhs=sqr(b,1);
    for(int i=4;i>=0;--i)if(lhs[i]!=rhs[i])return lhs[i]>rhs[i]?sa:sb;
    return 0;
}
const X& mn(const X&a,const X&b){return cmp(a,b)<=0?a:b;}
const X& mx(const X&a,const X&b){return cmp(a,b)>=0?a:b;}
P zero{0,0};
int pol(P a,P b){return a[0]*b[1]-a[1]*b[0];}
int dot(P a,P b){return a[0]*b[0]+a[1]*b[1];}
P sub(P a,P b){return {a[0]-b[0],a[1]-b[1]};}
P prim(P a){int g=gcd(abs(a[0]),abs(a[1]));return {a[0]/g,a[1]/g};}
P neg(P a){return {-a[0],-a[1]};}
vector<P> p[2],edge[2];
vector<F> len[2];
int ns[2];
using Trap=array<int,4>; // low y, high y, left edge index, right edge index
vector<P> axs[2];
map<P,int> ids[2];
vector<vector<int>> axx[2],axy[2];
vector<vector<Trap>> trape[2];
vector<int> built[2];
int axis(int side,P d){
    auto [it,neww]=ids[side].try_emplace(d,axs[side].size());
    if(!neww)return it->second;
    axs[side].push_back(d); built[side].push_back(0);
    vector<int> x,y;
    for(P v:p[side])x.push_back(dot(d,v)),y.push_back(pol(d,v));
    x.push_back(x[0]);y.push_back(y[0]);axx[side].push_back(move(x));axy[side].push_back(move(y));trape[side].emplace_back();
    return it->second;
}
void build(int side,int i){
    if(built[side][i])return;
    built[side][i]=1;
    auto& x=axx[side][i];auto& y=axy[side][i];auto vals=y;
    sort(vals.begin(),vals.end());vals.erase(unique(vals.begin(),vals.end()),vals.end());
    int last[52][52]={};auto &t=trape[side][i];
    for(int q=0;q+1<int(vals.size());++q){
        int l=vals[q],h=vals[q+1];
        pair<F,int> order[52];int n=0;
        for(int j=0;j<ns[side];++j)if(min(y[j],y[j+1])<=l&&max(y[j],y[j+1])>=h)
            order[n++]={x[j]+(F(l+h)*0.5L-y[j])*F(x[j+1]-x[j])/(y[j+1]-y[j]),j};
        sort(order,order+n);
        for(int j=0;j+1<n;j+=2){
            int a=order[j].second,b=order[j+1].second,k=last[a][b]-1;
            if(k>=0&&t[k][1]==l)t[k][1]=h;
            else{t.push_back({l,h,a,b});last[a][b]=t.size();}
        }
    }
}
using E=pair<X,int>;
using R=pair<X,X>;
using Line=tuple<int,int,I,X,vector<E>,vector<X>,vector<F>,vector<int>,F,vector<R>,bool,vector<X>>;
//               Aaxis Baxis scale   y   raw events     x       height   slope  maxima forbid known
vector<Line> lines;
F best;
X project(int side,I gamma,int z){return side==0?num(z):num(0,gamma*z);}
X at(int side,int ax,I gamma,int e,const X& y){
    auto& x=axx[side][ax];auto& v=axy[side][ax];
    X w=adds(y,project(side,gamma,v[e]),-1);
    return adds(project(side,gamma,x[e]),divi(mul(w,x[e+1]-x[e]),v[e+1]-v[e]));
}
int slopeCmp(int A,int ae,int B,int be){
    auto& x=axx[0][A];auto& y=axy[0][A];auto& u=axx[1][B];auto& v=axy[1][B];
    int a=x[ae+1]-x[ae],b=y[ae+1]-y[ae],c=u[be+1]-u[be],d=v[be+1]-v[be];
    if(b<0)a=-a,b=-b;if(d<0)c=-c,d=-d;
    return sign(I(a)*d-I(c)*b);
}
void obstacle(Line& L){
    auto &[ai,bi,g,ty,ev,x,f,ds,ub,ob,ready,he]=L;
    if(ready)return;
    ready=true;
    build(0,ai);build(1,bi);
    const auto& tr0=trape[0][ai];const auto& tr1=trape[1][bi];
    vector<R> aa,bb;
    for(const auto&a:tr0)aa.emplace_back(num(a[0]),num(a[1]));
    for(const auto&b:tr1)bb.emplace_back(adds(ty,project(1,g,b[0])),adds(ty,project(1,g,b[1])));
    for(int i=0;i<int(tr0.size());++i)for(int j=0;j<int(tr1.size());++j){
        const auto&a=tr0[i];const auto&b=tr1[j];
        const auto&[a0,a1]=aa[i];const auto&[b0,b1]=bb[j];
        if(cmp(a1,b0)<=0)break;
        if(cmp(b1,a0)<=0)continue;
        X lo=mx(a0,b0),hi=mn(a1,b1);
        const X &y1=slopeCmp(ai,a[2],bi,b[3])>=0?lo:hi;
        X left=adds(at(0,ai,g,a[2],y1),at(1,bi,g,b[3],adds(y1,ty,-1)),-1);
        if(cmp(left,x.back())>=0)continue;
        const X &y2=slopeCmp(ai,a[3],bi,b[2])>=0?hi:lo;
        X right=adds(at(0,ai,g,a[3],y2),at(1,bi,g,b[2],adds(y2,ty,-1)),-1);
        if(cmp(right,x.front())<=0)continue;
        ob.emplace_back(left,right);
    }
    sort(ob.begin(),ob.end(),[](const R&a,const R&b){return cmp(a.first,b.first)<0;});
    int j=0;
    for(int i=0;i<int(ob.size());++i){
        if(j && cmp(ob[i].first,ob[j-1].second)<0){
            if(cmp(ob[i].second,ob[j-1].second)>0)ob[j-1].second=ob[i].second;
        }else{if(i!=j)ob[j]=ob[i];++j;}
    }
    ob.resize(j);
}
bool legal(Line& l,const X& t){
    obstacle(l);auto& ob=get<9>(l);
    auto it=lower_bound(ob.begin(),ob.end(),t,[](const R&a,const X&b){return cmp(a.first,b)<0;});
    return it==ob.begin()||cmp(t,prev(it)->second)>=0;
}
F value(const Line& L,const X&t){
    auto& x=get<5>(L);auto& f=get<6>(L);auto& d=get<7>(L);
    if(cmp(t,x.front())<=0||cmp(t,x.back())>=0)return 0;
    int i=int(upper_bound(x.begin(),x.end(),t,[](const X&a,const X&b){return cmp(a,b)<0;})-x.begin())-1;
    return max(0.L,f[i]+d[i]*(vf(t)-vf(x[i])));
}
F lowerScore(const Line& L,const X& t,F scale){
    const auto& x=get<5>(L);
    if(cmp(t,x.front())<=0||cmp(t,x.back())>=0)return 0;
    int i=int(upper_bound(x.begin(),x.end(),t,[](const X&a,const X&b){return cmp(a,b)<0;})-x.begin())-1;
    X z=adds(get<11>(L)[i],mul(adds(t,x[i],-1),get<7>(L)[i]));
    return max(0.L,(vf(z)-get<4>(z))*scale*(1-EPSF));
}
void profile(Line& L){
    auto& ev=get<4>(L);auto& x=get<5>(L);auto& f=get<6>(L);auto& d=get<7>(L);auto& ub=get<8>(L);
    sort(ev.begin(),ev.end(),[](const E&a,const E&b){return cmp(a.first,b.first)<0;});
    int slope=0;X h=num(0);auto& he=get<11>(L);
    for(int l=0,r;l<int(ev.size());l=r){
        if(l)h=adds(h,mul(adds(ev[l].first,x.back(),-1),slope));
        x.push_back(ev[l].first);f.push_back(vf(h));he.push_back(h);
        ub=max(ub,vf(h)+get<4>(h));
        r=l;
        while(r<int(ev.size())&&cmp(ev[l].first,ev[r].first)==0)slope+=ev[r++].second;
        d.push_back(slope);
    }
    f.front()=f.back()=0;
}
// Disk center (x / d,y / d) and radius r / 4. Membership
// and containment below are certified with integer inequalities.
vector<array<int,4>> disk[2];
void disks(int side){
    auto& G=p[side];int n=G.size(),u=0,v=0;
    for(P p:G)u+=p[0],v+=p[1];
    for(auto pr: {array<int,3>{0,0,1},{u,v,n},{u-4*n,v,n},{u+4*n,v,n},{u,v-4*n,n},{u,v+4*n,n}}){
        auto[x,y,d]=pr;bool in=false;F r=1e50L;
        vector<pair<Z,Z>> ds;
        for(int i=0;i<n;++i){
            auto a=G[i],b=G[(i+1)%n];
            I dx=b[0]-a[0],dy=b[1]-a[1],xx=x-d*a[0],yy=y-d*a[1];
            I cross=dx*yy-dy*xx,h=dx*dx+dy*dy,t=dx*xx+dy*yy;
            if((d*a[1]>y)!=(d*b[1]>y))in^=((cross>0 && dy>0)||(cross<0 && dy<0));
            I num=t<=0?xx*xx+yy*yy:t>=d*h?(xx-d*dx)*(xx-d*dx)+(yy-d*dy)*(yy-d*dy):cross*cross;
            I den=I(d)*d*((t<=0||t>=d*h)?1:h);
            ds.emplace_back(num,den);r=min(r,sqrtl(F(num)/den));
        }
        if(!in || r<=2)continue;
        int R=int(r*4);
        while(R && any_of(ds.begin(),ds.end(),[&](auto q){return q.first*16<=q.second*R*R;}))--R;
        if(R>0)disk[side].push_back({x,y,d,R});
    }
    sort(disk[side].begin(),disk[side].end(),[](auto a,auto b){return a[3]>b[3];});
    if(disk[side].size()>3)disk[side].resize(3);
}
bool domain(const Line& L,F f,X& lo,X& hi){
    auto& vx=get<5>(L);auto& hy=get<11>(L);auto& sl=get<7>(L);
    // Rational conservative threshold below the incumbent's local score.
    X target=num(max(0.L,floorl((best/f-1e-6L)*10000)),0,10000);
    bool got=false;
    for(int i=0;i+1<int(vx.size());++i){
        const X &a=hy[i],&b=hy[i+1];
        if(cmp(a,target)<=0&&cmp(b,target)<=0)continue;
        X x=vx[i],y=vx[i+1];
        if(cmp(a,target)<0)x=adds(x,divi(adds(target,a,-1),sl[i]));
        if(cmp(b,target)<0)y=adds(vx[i],divi(adds(target,a,-1),sl[i]));
        if(!got)lo=x,got=true;
        hi=y;
    }
    return got;
}
bool certBlocked(const Line& L,const X& lo,const X& hi){
    if(disk[0].empty()||disk[1].empty())return false;
    X ty=get<3>(L);P d=axs[0][get<0>(L)],e=axs[1][get<1>(L)];I g=get<2>(L);
    for(auto[a,b,k,r]:disk[0])for(auto[c,h,j,s]:disk[1]){
        X ox=adds(num(a*d[0]+b*d[1],0,k),num(0,I(c*e[0]+h*e[1])*g,j),-1);
        X oy=adds(num(b*d[0]-a*d[1],0,k),num(0,I(h*e[0]-c*e[1])*g,j),-1);
        X dx1=adds(lo,ox,-1),dx2=adds(hi,ox,-1),dy=adds(ty,oy,-1);
        F xx=max(abs(vf(dx1))+get<4>(dx1),abs(vf(dx2))+get<4>(dx2)),yy=abs(vf(dy))+get<4>(dy);
        F rad2=I(r+s)*(r+s)*dot(d,d)*(1.L/16);
        if((xx*xx+yy*yy)*(1+EPSF)<rad2)return true;
    }
    return false;
}
// Quick one-sided proof that the entire potentially improving interval
// is blocked. Shrink every floating interval well beyond its error bound.
bool coverFast(const Line& L,const X& x0,const X& x1){
    int ai=get<0>(L),bi=get<1>(L);I g=get<2>(L);
    double lo=vf(x0)-get<4>(x0)-0.001L,hi=vf(x1)+get<4>(x1)+0.001L;
    build(0,ai);build(1,bi);
    auto numeric=[&](int side,int j,double scale,double off){
        vector<array<double,6>> out;
        auto& xv=axx[side][j];auto& yv=axy[side][j];
        for(auto t:trape[side][j]){
            int l=t[2],r=t[3];
            double p1=double(xv[l+1]-xv[l])/(yv[l+1]-yv[l]),p2=double(xv[r+1]-xv[r])/(yv[r+1]-yv[r]);
            double b1=xv[l]*scale-(yv[l]*scale+off)*p1,b2=xv[r]*scale-(yv[r]*scale+off)*p2;
            out.push_back({t[0]*scale+off,t[1]*scale+off,p1,b1,p2,b2});
        }
        return out;
    };
    auto A=numeric(0,ai,1,0),B=numeric(1,bi,g*riF,vf(get<3>(L)));
    double fac=64/(hi-lo);
    uint64_t covered=0;
    for(const auto&a:A)for(const auto&b:B){
        double yl=max(a[0],b[0]),yh=min(a[1],b[1]);
        if(b[0]>=a[1])break;
        if(yh-yl<=1e-7)continue;
        double l=a[2]-b[4],r=a[4]-b[2];
        double u=l*(l<0?yh:yl)+a[3]-b[5]+0.001;
        if(u>=hi)continue;
        double v=r*(r<0?yl:yh)+a[5]-b[3]-0.001;
        if(v<=lo||v<=u)continue;
        if(u<=lo&&v>=hi)return true;
        int from=u<=lo?0:int((u-lo)*fac)+1,to=v>=hi?64:int((v-lo)*fac);
        if(from>=to)continue;
        covered|=(-1ull<<from)&(-1ull>>(64-to));
        if(covered==uint64_t(-1))return true;
    }
    return false;
}
F norm(P d){return sqrtl(F(dot(d,d)));}
void optimize(P rot,const vector<pair<int,int>>& e){
    int u=rot[0],v=rot[1];
    r2=I(u)*u+I(v)*v;ri=llround(sqrtl(F(r2)));if(ri*ri!=r2)ri=0;
    riF=1/sqrtl(F(r2));lines.clear();
    using Key=tuple<int,I,I>;
    map<Key,int> groups;
    for(auto[i,j]:e){
        P da=edge[0][i],db=neg(edge[1][j]);
        if(da<zero)da=neg(da),db=neg(db);
        int ai=axis(0,da),bi=axis(1,db);
        I g=db[0]?(I(u)*da[0]+I(v)*da[1])/db[0]:(I(u)*da[1]-I(v)*da[0])/db[1];
        I ay=axy[0][ai][i],by=I(axy[1][bi][j])*g;
        Key key=ri?Key{ai,ay*ri-by,0}:Key{ai,ay,-by};
        auto[pr,yes]=groups.try_emplace(key,lines.size());
        if(yes){lines.emplace_back();auto& L=lines.back();get<0>(L)=ai;get<1>(L)=bi;get<2>(L)=g;get<3>(L)=num(ay,-by);}
        auto& z=get<4>(lines[pr->second]);
        auto& a=axx[0][ai];auto& b=axx[1][bi];
        I la=min(a[i],a[i+1]),ra=max(a[i],a[i+1]),lb=min(b[j],b[j+1])*g,rb=max(b[j],b[j+1])*g;
        z.emplace_back(num(la,-rb),1);z.emplace_back(num(la,-lb),-1);
        z.emplace_back(num(ra,-rb),-1);z.emplace_back(num(ra,-lb),1);
    }
    vector<vector<int>> dirs;
    map<int,int> did;
    vector<F> fac(lines.size());
    for(int i=0;i<int(lines.size());++i){
        auto& l=lines[i];profile(l);
        int a=get<0>(l);fac[i]=1/norm(axs[0][a]);
        auto[it,f]=did.try_emplace(a,dirs.size());
        if(f)dirs.emplace_back();
        dirs[it->second].push_back(i);
    }
    vector<int> ind(lines.size());iota(ind.begin(),ind.end(),0);
    sort(ind.begin(),ind.end(),[&](int i,int j){return get<8>(lines[i])*fac[i]>get<8>(lines[j])*fac[j];});
    for(int i:ind){
        auto& l=lines[i];auto& x=get<5>(l);auto& f=get<6>(l);
        if(get<8>(l)*fac[i]<=best+1e-10L)break;
        X lo,hi;
        if(!domain(l,fac[i],lo,hi)||certBlocked(l,lo,hi)||coverFast(l,lo,hi))continue;
        for(int j=1;j+1<int(x.size());++j)if(f[j]*fac[i]>best+1e-10L&&legal(l,x[j]))
            best=max(best,lowerScore(l,x[j],fac[i]));
        if(get<8>(l)*fac[i]<=best+1e-10L)continue;
        obstacle(l);
        for(auto& [a,b]:get<9>(l))best=max({best,lowerScore(l,a,fac[i]),lowerScore(l,b,fac[i])});
    }
    if(dirs.size()<2)return;
    vector<F> upper(dirs.size());F sum=0;
    for(int i=0;i<int(dirs.size());++i){
        for(int j:dirs[i])upper[i]=max(upper[i],get<8>(lines[j])*fac[j]);
        sum+=upper[i];
        sort(dirs[i].begin(),dirs[i].end(),[](int j,int k){return cmp(get<3>(lines[j]),get<3>(lines[k]))<0;});
    }
    if(sum<=best+1e-10L)return;
    for(int a=0;a<int(dirs.size());++a)for(int b=a+1;b<int(dirs.size());++b){
        P da=axs[0][get<0>(lines[dirs[a][0]])],db=axs[0][get<0>(lines[dirs[b][0]])];
        int delta=pol(da,db);F rest=sum-upper[a]-upper[b];
        for(int i:dirs[a])for(int j:dirs[b]){
            auto&A=lines[i];auto&B=lines[j];
            if(get<8>(A)*fac[i]+get<8>(B)*fac[j]+rest<=best+1e-10L)continue;
            const X&T=get<3>(A),&U=get<3>(B);
            X wx=divi(adds(mul(T,db[0]),mul(U,da[0]),-1),delta);
            X wy=divi(adds(mul(T,db[1]),mul(U,da[1]),-1),delta);
            X ta=adds(mul(wx,da[0]),mul(wy,da[1])),tb=adds(mul(wx,db[0]),mul(wy,db[1]));
            F va=value(A,ta)*fac[i],vb=value(B,tb)*fac[j],z=va+vb;
            if(va<1e-10L||vb<1e-10L||z+rest<=best+1e-10L)continue;
            F verified=lowerScore(A,ta,fac[i])+lowerScore(B,tb,fac[j]);
            for(int c=0;c<int(dirs.size());++c)if(c!=a&&c!=b){
                P d=axs[0][get<0>(lines[dirs[c][0]])];
                X eq=adds(mul(wy,d[0]),mul(wx,d[1]),-1);
                auto it=lower_bound(dirs[c].begin(),dirs[c].end(),eq,[](int j,const X&x){return cmp(get<3>(lines[j]),x)<0;});
                if(it!=dirs[c].end()&&cmp(get<3>(lines[*it]),eq)==0){
                    X t=adds(mul(wx,d[0]),mul(wy,d[1]));
                    z+=value(lines[*it],t)*fac[*it];verified+=lowerScore(lines[*it],t,fac[*it]);
                }
            }
            if(verified>best+1e-10L&&legal(A,ta))best=max(best,verified*(1-EPSF));
        }
    }
}
int main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    for(int u=0;u<2;++u){
        if(!(cin>>ns[u]))return 0;
        p[u].resize(ns[u]);for(auto& x:p[u])cin>>x[0]>>x[1];
        disks(u);
        for(int i=0;i<ns[u];++i){
            P d=sub(p[u][(i+1)%ns[u]],p[u][i]);edge[u].push_back(prim(d));len[u].push_back(norm(d));
        }
    }
    map<P,vector<pair<int,int>>> rot;
    for(int i=0;i<ns[0];++i)for(int j=0;j<ns[1];++j){
        P a=edge[0][i],b=edge[1][j];P r=prim(P{-dot(a,b),pol(a,b)});
        rot[r].emplace_back(i,j);
    }
    vector<pair<F,P>> order;
    for(auto&[r,e]:rot){
        F ub=0;for(auto[i,j]:e)ub+=min(len[0][i],len[1][j]);
        order.emplace_back(ub,r);
    }
    sort(order.rbegin(),order.rend());
    for(auto[ub,r]:order){if(ub<=best+1e-10L)break;optimize(r,rot[r]);}
    cout<<fixed<<setprecision(12)<<best<<'\n';
}
