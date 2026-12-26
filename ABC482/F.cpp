#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=4e5+5,INF=1e18;
int n,m,k;
int p[55],e[55],d[55][N];
void fac(int x){
    for(int i=2;i<=x/i;i++)
        if(x%i==0){
            p[++k]=i;
            while(x%i==0)x/=i,e[k]++;
        }
    if(x>1)p[++k]=x,e[k]=1;
}
int pw(int a,int b){
    int r=1;a%=m;
    while(b){
        if(b&1)r=r*a%m;
        a=a*a%m;b>>=1;
    }
    return r;
}
signed main(){
    scanf("%lld%lld",&n,&m);
    if(n==1){
        for(int i=0;i<m;i++)puts(i==1%m?"1":"-1");
        return 0;
    }
    fac(n);
    memset(d,0x3f,sizeof d);
    deque<pair<int,int>>q;
    q.push_front({1,1%m});
    d[1][1%m]=0;
    while(!q.empty()){
        auto[id,rem]=q.front();q.pop_front();
        int nx=id%k+1;
        for(int i=0;i<=e[id];i++){
            int nr=rem*pw(p[id],i)%m;
            if(d[nx][nr]>=INF){
                d[nx][nr]=d[id][rem]+(id==1);
                if(id==1)q.push_back({nx,nr});
                else q.push_front({nx,nr});
            }
        }
    }
    for(int i=0;i<m;i++){
        int ans=INF;
        for(int j=1;j<=k;j++)ans=min(ans,max(1LL,d[j][i]));
        printf("%lld\n",ans>=INF?-1:ans);
    }
    return 0;
}
