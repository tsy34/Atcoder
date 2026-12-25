#include<bits/stdc++.h>
using namespace std;
int main(){
    int N;
    cin>>N;
    vector<int>A(N),deg(N);
    for(int i=0;i<N;i++){
        cin>>A[i];
        A[i]--;
        deg[A[i]]++;
    }
    queue<int>q;
    for(int i=0;i<N;i++){
        if(!deg[i]) q.push(i);
    }
    while(!q.empty()){
        int v=q.front();
        q.pop();
        int to=A[v];
        if(--deg[to]==0) q.push(to);
    }
    int ans=0;
    for(int x:deg) ans+=(x>0);
    cout<<ans;
    return 0;
}
