#include<bits/stdc++.h>
using namespace std;
int main(){
    int N,M;
    cin>>N>>M;
    bool vis[101][101]={};
    int ans=0;
    while(M--){
        int A,B;
        cin>>A>>B;
        if(A>B)swap(A,B);
        if(!vis[A][B]){
            vis[A][B]=1;
            ans++;
        }
    }
    cout<<ans;
    return 0;
}
