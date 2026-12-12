#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=5e5+5;
const ll mod=998244353;
vector<pair<int,int>>e;
int n,V;
ll s[N],d[N],ip[N],g[N];
int main(){
    cin>>n;
    V=n<<1;
    for(int i=0;i<n;i++){
        int a,b; cin>>a>>b;
        if(a==b){
            d[a]++;
        }else{
            s[a]++;
            s[b]++;
            e.push_back({min(a,b),max(a,b)});
        }
    }
    ip[0]=1;
    ll inv2=(mod+1)/2;
    for(int i=1;i<=n;i++) ip[i]=ip[i-1]*inv2%mod;
    ll A=0,sq=0;
    int cnt=0;
    for(int v=1;v<=V;v++){
        if(!s[v]&&!d[v]) continue;
        cnt++;
        if(d[v]) continue;
        g[v]=ip[s[v]];
        A=(A+g[v])%mod;
        sq=(sq+g[v]*g[v])%mod;
    }
    sort(e.begin(),e.end());
    e.erase(unique(e.begin(),e.end()),e.end());
    ll sub=0;
    for(auto p:e){
        int u=p.first,w=p.second;
        if(d[u]||d[w]) continue;
        sub=(sub+2*g[u]%mod*g[w])%mod;
    }

    ll B=(A*A%mod-sq+mod-sub+mod)%mod;
    ll C=cnt%mod;
    ll ans=(C*C%mod-2*C%mod*A%mod+A+B)%mod;
    ans=(ans+mod)%mod;
    cout<<ans;
    return 0;
}
