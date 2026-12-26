#include<bits/stdc++.h>
using namespace std;
const int N=1e4+5;
const int M=10005;
int head[N],to[N],col[N],nxt[N],dist[N],q[N],P[9];
int n,m,y,ecnt;
void add(int u,int v,int c){
    to[++ecnt]=v;
    col[ecnt]=c;
    nxt[ecnt]=head[u];
    head[u]=ecnt;
}
int bfs(int mask){
    fill(dist+1,dist+n+1,-1);
    int h=1,t=0;
    dist[1]=0;q[++t]=1;
    while(h<=t){
        int u=q[h++];
        for(int e=head[u];e;e=nxt[e]){
            int c=col[e];
            if(!(mask>>(c-1)&1)) continue;
            int v=to[e];
            if(dist[v]!=-1) continue;
            dist[v]=dist[u]+1;
            if(v==n) return dist[v];
            q[++t]=v;
        }
    }
    return -1;
}
int main(){
    cin>>n>>m>>y;
    for(int i=1;i<=8;i++) cin>>P[i];
    for(int i=1;i<=m;i++){
        int u,v,c; cin>>u>>v>>c;
        add(u,v,c); add(v,u,c);
    }
    int ans=-1;
    for(int mask=0;mask<(1<<8);mask++){
        int cost=0;
        for(int c=1;c<=8;c++){
            if(mask>>(c-1)&1){
                cost+=P[c];
            }
        }
        if(cost>y) continue;
        int d=bfs(mask);
        if(d!=-1&&(ans==-1||d<ans)) ans=d;
    }
    cout<<ans;
    return 0;
}
