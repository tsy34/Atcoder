#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int MOD=998244353;
int mat[505][505];
int modpow(ll a,ll e){
    ll r=1;
    while(e){
        if(e&1)r=r*a%MOD;
        a=a*a%MOD;
        e>>=1;
    }
    return (int)r;
}
int main(){
    int T;scanf("%d",&T);
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    while(T--){
        int N,M;scanf("%d%d",&N,&M);
        vector<int> A(N),off(N);
        int K=0;
        for(int i=0;i<N;i++){
            scanf("%d",&A[i]);
            off[i]=K;
            K+=A[i];
        }
        for(int i=0;i<K;i++)memset(mat[i],0,sizeof(int)*K);
        vector<int> va(K),vb(K);
        for(int e=0;e<M;e++){
            int u,v;scanf("%d%d",&u,&v);--u;--v;
            int x=(int)(rng()%(MOD-1))+1;
            for(int i=0;i<A[u];i++)va[i]=(int)(rng()%(MOD-1))+1;
            for(int j=0;j<A[v];j++)vb[j]=(int)(rng()%(MOD-1))+1;
            for(int i=0;i<A[u];i++){
                int row=off[u]+i;
                ll base=1LL*x*va[i]%MOD;
                for(int j=0;j<A[v];j++){
                    int col=off[v]+j;
                    int val=(int)(base*vb[j]%MOD);
                    int p=mat[row][col]+val;
                    if(p>=MOD)p-=MOD;
                    mat[row][col]=p;
                    int q=mat[col][row]-val;
                    if(q<0)q+=MOD;
                    mat[col][row]=q;
                }
            }
        }
        int r=0;
        for(int col=0;col<K;col++){
            int piv=-1;
            for(int i=r;i<K;i++)if(mat[i][col]){piv=i;break;}
            if(piv==-1)continue;
            if(piv!=r)for(int j=col;j<K;j++)swap(mat[r][j],mat[piv][j]);
            int inv=modpow(mat[r][col],MOD-2);
            for(int j=col;j<K;j++)mat[r][j]=1LL*mat[r][j]*inv%MOD;
            for(int i=r+1;i<K;i++)if(mat[i][col]){
                ll f=mat[i][col];
                for(int j=col;j<K;j++){
                    ll val=mat[i][j]-f*mat[r][j]%MOD;
                    if(val<0)val+=MOD;
                    mat[i][j]=(int)val;
                }
            }
            r++;
        }
        printf("%d\n",r/2);
    }
    return 0;
}
