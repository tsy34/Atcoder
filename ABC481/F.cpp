#include<bits/stdc++.h>
using namespace std;
const int MOD=998244353,N=2e5+5;
vector<pair<int,int>>g[N],gr[N];
int d[N],rk[N];
long long val[N];
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m;
    cin>>n>>m;
    for(int i=0;i<m;i++){
        int a,b,c;
        cin>>a>>b>>c;
        g[a].push_back({b,c});
        gr[b].push_back({a,c});
    }
    fill(d,d+n+1,-1);
    vector<int>ord;
    ord.reserve(n);
    queue<int>q;
    d[1]=0;q.push(1);
    while(!q.empty()){
        int u=q.front();q.pop();
        ord.push_back(u);
        for(auto[v,c]:g[u]){
            if(d[v]==-1){
                d[v]=d[u]+1;
                q.push(v);
            }
        }
    }
    vector<int> br(n+1),bd(n+1),par(n+1);
    int pos=1,dd=1;
    while(pos<(int)ord.size()){
        int st=pos;
        while(pos<(int)ord.size()&&d[ord[pos]]==dd)pos++;
        int en=pos;
        if(st==en){dd++;continue;}
        for(int i=st;i<en;i++){
            int v=ord[i];
            br[v]=INT_MAX;bd[v]=10;par[v]=-1;
        }
        for(int i=st;i<en;i++){
            int v=ord[i];
            for(auto[u,c]:gr[v]){
                if(d[u]==dd-1&&(rk[u]<br[v]||(rk[u]==br[v]&&c<bd[v]))){
                    br[v]=rk[u];bd[v]=c;par[v]=u;
                }
            }
        }
        sort(ord.begin()+st,ord.begin()+en,[&](int a,int b){
            if(br[a]!=br[b])return br[a]<br[b];
            return bd[a]<bd[b];
        });
        int nr=0;
        for(int i=st;i<en;i++){
            int v=ord[i];
            if(i>st){
                int pv=ord[i-1];
                if(br[v]!=br[pv]||bd[v]!=bd[pv])nr++;
            }
            rk[v]=nr;
            val[v]=(val[par[v]]*10+bd[v])%MOD;
        }
        dd++;
    }
    for(int v=2;v<=n;v++) cout<<val[v]<<'\n';
    return 0;
}
