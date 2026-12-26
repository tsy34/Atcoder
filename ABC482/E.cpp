#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int n;
    cin>>n;
    vector<vector<int>> g(n+1);
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> C(n+1);
    for(int i=1;i<=n;i++) cin>>C[i];

    vector<int> par(n+1);
    auto bfs=[&](int s)->int{
        vector<int> d(n+1,-1);
        queue<int> q;
        d[s]=0;par[s]=0;q.push(s);
        int far=s;
        while(!q.empty()){
            int u=q.front();q.pop();
            if(d[u]>d[far])far=u;
            for(int v:g[u])if(d[v]==-1){
                d[v]=d[u]+1;
                par[v]=u;
                q.push(v);
            }
        }
        return far;
    };

    int A=bfs(1);
    int B=bfs(A);

    vector<int> path;
    for(int x=B;x;x=par[x])path.push_back(x);
    reverse(path.begin(),path.end());

    int D=path.size()-1;
    ll ans=0;

    if(D%2==0){
        int R=D/2,c=path[R];
        vector<int> tot(n+1,0),br(n+1,0);
        ll all=0,same=0;
        for(int nb:g[c]){
            vector<int> col;
            vector<tuple<int,int,int>> st;
            st.push_back({nb,c,1});
            while(!st.empty()){
                auto[u,p,d]=st.back();st.pop_back();
                if(d==R){col.push_back(C[u]);continue;}
                for(int v:g[u])if(v!=p)st.push_back({v,u,d+1});
            }
            for(int x:col){
                same+=br[x];
                br[x]++;
                all+=tot[x];
                tot[x]++;
            }
            for(int x:col)br[x]=0;
        }
        ans=all-same;
    }else{
        int R=D/2;
        int a=path[R],b=path[R+1];
        vector<int> cnt(n+1,0);
        vector<tuple<int,int,int>> st;
        st.push_back({b,a,0});
        while(!st.empty()){
            auto[u,p,d]=st.back();st.pop_back();
            if(d==R){cnt[C[u]]++;continue;}
            for(int v:g[u])if(v!=p)st.push_back({v,u,d+1});
        }
        st.push_back({a,b,0});
        while(!st.empty()){
            auto[u,p,d]=st.back();st.pop_back();
            if(d==R){ans+=cnt[C[u]];continue;}
            for(int v:g[u])if(v!=p)st.push_back({v,u,d+1});
        }
    }
    cout<<ans;
    return 0;
}
