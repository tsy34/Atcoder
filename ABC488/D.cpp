#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=2e5+5;
int P[N],indeg[N],phi[N],comp[N],clen[N],cbase[N];
ll cnt[N];
queue<int>q;
vector<int>ord;
int main(){
    int n; cin>>n;
    for(int i=1;i<=n;i++){
        cin>>P[i];
        indeg[P[i]]++;
    }
    for(int i=1;i<=n;i++){
        if(indeg[i]==0){
            q.push(i);
        }
    }
    while(!q.empty()){
        int v=q.front();
        q.pop();
        ord.push_back(v);
        int u=P[v];
        if(--indeg[u]==0) q.push(u);
    }
    int nc=0,base=0;
    for(int i=1;i<=n;i++){
        if(indeg[i]>0&&comp[i]==0){
            int v=i,len=0;
            do{
                comp[v]=nc+1;
                v=P[v];
                len++;
            }while(v!=i);
            nc++;
            clen[nc]=len;
            cbase[nc]=base;
            base+=len;
            int pos=0;
            v=i;
            do{
                phi[v]=(len-pos)%len;
                v=P[v];
                pos++;
            }while(v!=i);
        }
    }
    for(int k=(int)ord.size()-1;k>=0;k--){
        int v=ord[k],u=P[v];
        comp[v]=comp[u];
        phi[v]=(phi[u]+1)%clen[comp[u]];
    }
    for(int v=1;v<=n;v++){
        cnt[cbase[comp[v]]+phi[v]]++;
    }
    ll ans=0;
    for(ll c:cnt){
        if(c>1){
            ans+=c*(c-1)/2;
        }
    }
    cout<<ans;
    return 0;
}
