#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
using P=array<int,2>;
constexpr int M=3012, S=1<<27, W=10;
static P p[M],extra[10];
static double rt[10001];
static U a[M],b[M];
static int h[1<<W],hs[1<<W];
static U packed[1<<W];
int direction(int &x,int &y) {
    int rev=y<0 || (!y&&x<0);
    if(rev){x=-x;y=-y;}
    return rev;
}
int rank0(int x,int y,int re) {
    int a=abs(x),b=abs(y),e=(x<0)^re,c=a<b;
    int z=(int)(min(a,b)*rt[max(a,b)]+0.5);
    return ((2*e+(1-2*e)*c)<<28)+(1-2*(e^c))*z;
}
// Probability that a uniformly chosen square point is to the left.
pair<double,double> fraction(int dx,int dy,int x,int y,int n) {
    int u=dy*n,v=abs(dx)*n, t=dy*x+abs(dx)*(dx>0?n-y:y);
    if(u<v)swap(u,v);
    if(t<=v && v)return {(double)t*t,(2.0*u)*v};
    if(t<=u)return {2.0*t-v,2.0*u};
    int z=u+v-t;
    double den=(2.0*u)*v;
    return {den-(double)z*z,den};
}
int main() {
    int n,m;
    if(scanf("%d%d",&n,&m)!=2)return 0;
    for(int i=0;i<m;++i)scanf("%d%d",&p[i][0],&p[i][1]);
    for(int i=1;i<=n;++i)rt[i]=(double)S/i;
    double ans=0,im=1.0/m;
    for(int i=0;i<m;++i) {
        auto [x,y]=p[i];
        int pa=0,sz=0,ep=0;
        memset(packed,0,sizeof packed);
        auto add=[&](int dx,int dy,int j,int type) {
            int re=(dy<0) || (!dy&&dx<0), key=rank0(dx,dy,re);
            a[sz++]=((U)key<<16)|(j<<2)|(type<<1)|re;
            pa+=(!re)&(!type);
            packed[key>>19]+=1+((U)!type<<16)+((U)(re&(!type))<<32);
            if(type)extra[ep++]=re?P{-dx,-dy}:P{dx,dy};
        };
        for(int j=0;j<m;++j)if(i!=j)add(p[j][0]-x,p[j][1]-y,j,0);
        add(1,0,m+ep,1);add(0,1,m+ep,1);
        for(int X:{x,x-n})for(int Y:{y,y-n}){
            add(X,-Y,m+ep,1);
            add(X,Y,m+ep,1);
        }
        int run=0;
        for(int j=0;j<1<<W;++j){hs[j]=h[j]=run;run+=packed[j]&65535;}
        for(int j=0;j<sz;++j)b[h[a[j]>>35]++]=a[j];
        auto frac=[&](int pick) {
            int dx,dy;
            if(pick>=m) {dx=extra[pick-m][0];dy=extra[pick-m][1];}
            else{dx=p[pick][0]-x;dy=p[pick][1]-y;direction(dx,dy);}
            return fraction(dx,dy,x,y,n);
        };
        for(int k=0;k<1<<W;++k){
            int l=hs[k],r=h[k];
            if(l==r)continue;
            int cb=packed[k]>>32,cf=((packed[k]>>16)&65535)-cb;
            if(r-l>1) {
                auto [num,den]=frac((b[l]&65535)>>2);
                constexpr double margin=1.0/255;
                double L=(pa+cb+1)*im+margin;
                double R=(m-pa+cf)*im-1+margin;
                if((L-ans)*den<=num&&(ans-R)*den>=num) {
                    pa+=cb-cf;
                    continue;
                }
            }
            if(r-l>18) {
                U v=b[l]>>16;
                if(!all_of(b+l+1,b+r,[&](U q){return (q>>16)==v;}))
                    sort(b+l,b+r);
            }
            else for(int j=l+1;j<r;++j) {
                U v=b[j];int z=j;
                while(z>l&&v<b[z-1]){b[z]=b[z-1];--z;}
                b[z]=v;
            }
        for(int j=l;j<r;) {
            int f=0,g=0;
            U tag=b[j]>>16;
            int pick=-1;
            do {
                U r=b[j++];
                int q=(r&65535)>>2;
                if(r&2)pick=q;
                else {
                    f+=!(r&1);g+=r&1;
                    if(q>i&&pick<0)pick=q;
                }
            }while(j<r && (b[j]>>16)==tag);
            if(pick>=0) {
                auto [num,den]=frac(pick);
                double l=(pa+g+1)*im, r=(m-pa+f)*im-1;
                if((l-ans)*den>num)ans=l-num/den;
                if((ans-r)*den<num)ans=r+num/den;
            }
            pa+=g-f;
        }
        }
    }
    printf("%.10f\n",ans);
}
