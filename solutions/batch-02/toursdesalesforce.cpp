#include <bits/stdc++.h>
using namespace std;
constexpr double INF=1e100,E=1e-9;
int rep[50],grp[50],certSeen[2500];
uint64_t certificates[10005];int numCertificates,work;
double boundLow[16][16],boundHigh[16][16],certLimit;
int d,cnt[50],points[50][8],X[400],Y[400],loc[16],n,hull,epoch,path[16],permOrd[16][16];
double G[400][400],H[50][8][8],D[16][16],W[16][16],best,pen[16];
double low[625],high[625],potential[625][16];
uint16_t seen[1<<20],treeStamp[1<<16];
double mem[1<<20],treeVal[1<<16];
bool exact[625];
int ctz(int a){return __builtin_ctz((unsigned)a);}
int cross(int a,int b,int c){
    return (X[b]-X[a])*(Y[c]-Y[a])-(Y[b]-Y[a])*(X[c]-X[a]);
}
void prep(int u,int v){
    int F[16],tmp[32],h=0;
    n=0;for(int j=0;j<cnt[u];++j)F[n++]=points[u][j];
    for(int j=0;j<cnt[v];++j)F[n++]=points[v][j];
    sort(F,F+n,[](int a,int b){return tie(X[a],Y[a])<tie(X[b],Y[b]);});
    for(int i=0;i<n;++i){int c=F[i];while(h>=2 && cross(tmp[h-2],tmp[h-1],c)<=0)--h;tmp[h++]=c;}
    int k=h;
    for(int i=n-2;i>=0;--i){int c=F[i];while(h>k && cross(tmp[h-2],tmp[h-1],c)<=0)--h;tmp[h++]=c;}
    hull=h-1;
    int x=hull;copy_n(tmp,hull,loc);
    for(int i=0;i<n;++i)if(find(loc,loc+hull,F[i])==loc+hull)loc[x++]=F[i];
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)D[i][j]=G[loc[i]][loc[j]];
}
double paths(int x){
    int m=cnt[x],N=(1<<m)-1;
    double best=INF;
    for(int s=0;s<m;++s){
        double dp[256][8];
        for(int mask=0;mask<=N;++mask)if(mask>>s&1)fill(dp[mask],dp[mask]+m,INF);
        dp[1<<s][s]=0;
        for(int mask=(1<<s);mask<=N;++mask)if(mask>>s&1){
            if(mask==N)break;
            for(int last=mask;last;last&=last-1){
                int a=ctz(last);double p=dp[mask][a];if(p>=INF)continue;
                for(int bit=N^mask;bit;bit&=bit-1){
                    int i=ctz(bit);auto &v=dp[mask|(1<<i)][i];
                    v=min(v,p+G[points[x][a]][points[x][i]]);
                }
            }
        }
        for(int i=0;i<m;++i){
            H[x][s][i]=dp[N][i];
            best=min(best,dp[N][i]+G[points[x][s]][points[x][i]]);
        }
    }
    return best;
}
double fastPair(int a,int b,bool &direct){
    double x=INF,A=0,B=0,best=INF;
    for(int i=0;i<cnt[a];++i){
        for(int j=0;j<cnt[b];++j)x=min(x,G[points[a][i]][points[b][j]]);
        for(int j=0;j<i;++j)A=max(A,G[points[a][i]][points[a][j]]);
    }
    for(int i=0;i<cnt[b];++i)for(int j=0;j<i;++j)B=max(B,G[points[b][i]][points[b][j]]);
    direct=(2*x>=A+B+E);
    for(int i=0;i<cnt[a];++i)for(int j=0;j<i;++j)
        for(int x=0;x<cnt[b];++x)for(int y=0;y<x;++y){
            int a1=points[a][i],a2=points[a][j],b1=points[b][x],b2=points[b][y];
            double v=min(G[a1][b1]+G[a2][b2],G[a1][b2]+G[a2][b1]);
            best=min(best,H[a][i][j]+H[b][x][y]+v);
        }
    return best;
}
double heur(double UB){
    for(int st=0;st<n;st+=4){
        int p[17];p[0]=p[n]=st;
        int todo=((1<<n)-1)^(1<<st);
        for(int k=1;k<n;++k){
            int u=p[k-1],v=ctz(todo);
            for(int b=todo;b;b&=b-1){int x=ctz(b);if(D[u][x]<D[u][v])v=x;}
            p[k]=v;todo^=1<<v;
        }
        bool change=true;
        while(change){
            change=false;
            for(int i=0;i<n-2 && !change;++i)for(int j=i+2;j<n;++j){
                if(!i && j==n-1)continue;
                if(D[p[i]][p[j]]+D[p[i+1]][p[j+1]]+E<D[p[i]][p[i+1]]+D[p[j]][p[j+1]]){
                    reverse(p+i+1,p+j+1);change=true;break;
                }
            }
        }
        double dd=0;for(int i=1;i<=n;++i)dd+=D[p[i-1]][p[i]];UB=min(UB,dd);
    }
    return UB;
}
double relax(int id,double bound,double UB){
    double p[16]={},f=.85;
    for(int t=0,old=0;t<21;++t){
        int deg[16]={},from[16];
        double ps=0,g[16];
        for(int i=1;i<n;++i)ps+=p[i];
        for(int i=2;i<n;++i){g[i]=D[1][i]+p[1]+p[i];from[i]=1;}
        int todo=((1<<n)-1)^3;
        double v=-2*ps;
        while(todo){
            int a=ctz(todo);
            for(int b=todo;b;b&=b-1){int i=ctz(b);if(g[i]<g[a])a=i;}
            v+=g[a];++deg[a];++deg[from[a]];
            todo^=1<<a;
            for(int b=todo;b;b&=b-1){
                int i=ctz(b);double w=D[a][i]+p[a]+p[i];
                if(w<g[i]){g[i]=w;from[i]=a;}
            }
        }
        int a=1,b=2;
        if(D[0][b]+p[b]<D[0][a]+p[a])swap(a,b);
        for(int i=3;i<n;++i){
            double w=D[0][i]+p[i];
            if(w<D[0][a]+p[a]){b=a;a=i;}
            else if(w<D[0][b]+p[b])b=i;
        }
        ++deg[a];++deg[b];v+=D[0][a]+p[a]+D[0][b]+p[b];
        if(v>bound){
            bound=v;copy_n(p,n,potential[id]);old=0;
        }else if(++old==5){f*=.72;old=0;}
        if(UB-bound<1e-7)return UB;
        int sq=0;for(int i=1;i<n;++i)sq+=(deg[i]-2)*(deg[i]-2);
        if(!sq){high[id]=v;return v;}
        double step=f*(UB-v)/sq;
        for(int i=1;i<n;++i)p[i]+=step*(deg[i]-2);
    }
    return bound;
}
double mst(int mask){
    if(treeStamp[mask]==epoch)return treeVal[mask];
    treeStamp[mask]=epoch;
    int root=ctz(mask);mask^=1<<root;double w[16],cost=0;copy_n(W[root],n,w);
    int r=mask|(1<<root);
    while(mask){
        int a=ctz(mask);for(int b=mask;b;b&=b-1){int v=ctz(b);if(w[v]<w[a])a=v;}
        cost+=w[a];mask^=1<<a;
        for(int b=mask;b;b&=b-1){int v=ctz(b);w[v]=min(w[v],W[a][v]);}
    }
    return treeVal[r]=cost;
}
void explore(int u,int R,int k,double g,double ps){
    if(!R){best=min(best,g+D[u][0]);return;}
    int s=16*R+u;
    if(seen[s]==epoch && mem[s]<=g)return;
    seen[s]=epoch;mem[s]=g;
    double a=INF,b=INF;
    for(int m=R;m;m&=m-1){int v=ctz(m);a=min(a,W[u][v]);b=min(b,W[0][v]);}
    if(g+a+b+mst(R)-2*ps-pen[u]-pen[0]>=best-E)return;
    int vx=R&((1<<hull)-1),C=R^vx;if(vx)C|=vx&-vx;
    for(int i=0;i<n && C;++i){
        int v=permOrd[u][i],x=1<<v;if(!(C&x))continue;C^=x;
        bool okay=true;
        for(int j=1;j<k-1;++j)
            if(D[path[j-1]][u]+D[path[j]][v]+E<D[path[j-1]][path[j]]+D[u][v]){okay=false;break;}
        if(okay){path[k]=v;explore(v,R^x,k+1,g+D[u][v],ps-pen[v]);}
    }
}
void prepare(int u,int v,int id){
    prep(u,v);++epoch;best=high[id];copy_n(potential[id],n,pen);
    double ps=0;
    for(int i=0;i<n;++i){
        if(i)ps+=pen[i];
        iota(permOrd[i],permOrd[i]+n,0);
        sort(permOrd[i],permOrd[i]+n,[i](int a,int b){return D[i][a]<D[i][b];});
        for(int j=0;j<n;++j)W[i][j]=D[i][j]+pen[i]+pen[j];
    }
}
double hardPair(int u,int v,int id){
    prepare(u,v,id);
    double ps=0;for(int i=1;i<n;++i)ps+=pen[i];
    path[0]=0;explore(0,(1<<n)-2,1,0,ps);return best;
}
void enumerate(int u,int R,int k,double g,double ps,uint64_t code){
    if(++work>220000 || numCertificates>=1800)return;
    if(!R){
        if(g+D[u][0]<=certLimit)certificates[numCertificates++]=code;
        return;
    }
    double a=INF,b=INF;
    for(int m=R;m;m&=m-1){int v=ctz(m);a=min(a,W[u][v]);b=min(b,W[0][v]);}
    if(g+a+b+mst(R)-2*ps-pen[u]-pen[0]>certLimit)return;
    int vx=R&((1<<hull)-1),C=R^vx;if(vx)C|=vx&-vx;
    for(int i=0;i<n && C;++i){
        int v=permOrd[u][i],x=1<<v;if(!(C&x))continue;C^=x;
        bool okay=true;
        for(int j=1;j<k-1;++j)
            if(boundHigh[path[j-1]][u]+boundHigh[path[j]][v]+E<boundLow[path[j-1]][path[j]]+boundLow[u][v]){
                okay=false;break;
            }
        if(okay){path[k]=v;enumerate(v,R^x,k+1,g+D[u][v],ps-pen[v],code|(uint64_t(v)<<(4*k)));}
        if(work>220000 || numCertificates>=1800)return;
    }
}
void clusters(){
    for(int i=0;i<d;++i){
        rep[i]=i;
        for(int j=(i<d/2?0:d/2);j<i;++j)if(rep[j]==j && cnt[i]==cnt[j]){
            int p[8],used=0,k=0;
            for(;k<cnt[i];++k){
                int a=points[j][k],b=-1;double w=120;
                for(int t=0;t<cnt[i];++t)if(!(used>>t&1) && G[a][points[i][t]]<w){w=G[a][points[i][t]];b=t;}
                if(b<0)break;
                used|=1<<b;p[k]=points[i][b];
            }
            if(k==cnt[i]){rep[i]=j;copy_n(p,k,points[i]);break;}
        }
        ++grp[rep[i]];
    }
}
bool certify(int u,int v,int id){
    int A=rep[u],B=rep[v],key=A*50+B;
    if(grp[A]*grp[B]<36||certSeen[key]++)return false;
    double known=hardPair(u,v,id);
    prepare(u,v,id);
    int index[16],PTS[16];
    int k=cnt[u];
    for(int i=0;i<n;++i){
        int j=0;
        for(;j<k;++j)if(points[u][j]==loc[i])break;
        if(j==k)for(;j<n;++j)if(points[v][j-k]==loc[i])break;
        index[i]=j;
    }
    double maxR=0;
    for(int a=0;a<n;++a)for(int b=0;b<n;++b){boundLow[a][b]=INF;boundHigh[a][b]=-INF;}
    for(int a=0;a<d;++a)if(rep[a]==A)for(int b=d;b<2*d;++b)if(rep[b]==B){
        for(int j=0;j<n;++j){int q=index[j];PTS[j]=q<k?points[a][q]:points[b][q-k];}
        for(int j=0;j<hull;++j){
            int p=(j+1)%hull;
            for(int q=0;q<n;++q)if(q!=j && q!=p && cross(PTS[j],PTS[p],PTS[q])<(q<hull))return false;
        }
        double dl[16],dh[16],sl[16],sh[16];
        fill_n(dl,n,INF);fill_n(sl,n,INF);
        fill_n(dh,n,-INF);fill_n(sh,n,-INF);
        auto add=[&](int i,double v){
            if(v<dl[i]){sl[i]=dl[i];dl[i]=v;}else sl[i]=min(sl[i],v);
            if(v>dh[i]){sh[i]=dh[i];dh[i]=v;}else sh[i]=max(sh[i],v);
        };
        for(int i=0;i<n;++i)for(int j=0;j<i;++j){
            double d=G[PTS[i]][PTS[j]],f=d-D[i][j];
            boundLow[i][j]=boundLow[j][i]=min(boundLow[i][j],d);
            boundHigh[i][j]=boundHigh[j][i]=max(boundHigh[i][j],d);
            add(i,f);add(j,f);
        }
        double x=0;for(int j=0;j<n;++j)x+=((dh[j]+sh[j])-(dl[j]+sl[j]))*.5;
        maxR=max(maxR,x);
    }
    double ps=0;for(int i=1;i<n;++i)ps+=pen[i];
    certLimit=known+maxR+.000001;numCertificates=work=0;
    path[0]=0;enumerate(0,(1<<n)-2,1,0,ps,0);
    if(work>220000 || numCertificates>=1800 || !numCertificates)return false;
    for(int a=0;a<d;++a)if(rep[a]==A)for(int b=d;b<2*d;++b)if(rep[b]==B){
        int t=a*d+b-d;if(exact[t])continue;
        for(int j=0;j<n;++j){int q=index[j];PTS[j]=q<k?points[a][q]:points[b][q-k];}
        double r=INF;
        for(int j=0;j<numCertificates;++j){
            uint64_t c=certificates[j]>>4;int p=0;double z=0;
            for(int i=1;i<n;++i){int q=c&15;c>>=4;z+=G[PTS[p]][PTS[q]];p=q;}
            r=min(r,z+G[PTS[p]][PTS[0]]);
        }
        low[t]=max(low[t],r);high[t]=r;exact[t]=true;
    }
    return true;
}

double hu[26],hv[26];
int hp[26],placement[25];
void augment(int n,int i,const double *cost){
    double minv[26];int way[26];
    bool used[26]={};
    fill(minv,minv+n+1,INF);hp[0]=i;
    int j0=0;
    do{
        used[j0]=true;int i0=hp[j0],j1=-1;double d=INF;
        for(int j=1;j<=n;++j)if(!used[j]){
            double c=cost[(i0-1)*n+(j-1)]-hu[i0]-hv[j];
            if(c<minv[j]){minv[j]=c;way[j]=j0;}
            if(minv[j]<d){d=minv[j];j1=j;}
        }
        for(int j=0;j<=n;++j)if(used[j]){hu[hp[j]]+=d;hv[j]-=d;}else minv[j]-=d;
        j0=j1;
    }while(hp[j0]);
    do{int j1=way[j0];hp[j0]=hp[j1];j0=j1;}while(j0);
}
double match(int n,const double *cost){
    fill_n(hu,26,0);fill_n(hv,26,0);fill_n(hp,26,0);
    for(int i=1;i<=n;++i)augment(n,i,cost);
    double r=0;for(int j=1;j<=n;++j){
        placement[hp[j]-1]=j-1;r+=cost[(hp[j]-1)*n+j-1];
    }
    return r;
}
int main(){
    scanf("%d",&d);
    int l=0;
    for(int i=0;i<d;++i){
        scanf("%d",cnt+i);
        for(int j=0;j<cnt[i];++j){points[i][j]=l;scanf("%d%d",X+l,Y+l);++l;}
    }
    for(int i=0;i<l;++i)for(int j=0;j<i;++j){
        int x=X[i]-X[j],y=Y[i]-Y[j];
        G[i][j]=G[j][i]=sqrt(double(x*x+y*y));
    }
    clusters();
    double original=0;
    for(int i=0;i<d;++i)original+=paths(i);
    d/=2;
    for(int i=0;i<d;++i)for(int j=0;j<d;++j){
        int k=i*d+j;
        high[k]=fastPair(i,d+j,exact[k]);
        if(exact[k])low[k]=high[k];
        else{
            prep(i,d+j);
            double w=0;
            for(int e=0;e<hull;++e)w+=D[e][(e+1)%hull];
            if(hull==n || hull==2){low[k]=high[k]=w;exact[k]=true;continue;}
            high[k]=heur(high[k]);
            low[k]=relax(k,w,high[k]);
            if(high[k]-low[k]<1e-7){low[k]=high[k];exact[k]=true;}
        }
    }
    double UB=match(d,high);
    match(d,low);
    for(;;){
        double l=0,h=0,gap=0;int k=-1;
        for(int i=1;i<=d;++i){
            int j=(hp[i]-1)*d+i-1;l+=low[j];h+=high[j];
            if(!exact[j] && high[j]-low[j]>gap){gap=high[j]-low[j];k=j;}
        }
        UB=min(UB,h);
        if(UB-l<.00001 || k<0)break;
        if(certify(k/d,k%d+d,k)){match(d,low);continue;}
        high[k]=hardPair(k/d,k%d+d,k);low[k]=max(low[k],high[k]);exact[k]=true;
        hp[k%d+1]=0;augment(d,k/d+1,low);
    }
    printf("%.8f %.8f\n",original,UB);
}
