#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
const int INF=1e9;
int hd[N],to[N],nx[N],ec=0;
int mn[N],d[N];
bool vis[N];
deque<int>q;
int main(){
    int n,m,s,t;
    cin>>n>>m>>s>>t;
    fill(mn,mn+n+1,INF);
    for(int i=1;i<=m;i++){
        int a,b;
        cin>>a>>b;
        to[++ec]=b;
        nx[ec]=hd[a];
        hd[a]=ec;
        if(b<mn[a]) mn[a]=b;
    }
    fill(d,d+n+1,INF);
    memset(vis,0,sizeof(vis));
    d[s]=0;
    q.push_back(s);
    while(!q.empty()){
        int u=q.front();
        q.pop_front();
        if(vis[u]) continue;
        vis[u]=1;
        if(u==t) break;
        int z=mn[u];
        if(z!=INF&&d[z]>d[u]){
            d[z]=d[u];
            q.push_front(z);
        }
        for(int e=hd[u];e;e=nx[e]){
            int v=to[e];
            if(d[v]>d[u]+1){
                d[v]=d[u]+1;
                q.push_back(v);
            }
        }
    }
    cout<<(d[t]==INF?-1:d[t]);
    return 0;
}
