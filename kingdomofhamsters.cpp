#include <bits/stdc++.h>
using namespace std;

using ll=long long;
constexpr int N=2000;
static ll x[N],y[N];
static vector<double> ds;
static double arc[N+1],angle[N+1],f[N],g[N],h[N],b[N];
static int m,stride;

static inline double dist(int a,int c) {
    double u=x[a]-x[c],v=y[a]-y[c];
    return sqrt(u*u+v*v);
}

// Ordered convex vertices: for a <= b <= c <= d,
// d(a,c)+d(b,d) >= d(a,d)+d(b,c).
template<int dir>
static void layer(int lo,int hi,int a,int e,int start,const double *in,double *out) {
    if(lo>hi) return;
    int mid=(lo+hi)>>1, id=a;
    const double *r=ds.data()+(start+dir*mid)*stride+start;
    double best=in[a]+r[dir*a];
    int u=min(e,mid);
    for(int j=a+1;j<=u;++j) {
        double val=in[j]+r[dir*j];
        if(val>best) {best=val;id=j;}
    }
    out[mid]=best;
    layer<dir>(lo,mid-1,a,id,start,in,out);
    layer<dir>(mid+1,hi,id,e,start,in,out);
}

int main() {
    int n;
    if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n;++i) scanf("%lld%lld",x+i,y+i);
    double D=max(*max_element(x,x+n)-*min_element(x,x+n),
                 *max_element(y,y+n)-*min_element(y,y+n));
    for(int i=0;i<n;++i) {
        int j=(i+1)%n,k=(i+2)%n;
        arc[i+1]=arc[i]+dist(i,j);
        double a=x[j]-x[i],b=y[j]-y[i],c=x[k]-x[j],d=y[k]-y[j];
        angle[i+1]=angle[i]+atan2(abs(a*d-b*c),a*c+b*d);
    }
    // Compress to chords with point-to-segment error at most 0.00019*D.
    int s[N];
    for(int i=0;i<n;) {
        s[m++]=i;
        int j=i+1;
        while(j<n) {
            double t=angle[j]-angle[i];
            if(t>1.5 || (arc[j+1]-arc[i])*t>0.00076*D) break;
            ++j;
        }
        i=j;
    }
    stride=2*m;
    ds.resize(stride*stride);
    for(int i=0;i<m;++i) for(int j=i+1;j<m;++j) {
        double d=dist(s[i],s[j]);
        ds[i*stride+j]=ds[j*stride+i]=ds[(i+m)*stride+j]=ds[j*stride+i+m]=
            ds[i*stride+j+m]=ds[(j+m)*stride+i]=ds[(i+m)*stride+j+m]=ds[(j+m)*stride+i+m]=d;
    }

    int start=0;
    for(int i=0;i<n;++i) {
        while(start<m && s[start]<=i) ++start;
        int st=start%m,en=st+m-1;
        for(int j=0;j<m;++j) {
            double d=dist(i,s[(st+j<m)?st+j:st+j-m]);
            f[j]=b[m-1-j]=d;
        }
        layer<1>(0,m-1,0,m-1,st,f,g);
        layer<1>(0,m-1,0,m-1,st,g,h);
        layer<-1>(0,m-1,0,m-1,en,b,g);
        layer<-1>(0,m-1,0,m-1,en,g,f);
        double best=0;
        for(int j=0;j<m;++j) best=max(best,h[j]+f[m-1-j]);
        printf("%.8f\n",best);
    }
}
