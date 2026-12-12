#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const ll INF=4e18;
int main(){
    int n,K; cin>>n>>K;
    vector<vector<int>>g(n);
    for(int i=0;i<n-1;i++){
        int u,v; cin>>u>>v;
        u--;v--;
        g[u].push_back(v); g[v].push_back(u);
    }
    vector<ll>c(n);
    for(auto &x:c) cin>>x;
    vector<int>par(n,-1),ord;
    ord.reserve(n);
    ord.push_back(0);
    par[0]=-2;
    for(size_t i=0;i<ord.size();i++){
        int u=ord[i];
        for(int v:g[u]){
            if(v!=par[u]){
                par[v]=u;
                ord.push_back(v);
            }
        }
    }
    vector<ll>d0(n,0),d1(n,0),d;
    for(int i=n-1;i>=0;i--){
        int v=ord[i];
        ll base=0;
        d.clear();
        for(int w:g[v]){
            if(par[w]==v){
                base+=d1[w];
                d.push_back(d0[w]-d1[w]);
            }
        }
        sort(d.begin(),d.end());
        ll best0=INF,best1=INF,pref=0;
        int m=d.size();
        for(int j=0;j<=m;j++){
            if(j>0) pref+=d[j-1];
            ll t0=(j+K-1)/K,t1=(j+1+K-1)/K;
            best0=min(best0,base+pref+c[v]*t0);
            best1=min(best1,base+pref+c[v]*t1);
        }
        d0[v]=best0;
        d1[v]=best1;
    }
    cout<<d0[0];
    return 0;
}
