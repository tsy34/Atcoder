#include<bits/stdc++.h>
using namespace std;
int main(){
    int n; cin>>n;
    vector<vector<long long>>a(n,vector<long long>(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>>a[i][j];
        }
    }
    vector<int>d(n*n,-1);
    queue<int>q;
    d[0]=1;
    q.push(0);
    int dr[]={-1,1,0,0},dc[]={0,0,-1,1};
    while(!q.empty()){
        int u=q.front();
        q.pop();
        int r=u/n, c=u%n;
        if(r==n-1&&c==n-1){
            cout<<d[u];
            return 0;
        }
        bool sm=((r+c)&1)==0;
        for(int k=0;k<4;k++){
            int nr=r+dr[k],nc=c+dc[k];
            if(nr<0||nr>=n||nc<0||nc>=n) continue;
            int v=nr*n+nc;
            if(d[v]!=-1) continue;
            if(sm?a[nr][nc]<a[r][c]:a[nr][nc]>a[r][c]){
                d[v]=d[u]+1;
                q.push(v);
            }
        }
    }
    cout<<-1;
    return 0;
}
