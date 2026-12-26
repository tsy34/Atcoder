#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;
    vector<long long> x(n+1);
    for(int i=1;i<=n;i++)cin>>x[i];
    if(n==1){cout<<0<<'\n';return 0;}
    for(int k=1;k<=n;k++){
        long long ans=LLONG_MAX;
        if(k>1)ans=min(ans,max((x[k]-x[1])/2,(x[n]-x[k-1])/2));
        if(k<n)ans=min(ans,max((x[k+1]-x[1])/2,(x[n]-x[k])/2));
        cout<<ans<<'\n';
    }
    return 0;
}
